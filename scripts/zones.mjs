// Makes src/zones.blood: when each time zone's clocks change, from the zone data inside Node.
// Run: node scripts/zones.mjs > src/zones.blood
const FROM = Date.UTC(1970, 0, 1) / 1000, TO = Date.UTC(2038, 0, 1) / 1000, HOUR = 3600;
const names = [...new Set([...Intl.supportedValuesOf('timeZone'), 'Asia/Kolkata', 'Europe/Kyiv', 'Asia/Ho_Chi_Minh', 'Asia/Kathmandu', 'Asia/Yangon', 'America/Argentina/Buenos_Aires', 'America/Nuuk'])].sort();
const offsets = name => {
  const f = new Intl.DateTimeFormat('en-US', { timeZone: name, hourCycle: 'h23', year: 'numeric', month: 'numeric', day: 'numeric', hour: 'numeric', minute: 'numeric', second: 'numeric' });
  return t => {
    const p = Object.fromEntries(f.formatToParts(t * 1000).map(x => [x.type, +x.value]));
    return Date.UTC(p.year, p.month - 1, p.day, p.hour, p.minute, p.second) / 1000 - t;
  };
};
const lines = new Map();
for (const name of names) {
  const at = offsets(name);
  let was = at(FROM), out = `${was / 60}`;
  for (let t = FROM; t < TO; t += 14 * 86400) {
    const end = Math.min(t + 14 * 86400, TO), now = at(end);
    if (now === was) continue;
    let low = t, high = end; // the change is in (low, high], to the second
    while (high - low > 1) { const mid = Math.floor((low + high) / 2); if (at(mid) === was) low = mid; else high = mid; }
    out += ` ${(high / 60).toString(36)}:${now / 60}`;
    was = now;
  }
  lines.set(out, [...(lines.get(out) ?? []), name]);
}
console.log('/// When the clocks change in each time zone. Made by scripts/zones.mjs from Unicode\'s zone data\n/// ' + `(tzdata ${process.versions.tz}); do not edit.\n///\n/// A line is: names with commas, a bar, minutes ahead of UTC in 1970, then "minute:offset" for each change,\n/// where the minute counts from 1970 in base 36. It ends in 2037.\nnamespace tinkerdrawer.clock\n`);
console.log('priv const ZONES: [str; ' + lines.size + '] = [');
for (const [out, who] of lines) console.log(`    "${who.join(',')}|${out}"`);
console.log(']');
