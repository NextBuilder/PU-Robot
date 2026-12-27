const ENTRY = 32;
const TYPE_U8 = 0x01;
const TYPE_STRING = 0x21;

const table = Uint32Array.from({ length: 256 }, (_, n) => {
  for (let k = 0; k < 8; k++) n = n & 1 ? 0xedb88320 ^ (n >>> 1) : n >>> 1;
  return n >>> 0;
});

export function crc32(bytes) {
  let crc = 0;
  for (const b of bytes) crc = table[(crc ^ b) & 255] ^ (crc >>> 8);
  return (crc ^ 0xffffffff) >>> 0;
}

export function buildNvs(namespace, values, size) {
  const image = new Uint8Array(size).fill(0xff);
  const view = new DataView(image.buffer);
  const encoder = new TextEncoder();
  let next = 0;

  const add = (ns, type, key, fill, extra = new Uint8Array()) => {
    const span = 1 + Math.ceil(extra.length / ENTRY);
    if (next + span > 126) throw new Error("Your details are too long to fit. Shorten the text about you.");
    const at = 64 + next * ENTRY;
    const entry = image.subarray(at, at + ENTRY);
    entry[0] = ns;
    entry[1] = type;
    entry[2] = span;
    entry.fill(0, 8, 24);
    entry.set(encoder.encode(key), 8);
    fill(at + 24);
    const covered = new Uint8Array(28);
    covered.set(entry.subarray(0, 4));
    covered.set(entry.subarray(8), 4);
    view.setUint32(at + 4, crc32(covered), true);
    image.set(extra, at + ENTRY);
    for (let i = 0; i < span; i++, next++) image[32 + (next >> 2)] &= ~(1 << ((next & 3) * 2));
  };

  view.setUint32(0, 0xfffffffe, true);
  view.setUint32(4, 0, true);
  image[8] = 0xfe;
  view.setUint32(28, crc32(image.subarray(4, 28)), true);

  add(0, TYPE_U8, namespace, (at) => (image[at] = 1));
  for (const [key, value] of Object.entries(values)) {
    const text = encoder.encode(value + "\0");
    add(1, TYPE_STRING, key, (at) => {
      view.setUint16(at, text.length, true);
      view.setUint32(at + 4, crc32(text), true);
    }, text);
  }
  return image;
}
