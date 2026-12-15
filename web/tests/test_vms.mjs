// test_vms.mjs : node web/tests/test_vms.mjs  (python3 for the comparison; no game data needed)
//  * vmsPlan() accepts / skips the same files as tools/make_vms_json.py and writes the same JSON and the same names
import assert from 'assert';
import fs from 'fs';
import os from 'os';
import path from 'path';
import { spawnSync } from 'child_process';
import { fileURLToPath } from 'url';
import { vmsPlan } from '../vms.js';

const here = path.dirname(fileURLToPath(import.meta.url));
let seed = 7; const rnd = () => (seed = (seed * 1103515245 + 12345) >>> 0) >>> 24;
const game = (n) => { const b = Uint8Array.from({ length: n }, rnd); b[0] = 0; return b; };     // code-like: not printable at the start
const text = new TextEncoder().encode('ICONDATA_VMS.....plus more bytes');
const files = {
  'Tetris.vms': game(0x1200), 'Sonic: the "Game"?.vms': game(600), 'a b/c.vms': game(512), 'Tiny.vms': game(1), 'Max.vms': game(0x10000),
  'Big.vms': game(0x10001), 'Empty.vms': new Uint8Array(0), 'Data.vms': text, 'Short.vms': new TextEncoder().encode('abc'), 'dots.v.vms': game(64),
};

const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'vmstest-')), src = path.join(dir, 'src'), root = path.join(dir, 'dc');
fs.mkdirSync(src);
const names = {};
for (const [n, b] of Object.entries(files)) { const f = n.replace(/\//g, '_'); names[n] = f; fs.writeFileSync(path.join(src, f), b); }
const py = spawnSync('python3', [path.join(here, '../../tools/make_vms_json.py'), src, '--root', root], { encoding: 'utf8' });
assert.strictEqual(py.status, 0, py.stderr);
let ok = 0;
for (const [n, b] of Object.entries(files)) {
  const p = vmsPlan(names[n], b);
  const jpath = path.join(root, 'tortuga.DreamcastVMU', 'VMU', (p.stem) + '.json');
  if (p.ok) {
    assert.ok(fs.existsSync(jpath), n + ': the tool skipped a file the page takes');
    assert.deepStrictEqual(JSON.parse(p.json), JSON.parse(fs.readFileSync(jpath, 'utf8')), n);
    assert.strictEqual(p.json, fs.readFileSync(jpath, 'utf8'), n + ': JSON text');
    assert.ok(Buffer.compare(Buffer.from(b), fs.readFileSync(path.join(root, 'common', 'VMU', p.vmsName))) === 0, n + ': the copy');
    ok++;
  } else assert.ok(!fs.existsSync(jpath), n + ': the page skipped (' + p.why + ') a file the tool takes');
}
console.log('vmsPlan agrees with make_vms_json.py on ' + Object.keys(files).length + ' files (' + ok + ' taken, ' + (Object.keys(files).length - ok) + ' skipped)');
fs.rmSync(dir, { recursive: true });
