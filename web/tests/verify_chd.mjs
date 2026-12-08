// verify_chd.mjs <file.chd> : decodes every hunk with the page's decoder and checks each one against the CHD's own CRC-16 (the same check chdman verify does per hunk),
// then prints the tracks with the layout the page would use. node web/tests/verify_chd.mjs game.chd
import fs from 'fs';
import { Chd } from '../chd.js';
import { readDisc } from '../disc.js';
const file = process.argv[2];
if (!file) { console.error('usage: node verify_chd.mjs <file.chd>'); process.exit(2); }
const fd = fs.openSync(file, 'r'), size = fs.statSync(file).size;
const read = async (o, l) => { const b = Buffer.alloc(l); fs.readSync(fd, b, 0, l, o); return new Uint8Array(b.buffer, b.byteOffset, l); };
const crc16 = (d) => { let r = 0xFFFF; for (const b of d) { r ^= b << 8; for (let k = 0; k < 8; k++) r = (r & 0x8000) ? ((r << 1) ^ 0x1021) & 0xFFFF : (r << 1) & 0xFFFF; } return r; };
const chd = await Chd.open(read, size);
let bad = 0, n = 0;
for (let i = 0; i < chd.hunkCount; i++) {
  if (chd.mapType[i] > 4) continue;                              // (a hunk that is a copy of another one has no CRC of its own)
  const h = await chd.hunk(i); n++;
  if (crc16(h) !== chd.mapCrc[i]) { bad++; if (bad < 10) console.log('hunk', i, 'CRC mismatch'); }
}
console.log(n + ' hunks checked, ' + bad + ' bad');
const disc = await readDisc(chd);
console.log(disc.ip ? disc.ip.title + ' (' + disc.ip.product + ', regions ' + disc.ip.areas + ')' : 'no IP.BIN');
for (const t of disc.tracks) console.log('track', t.n, t.mode, t.hd ? 'HD' : 'SD', 'LBA', t.lba, 'INDEX01', t.start, t.sectors, 'sectors');
for (const w of disc.warnings) console.log('warning:', w);
process.exit(bad ? 1 : 0);
