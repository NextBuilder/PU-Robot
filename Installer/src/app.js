import { buildNvs } from "./nvs.js";
import { posixZone } from "./timezone.js";
import { choosePort, flash, supported, watch } from "./device.js";

const $ = (id) => document.getElementById(id);
const FLOWS = {
  install: ["wifi", "gemini", "you", "install"],
  details: ["wifi", "gemini", "you", "install"],
  update: ["install"]
};
const MOODS = {
  welcome: ["PU is asleep.", "Let's wake it up.", 0],
  wifi: ["PU is asleep.", "It needs a way online.", 0.06],
  gemini: ["PU is stirring.", "It needs a voice.", 0.14],
  you: ["PU is listening.", "It wants to know you.", 0.22],
  install: ["Almost there.", "One cable to go.", 0.3]
};

const state = { mode: "install", view: "welcome", manifest: null, keyTrusted: "", busy: false };
const zone = Intl.DateTimeFormat().resolvedOptions().timeZone || "UTC";
const bytes = (text) => new TextEncoder().encode(text).length;

function mood(title, text, glow, awake = false) {
  $("mood").textContent = title;
  $("moodText").textContent = text;
  $("stage").style.setProperty("--glow", glow);
  $("stage").classList.toggle("awake", awake);
}

function fail(message, field) {
  $("error").textContent = message;
  $("error").hidden = !message;
  document.querySelectorAll(".bad").forEach((el) => el.classList.remove("bad"));
  if (field) {
    $(field).classList.add("bad");
    $(field).focus();
  }
}

function show(view) {
  state.view = view;
  fail("");
  for (const section of document.querySelectorAll("section")) section.hidden = section.dataset.view !== view;
  const flow = FLOWS[state.mode];
  const step = flow.indexOf(view);
  $("steps").hidden = step < 0 || flow.length < 2;
  $("steps").setAttribute("aria-label", `Step ${step + 1} of ${flow.length}`);
  [...$("steps").children].forEach((bar, i) => bar.classList.toggle("on", i <= step));
  $("actions").hidden = step < 0;
  $("next").textContent = view === "install" ? "Connect and install" : "Continue";
  $("next").disabled = view === "install" && !$("safe").checked;
  if (view === "install") {
    $("freshRow").hidden = state.mode !== "install";
    $("installLead").textContent = {
      install: "Connect the ESP32-S3 to this computer with a USB-C data cable.",
      update: "Connect the ESP32-S3 with a USB-C data cable. Your details and PU's memories stay as they are.",
      details: "Connect the ESP32-S3 with a USB-C data cable. PU's memories stay. Volume, voice, routine and reminder times go back to their defaults."
    }[state.mode];
    if (state.mode === "details") $("next").textContent = "Connect and save";
  }
  if (MOODS[view]) mood(...MOODS[view]);
  document.querySelector(`[data-view=${view}] input:not([type=checkbox])`)?.focus({ preventScroll: true });
  scrollTo(0, 0);
}

async function keyWorks(key) {
  if (state.keyTrusted === key) return true;
  try {
    const reply = await fetch("https://generativelanguage.googleapis.com/v1beta/models?pageSize=1", {
      headers: { "x-goog-api-key": key },
      signal: AbortSignal.timeout(6000)
    });
    return ![400, 401, 403].includes(reply.status);
  } catch {
    return true;
  }
}

const checks = {
  wifi() {
    const pass = $("pass").value;
    if (!$("ssid").value) return ["Enter your Wi-Fi name.", "ssid"];
    if (bytes($("ssid").value) > 32) return ["That Wi-Fi name is too long. The limit is 32 characters.", "ssid"];
    if (pass && pass.length < 8) return ["Wi-Fi passwords have at least 8 characters. Leave it empty for an open network.", "pass"];
  },
  async gemini() {
    const key = $("key").value.trim();
    if (key.length < 21 || /\s/.test(key)) return ["Paste the full API key from Google AI Studio.", "key"];
    $("next").textContent = "Checking key";
    $("next").disabled = true;
    const works = await keyWorks(key);
    $("next").textContent = "Continue";
    $("next").disabled = false;
    if (works) return;
    state.keyTrusted = key;
    return ["Google didn't accept this key. Copy it again from AI Studio, or press Continue to use it anyway.", "key"];
  },
  you() {
    if (!$("name").value.trim()) return ["Enter the name PU should call you.", "name"];
    if (!$("city").value.trim()) return ["Enter your city, so PU can tell you the weather.", "city"];
    if ($("lang").value === "other" && !$("language").value.trim()) return ["Enter the language PU should speak.", "language"];
  }
};

function details() {
  const lang = $("lang").value;
  return {
    ssid: $("ssid").value,
    pass: $("pass").value,
    key: $("key").value.trim(),
    name: $("name").value.trim(),
    city: $("city").value.trim(),
    lang: lang === "other" ? `friendly ${$("language").value.trim()}` : lang,
    about: $("about").value.trim() || "a friend who keeps you on their desk",
    tz: posixZone(zone)
  };
}

async function files() {
  const { parts, details: area } = state.manifest;
  const list = [];
  if (state.mode !== "details") {
    for (const part of parts) {
      const reply = await fetch(`firmware/${part.file}`);
      if (!reply.ok) throw new Error("The firmware didn't download. Check your internet and try again.");
      list.push({ address: part.address, data: new Uint8Array(await reply.arrayBuffer()) });
    }
  }
  if (state.mode !== "update") list.push({ address: area.address, data: buildNvs("pu", details(), area.size) });
  return list.sort((a, b) => a.address - b.address);
}

