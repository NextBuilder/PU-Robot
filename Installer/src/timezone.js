const MINUTE = 60000;
const DAY = 1440 * MINUTE;

function offsetAt(zone, time) {
  const parts = new Intl.DateTimeFormat("en-US", {
    timeZone: zone, hourCycle: "h23", year: "numeric", month: "numeric", day: "numeric", hour: "numeric", minute: "numeric"
  }).formatToParts(time);
  const n = Object.fromEntries(parts.map((p) => [p.type, Number(p.value)]));
  return Math.round((Date.UTC(n.year, n.month - 1, n.day, n.hour, n.minute) - Math.floor(time / MINUTE) * MINUTE) / MINUTE);
}

function changes(zone, year) {
  const found = [];
  const end = Date.UTC(year + 1, 0, 1);
  for (let a = Date.UTC(year, 0, 1); a < end; a += DAY) {
    const before = offsetAt(zone, a);
    if (before === offsetAt(zone, a + DAY)) continue;
    let low = a, high = a + DAY;
    while (high - low > MINUTE) {
      const middle = low + Math.floor((high - low) / 2 / MINUTE) * MINUTE;
      if (offsetAt(zone, middle) === before) low = middle;
      else high = middle;
    }
    found.push({ local: new Date(high + before * MINUTE), from: before, to: offsetAt(zone, high) });
  }
  return found;
}

const clock = (minutes) => {
  const m = Math.abs(minutes);
  return (minutes < 0 ? "-" : "") + Math.floor(m / 60) + (m % 60 ? ":" + String(m % 60).padStart(2, "0") : "");
};

const isLast = (d) => d.getUTCDate() + 7 > new Date(Date.UTC(d.getUTCFullYear(), d.getUTCMonth() + 1, 0)).getUTCDate();

function rule(samples) {
  const d = samples[0];
  const week = samples.every(isLast) ? 5 : Math.max(...samples.map((s) => Math.ceil(s.getUTCDate() / 7)));
  const at = d.getUTCHours() * 60 + d.getUTCMinutes();
  return `M${d.getUTCMonth() + 1}.${week}.${d.getUTCDay()}` + (at === 120 ? "" : "/" + clock(at));
}

export function posixZone(zone, year = new Date().getFullYear()) {
  const fixed = () => "STD" + clock(-offsetAt(zone, Date.UTC(year, 0, 1)));
  const years = [year, year + 1, year + 2, year + 3].map((y) => changes(zone, y));
  if (years.some((c) => c.length !== 2)) return fixed();
  const start = years.map((c) => c.find((x) => x.to > x.from));
  const stop = years.map((c) => c.find((x) => x.to < x.from));
  if (![...start, ...stop].every(Boolean)) return fixed();
  const steady = (list) => new Set(list.map((c) => c.local.getUTCMonth() + "." + c.local.getUTCDay())).size === 1;
  if (!steady(start) || !steady(stop)) return fixed();
  const standard = start[0].from, summer = start[0].to;
  const dst = "DST" + (summer - standard === 60 ? "" : clock(-summer));
  return `STD${clock(-standard)}${dst},${rule(start.map((c) => c.local))},${rule(stop.map((c) => c.local))}`;
}
