// export_patched.mjs <file.chd> <outdir> [--nopatch] : runs the page's own export (detect + patcher + exportDisc, the tracks joined by area) into <outdir> and prints what the patcher did.
// For a ChuChu Rocket! (USA) CHD: node export_patched.mjs game.chd out; node export_patched.mjs game.chd out0 --nopatch; then `cmp -l out0/<game> (Area 2).bin out/<game> (Area 2).bin` shows the
// three patched sectors only (503259, 503264, 503454), and `python3 tools/chuchu_speed_patch.py out0/... (Area 2).bin` makes out/'s file again, byte for byte.
import fs from 'fs';
import path from 'path';
import { Chd } from '../chd.js';
import { readDisc, exportDisc } from '../disc.js';
import { detect, makePatcher } from '../patches.js';
const [file, out] = process.argv.slice(2), nopatch = process.argv.includes('--nopatch');
if (!file || !out) { console.error('usage: node export_patched.mjs <file.chd> <outdir> [--nopatch]'); process.exit(2); }
const fd = fs.openSync(file, 'r'), size = fs.statSync(file).size;
const read = async (o, l) => { const b = Buffer.alloc(l); fs.readSync(fd, b, 0, l, o); return new Uint8Array(b.buffer, b.byteOffset, l); };
const chd = await Chd.open(read, size), disc = await readDisc(chd);
const known = detect(disc.ip);
console.log(disc.ip ? disc.ip.title + ' (' + disc.ip.product + ' ' + disc.ip.version + ')' : 'no IP.BIN', '->', known ? known.name + ' detected: ' + known.summary : 'no known patch');
const patcher = known && !nopatch ? makePatcher(known) : null;
fs.mkdirSync(out, { recursive: true });
const sink = { openFile: async (name) => { const f = fs.openSync(path.join(out, name), 'w'); return { write: async (b) => { fs.writeSync(f, b); }, close: async () => fs.closeSync(f) }; } };
await exportDisc(chd, disc, 'game', sink, () => {}, 'merge', patcher);
if (patcher) { console.log(JSON.stringify(patcher.report())); process.exit(patcher.report().ok ? 0 : 1); }
