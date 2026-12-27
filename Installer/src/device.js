import { ESPLoader, Transport } from "esptool-js";

const ESPRESSIF = 0x303a;
const wait = (ms) => new Promise((done) => setTimeout(done, ms));

export const supported = () => "serial" in navigator;
export const choosePort = () => navigator.serial.requestPort({ filters: [{ usbVendorId: ESPRESSIF }] });

export async function flash(port, files, { eraseAll, onStage, onProgress }) {
  const transport = new Transport(port);
  try {
    onStage("connect");
    const loader = new ESPLoader({ transport, baudrate: 921600, romBaudrate: 115200 });
    await loader.detectChip();
    if (loader.chip.CHIP_NAME !== "ESP32-S3") throw new Error(`This is an ${loader.chip.CHIP_NAME}. PU needs an ESP32-S3.`);
    loader.chip.getChipRevision = undefined;
    await loader.chip.postConnect?.(loader);
    await loader.runStub();
    await loader.changeBaud();
    if ([0, 0xffffff].includes(await loader.readFlashId())) throw new Error("PU's memory chip didn't answer. Unplug PU, plug it back in and try again.");
    onStage(eraseAll ? "erase" : "write");
    const total = files.reduce((sum, file) => sum + file.data.length, 0);
    await loader.writeFlash({
      fileArray: files,
      flashMode: "keep",
      flashFreq: "keep",
      flashSize: "keep",
      eraseAll,
      compress: true,
      reportProgress: (index, written, size) => {
        const before = files.slice(0, index).reduce((sum, file) => sum + file.data.length, 0);
        onStage("write");
        onProgress((100 * (before + (files[index].data.length * written) / size)) / total);
      }
    });
    await loader.after("hard_reset");
  } finally {
    await transport.disconnect().catch(() => {});
  }
}

async function reopen(port, until) {
  while (Date.now() < until) {
    const ports = await navigator.serial.getPorts();
    const next = ports.includes(port) ? port : ports.find((p) => p.getInfo().usbVendorId === ESPRESSIF);
    try {
      await next.open({ baudRate: 115200 });
      await next.setSignals({ dataTerminalReady: true, requestToSend: false });
      return next;
    } catch {
      await wait(700);
    }
  }
  return null;
}

export async function watch(port, seconds = 45) {
  const until = Date.now() + seconds * 1000;
  const result = { alive: false, ip: "", ai: false };
  await wait(1500);
  const live = await reopen(port, until);
  if (!live) return result;
  const reader = live.readable.getReader();
  const writer = live.writable.getWriter();
  const encoder = new TextEncoder();
  const decoder = new TextDecoder();
  let text = "", open = true;
  const listen = (async () => {
    while (open) {
      const { value, done } = await reader.read();
      if (done) return;
      text = (text + decoder.decode(value, { stream: true })).slice(-4000);
      const line = text.match(/wifi (on|off) ([\d.]*) ?\| AI (ready|not ready)/g)?.pop();
      if (/PU brain|wifi (on|off)/.test(text)) result.alive = true;
      if (line?.startsWith("wifi on")) {
        result.ip = line.match(/[\d.]{7,}/)?.[0] ?? "";
        result.ai = line.endsWith("AI ready");
      }
    }
  })().catch(() => {});
  try {
    while (Date.now() < until && !result.ip) {
      await writer.write(encoder.encode("status\n"));
      await wait(2500);
    }
  } catch {} finally {
    open = false;
    await reader.cancel().catch(() => {});
    await listen;
    reader.releaseLock();
    writer.releaseLock();
    await live.close().catch(() => {});
  }
  return result;
}