function explain(error) {
  const text = `${error?.name} ${error?.message}`;
  if (/NotFoundError/.test(text)) return "No port was chosen. Plug in the ESP32-S3 and try again.\nNot in the list? Hold BOOT, tap RESET, release BOOT, then try once more.";
  if (/InvalidStateError|Failed to open|already open/i.test(text)) return "Another program is using PU. Close Arduino's Serial Monitor and any other PU tab, then try again.";
  if (/lost|disconnected|NetworkError/i.test(text)) return "The connection dropped. Check the USB cable and try again.";
  if (/connect|sync|timeout|timed out|No serial data/i.test(text)) return "PU didn't answer. Hold BOOT, tap RESET, release BOOT, then try again.";
  return error?.message || "Something went wrong. Unplug PU, plug it back in and try again.";
}

function working(title, text, percent) {
  $("workTitle").textContent = title;
  $("workText").textContent = text;
  $("bar").classList.toggle("busy", percent === undefined);
  $("bar").style.setProperty("--done", percent ?? 0);
  $("bar").setAttribute("aria-valuenow", Math.round(percent ?? 0));
  $("percent").textContent = percent === undefined ? "" : `${Math.round(percent)}%`;
}

function finish(result) {
  show("done");
  const wrongWifi = result.alive && !result.ip;
  $("fix").hidden = !wrongWifi;
  $("dashboard").hidden = !result.ip;
  $("bodyCard").hidden = wrongWifi || state.mode === "details";
  if (result.ip) {
    $("dashboard").href = `http://${result.ip}`;
    $("doneTitle").textContent = "PU is awake";
    $("doneText").textContent = "It's online. Unplug the USB cable, switch the backpack on and say hello.";
    mood("Hello.", "Say something to PU.", 1, true);
  } else if (wrongWifi) {
    const network = state.mode === "update" ? "the Wi-Fi" : $("ssid").value;
    $("doneTitle").textContent = "PU can't get online";
    $("doneText").textContent = `It's installed, but it couldn't join ${network}. Check the name and password, and that the network is 2.4 GHz.`;
    mood("PU is awake.", "But it's offline.", 0.45);
  } else {
    $("doneTitle").textContent = "PU is ready";
    $("doneText").textContent = "Press RESET on the ESP32-S3 once to wake it. A minute later, its dashboard is at http://pu.local on the same Wi-Fi.";
    mood("PU is ready.", "Press RESET to wake it.", 0.8);
  }
}

async function run() {
  let port;
  try {
    port = await choosePort();
  } catch (error) {
    fail(explain(error));
    return;
  }
  state.busy = true;
  const verb = { install: "Installing", update: "Updating", details: "Saving" }[state.mode];
  const keep = "Keep PU plugged in and this page open.";
  try {
    show("working");
    working("Getting ready", keep);
    mood("PU is dreaming.", keep, 0.3);
    await flash(port, await files(), {
      eraseAll: state.mode === "install" && $("fresh").checked,
      onStage: (stage) => {
        if (stage === "connect") working("Finding PU", keep);
        if (stage === "erase") working("Starting fresh", "Erasing takes up to a minute.");
      },
      onProgress: (percent) => {
        working(verb, keep, percent);
        $("stage").style.setProperty("--glow", 0.3 + percent * 0.005);
      }
    });
    working("Waking PU", "It's joining your Wi-Fi. This takes up to a minute.");
    finish(await watch(port));
  } catch (error) {
    show("install");
    fail(explain(error));
  } finally {
    state.busy = false;
  }
}

$("form").addEventListener("submit", async (event) => {
  event.preventDefault();
  if (state.busy || $("next").disabled || $("actions").hidden) return;
  fail("");
  const view = state.view;
  const problem = await checks[view]?.();
  if (state.view !== view) return;
  if (problem) return fail(...problem);
  if (view === "install") return run();
  const flow = FLOWS[state.mode];
  show(flow[flow.indexOf(view) + 1]);
});

$("back").addEventListener("click", () => {
  const flow = FLOWS[state.mode];
  show(flow[flow.indexOf(state.view) - 1] ?? "welcome");
});

for (const button of document.querySelectorAll("[data-mode]")) {
  button.addEventListener("click", () => {
    state.mode = button.dataset.mode;
    show(FLOWS[state.mode][0]);
  });
}

for (const button of document.querySelectorAll("[data-show]")) {
  button.addEventListener("click", () => {
    const field = $(button.dataset.show);
    const hidden = field.type === "password";
    field.type = hidden ? "text" : "password";
    button.textContent = hidden ? "Hide" : "Show";
  });
}

$("fix").addEventListener("click", () => {
  state.mode = "details";
  show("wifi");
});
$("safe").addEventListener("change", () => ($("next").disabled = !$("safe").checked));
$("lang").addEventListener("change", () => ($("otherLang").hidden = $("lang").value !== "other"));
addEventListener("beforeunload", (event) => state.busy && event.preventDefault());

$("zone").textContent = `Time zone: ${zone.replaceAll("_", " ")}, taken from this computer.`;
if (/^Asia\/(Kolkata|Calcutta)$/.test(zone)) $("lang").value = "friendly Hinglish";

async function start() {
  if (!supported()) {
    $("unsupported").hidden = false;
    $("choices").hidden = true;
    return;
  }
  try {
    const reply = await fetch("firmware/manifest.json", { cache: "no-cache" });
    if (!reply.ok) throw new Error();
    state.manifest = await reply.json();
    $("version").textContent = `Version ${state.manifest.version}`;
  } catch {
    $("choices").hidden = true;
    $("unsupported").textContent = "The firmware isn't available right now. Reload the page in a few minutes.";
    $("unsupported").hidden = false;
  }
}

start();
