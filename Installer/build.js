import { build } from "esbuild";
import { cp, mkdir, readFile, readdir, rm, writeFile } from "node:fs/promises";

const PARTS = [
  ["bootloader.bin", 0x0],
  ["partitions.bin", 0x8000],
  ["boot_app0.bin", 0xe000],
  ["PU-Brain.bin", 0x10000]
];

await rm("dist", { recursive: true, force: true });
await cp("public", "dist", { recursive: true });
await build({
  entryPoints: ["src/app.js", "src/app.css"],
  outdir: "dist",
  bundle: true,
  minify: true,
  format: "esm",
  target: "es2022",
  loader: { ".woff2": "file" },
  legalComments: "linked"
});

const { icons } = JSON.parse(await readFile("node_modules/@iconify-json/mingcute/icons.json", "utf8"));
const icon = (name) => `<svg aria-hidden="true" viewBox="0 0 24 24">${icons[name].body}</svg>`;
let page = await readFile("public/index.html", "utf8");
for (const slot of new Set(page.match(/{{[a-z0-9-]+}}/g))) page = page.replaceAll(slot, icon(slot.slice(2, -2)));
await writeFile("dist/index.html", page);

const firmware = process.env.FIRMWARE_DIR ?? "firmware";
await mkdir("dist/firmware", { recursive: true });
const ready = await readdir(firmware);
for (const file of [...PARTS.map(([name]) => name), "PU-Body.hex"]) {
  if (!ready.includes(file)) throw new Error(`${firmware}/${file} is missing`);
  await cp(`${firmware}/${file}`, `dist/firmware/${file}`);
}
const app = await readFile(`${firmware}/PU-Brain.bin`);
if (!app.includes("YOUR_GEMINI_API_KEY")) throw new Error("PU-Brain.bin was not built from config.example.h");
await writeFile("dist/firmware/manifest.json", JSON.stringify({
  version: process.env.VERSION ?? "development",
  chip: "ESP32-S3",
  details: { address: 0x9000, size: 0x5000 },
  parts: PARTS.map(([file, address]) => ({ file, address }))
}, null, 2));
