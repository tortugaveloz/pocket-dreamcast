// test_patches.mjs : node web/tests/test_patches.mjs  (no game data needed: the sectors are made up around the patches' signatures)
//  * detect(): the table's disc is found by product number and title, nothing else is
//  * makePatcher().apply(): only the table's bytes change (and the EDC / ECC, which are valid after as before); a second pass changes nothing; a sector with another
//    version of the code, a sector with invalid ECC, a non-mode-1 sector and an unrelated sector are left alone / handled as documented
//  * the same synthetic sectors through tools/chuchu_speed_patch.py give byte-identical results (the page and the tool are one patch), when python3 is there
import assert from 'assert';
import fs from 'fs';
import os from 'os';
import path from 'path';
import { spawnSync } from 'child_process';
import { fileURLToPath } from 'url';
import { KNOWN, detect, makePatcher } from '../patches.js';
import { eccGenerate } from '../ecc.js';

const SEC = 2352, SYNC = [0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0];
const hex = (h) => Uint8Array.from(h.match(/../g) || [], (x) => parseInt(x, 16));
let seed = 12345; const rnd = () => (seed = (seed * 1103515245 + 12345) >>> 0) >>> 24;
const entry = KNOWN[0];

// a mode 1 sector whose data holds the patch's signature (and the original bytes of its edits), filler elsewhere
function make(patch, { mode = 1, validEcc = true, edits = 'orig' } = {}) {
  const s = new Uint8Array(SEC);
  for (let i = 16; i < 2064; i++) s[i] = rnd();
  s.set(SYNC, 0); s[12] = 0x10; s[13] = 0x02; s[14] = 0x16; s[15] = mode;
  for (const [o, h] of patch.sig) s.set(hex(h), 16 + o);
  for (const [o, a, b] of patch.edits) s.set(hex(edits === 'orig' ? a : edits === 'new' ? b : 'deadbeef'.slice(0, a.length)), 16 + o);
  if (validEcc) eccGenerate(s, 0);
  return s;
}
const valid = (s) => { const c = s.slice(); eccGenerate(c, 0); return Buffer.compare(c, s) === 0; };
const changed = (a, b) => { const r = []; for (let i = 0; i < a.length; i++) if (a[i] !== b[i]) r.push(i); return r; };

// ---- detect
assert.equal(detect({ product: 'MK-51049', title: 'CHUCHU ROCKET', version: 'V1.007' }), entry);
assert.equal(detect({ product: 'MK-51049', title: 'SOMETHING ELSE' }), null);
assert.equal(detect({ product: 'MK-5105850', title: 'CHUCHU ROCKET' }), null);
assert.equal(detect({ product: 'HDR-0014', title: 'SONIC ADVENTURE' }), null);
assert.equal(detect(null), null);

// ---- apply, each patch
for (const patch of entry.patches) {
  const orig = make(patch), s = orig.slice(), pt = makePatcher(entry);
  assert(valid(orig), 'the synthetic sector has valid EDC/ECC');
  assert.equal(pt.apply(s), true, patch.name + ' applied');
  const want = new Set(patch.edits.flatMap(([o, a]) => [...Array(a.length / 2).keys()].map((k) => 16 + o + k)));
  const diff = changed(orig, s);
  assert(diff.some((i) => want.has(i)), 'edited bytes changed');
  assert(diff.every((i) => want.has(i) || i >= 2064), patch.name + ': only the edited bytes and the EDC/ECC (from byte 2064) differ: ' + diff.filter((i) => !want.has(i) && i < 2064));
  for (const [o, , b] of patch.edits) assert.deepEqual([...s.subarray(16 + o, 16 + o + b.length / 2)], [...hex(b)]);
  assert(valid(s), patch.name + ': EDC/ECC valid after');
  assert.equal(pt.apply(s), false, 'a second pass changes nothing'); assert.equal(pt.patches.find((p) => p.name === patch.name).already, 1);
  // another version of the code: signature right, the edited bytes something else: untouched
  const other = make(patch, { edits: 'other' }), o2 = other.slice();
  assert.equal(makePatcher(entry).apply(o2), false); assert.deepEqual(o2, other);
  // invalid ECC before: the data is patched, the EDC/ECC bytes are left as they were
  const bad = make(patch, { validEcc: false }), b2 = bad.slice(), pb = makePatcher(entry);
  assert.equal(pb.apply(b2), true); assert.deepEqual(b2.subarray(2064), bad.subarray(2064)); assert.equal(pb.patches.find((p) => p.name === patch.name).badEcc, 1);
  // not mode 1 / no signature
  const m2 = make(patch, { mode: 2 }), m2c = m2.slice(); assert.equal(makePatcher(entry).apply(m2c), false); assert.deepEqual(m2c, m2);
  const junk = new Uint8Array(SEC).map(() => rnd()); const jc = junk.slice(); assert.equal(makePatcher(entry).apply(jc), false); assert.deepEqual(jc, junk);
}

// ---- report
{
  const pt = makePatcher(entry);
  assert.deepEqual(pt.report().done, []); assert.equal(pt.report().ok, false);
  for (const p of entry.patches) pt.apply(make(p));
  const r = pt.report(); assert.equal(r.ok, true); assert.deepEqual(r.done, ['cursor', 'actors', 'game speed table']);
  pt.apply(make(entry.patches[0]));                       // a second copy of the code: found twice, not "ok"
  assert.equal(pt.report().ok, false);
}

// ---- the page and tools/chuchu_speed_patch.py give the same bytes
const here = path.dirname(fileURLToPath(import.meta.url)), tool = path.join(here, '..', '..', 'tools', 'chuchu_speed_patch.py');
const py = spawnSync('python3', ['-c', 'pass']);
if (py.status === 0 && fs.existsSync(tool)) {
  const sectors = [make(entry.patches[0]), new Uint8Array(SEC).fill(0), make(entry.patches[1]), make(entry.patches[2])];
  sectors[1].set(SYNC, 0); sectors[1][15] = 1;
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'chuchu-')), f = path.join(dir, 'img.bin');
  fs.writeFileSync(f, Buffer.concat(sectors));
  const r = spawnSync('python3', ['-I', tool, f], { encoding: 'utf8' });
  assert.equal(r.status, 0, r.stdout + r.stderr);
  const got = fs.readFileSync(f), pt = makePatcher(entry);
  sectors.forEach((s, k) => { pt.apply(s); assert.equal(Buffer.compare(got.subarray(k * SEC, (k + 1) * SEC), s), 0, 'sector ' + k + ': tool and page differ'); });
  const c = spawnSync('python3', ['-I', tool, f, '--check'], { encoding: 'utf8' }); assert.equal(c.status, 0); assert(/cursor.*patched \(factor 2\)/.test(c.stdout) && /actors.*: patched/.test(c.stdout), c.stdout);
  fs.rmSync(dir, { recursive: true });
  console.log('page and tool agree on the synthetic image');
} else console.log('python3 or the tool not found: tool comparison skipped');
console.log('test_patches: PASS');
