import test from "node:test";
import assert from "node:assert/strict";
import { createHash } from "node:crypto";
import { buildNvs, crc32 } from "../src/nvs.js";
import { posixZone } from "../src/timezone.js";

const details = { ssid: "Home WiFi", pass: "s3cret pass", key: "AQ.example", name: "Kishan", city: "Pune, India", about: "नमस्ते, a maker", lang: "Hindi", tz: "STD-5:30" };

test("details match Espressif's NVS generator", () => {
  const image = buildNvs("pu", details, 0x5000);
  assert.equal(image.length, 0x5000);
  assert.equal(createHash("sha256").update(image).digest("hex"), "d8733cc588bee29e493ae4f3bf28b86e8c10da9b081508ca4ae8c4091255a2b6");
});

test("details that do not fit are refused", () => {
  assert.throws(() => buildNvs("pu", { about: "x".repeat(4100) }, 0x5000), /too long/);
});

test("crc32 uses the NVS seed", () => assert.equal(crc32(new Uint8Array()), 0xffffffff));

for (const [zone, expected] of [
  ["Asia/Kolkata", "STD-5:30"],
  ["Asia/Kathmandu", "STD-5:45"],
  ["America/New_York", "STD5DST,M3.2.0,M11.1.0"],
  ["Europe/London", "STD0DST,M3.5.0/1,M10.5.0"],
  ["Europe/Berlin", "STD-1DST,M3.5.0,M10.5.0/3"],
  ["Australia/Sydney", "STD-10DST,M10.1.0,M4.1.0/3"],
  ["Australia/Lord_Howe", "STD-10:30DST-11,M10.1.0,M4.1.0"],
  ["America/St_Johns", "STD3:30DST,M3.2.0,M11.1.0"],
  ["Asia/Tokyo", "STD-9"],
  ["America/Sao_Paulo", "STD3"],
  ["UTC", "STD0"]
]) test(`time zone ${zone}`, () => assert.equal(posixZone(zone, 2027), expected));
