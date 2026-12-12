// patches.js : fixes of a known game's own code, applied to the disc's sectors while the page writes them (the same bytes as tools/chuchu_speed_patch.py).
// A table of known discs: the IP.BIN's product number (and title) says which disc it is; each patch is found in the data by a signature (bytes of the code around it, at fixed
// places in a sector's 2048 data bytes) and changed there; the sector's EDC and ECC are generated again, so the sector stays well formed. The game's data never leaves the page.
import { eccGenerate } from './ecc.js';

const SEC = 2352, DATA = 16;
const hex = (h) => Uint8Array.from(h.match(/../g) || [], (x) => parseInt(x, 16));

export const KNOWN = [
  {
    id: 'chuchu-usa',
    product: 'MK-51049',                       // IP.BIN: "MK-51049" (V1.007), title "CHUCHU ROCKET"
    title: /CHUCHU ROCKET/i,
    name: 'ChuChu Rocket! (USA, MK-51049)',
    summary: 'cursor 2x, actors 2x',
    patches: [
      {
        name: 'cursor',                        // the in-game cursor's four float constants (1ST_READ.BIN 0x43c8..: stick scale, dead zone, D-pad window and step), all x2
        sig: [[0x220, 'e62fd62fc62f224ffc7f65d3436c6364'], [0x3c0, '4264018c88ee1a8c'], [0x3d4, '000070410000003f']],
        edits: [[0x3c8, '62bebc38', '62be3c39'], [0x3cc, 'eb51b83d', 'eb51383e'], [0x3d0, '6666e6bf', '666666c0'], [0x3dc, '6666e63f', '66666640']],
      },
      {
        name: 'actors',                        // the frame step (1ST_READ.BIN 0x1c390): `bt` -> `nop`, the game's own double step (run the logic twice a frame)
        sig: [[0x376, '224f1ed20b4209001ed10b4109001dd20b4209001dd222611821'], [0x392, '18d10b41090017d20b42090017d12b41264f']],
        edits: [[0x390, '0889', '0900']],
      },
    ],
  },
];

// the disc in the page's IP.BIN fields ({ product, title, ... } as disc.js reads them) -> its table entry, or null
export function detect(ip) {
  if (!ip) return null;
  const product = (ip.product || '').trim();
  return KNOWN.find((k) => k.product === product && k.title.test(ip.title || '')) || null;
}

const same = (s, at, b) => { for (let i = 0; i < b.length; i++) if (s[at + i] !== b[i]) return false; return true; };
const isSector = (s) => s[0] === 0 && s[11] === 0 && s.subarray(1, 11).every((x) => x === 255) && s[15] === 1;          // sync, mode 1

// a patcher for one table entry: apply(sector) changes a 2352-byte sector in place when it holds one of the patches' code; counts what it did
export function makePatcher(entry) {
  const patches = entry.patches.map((p) => ({ ...p, sig: p.sig.map(([o, h]) => [o, hex(h)]), edits: p.edits.map(([o, a, b]) => [o, hex(a), hex(b)]), applied: 0, already: 0, badEcc: 0 }));
  const first = patches.map((p) => p.sig[0]);
  return {
    patches,
    apply(sector) {
      // cheap rejection: a patch's first signature bytes must be at their place (most sectors are not code, or not these ones)
      for (let i = 0; i < patches.length; i++) {
        const p = patches[i], [o0, b0] = first[i];
        if (sector[DATA + o0] !== b0[0] || !same(sector, DATA + o0, b0)) continue;
        if (!isSector(sector) || !p.sig.every(([o, b]) => same(sector, DATA + o, b))) continue;
        if (p.edits.every(([o, a, b]) => same(sector, DATA + o, b))) { p.already++; return false; }
        if (!p.edits.every(([o, a]) => same(sector, DATA + o, a))) continue;       // neither original nor patched: another version of the game
        const ok = (() => { const c = sector.slice(0, SEC); eccGenerate(c, 0); return same(c, 0, sector); })();      // EDC / ECC valid before: valid after
        for (const [o, , b] of p.edits) sector.set(b, DATA + o);
        if (ok) eccGenerate(sector, 0); else p.badEcc++;
        p.applied++;
        return true;
      }
      return false;
    },
    // after the export: what happened (a patch found exactly once is applied; anything else is reported)
    report() {
      const done = patches.filter((p) => p.applied === 1 || (p.applied === 0 && p.already === 1)).map((p) => p.name);
      const missing = patches.filter((p) => p.applied + p.already !== 1).map((p) => p.name + (p.applied + p.already ? ' (found ' + (p.applied + p.already) + ' times)' : ' (not found)'));
      return { done, missing, ok: missing.length === 0 };
    },
  };
}
