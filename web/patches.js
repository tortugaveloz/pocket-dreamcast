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
    summary: 'cursor 2x, mice and cats 2x',
    patches: [
      {
        name: 'cursor',                        // the in-game cursor's four float constants (1ST_READ.BIN 0x43c8..: stick scale, dead zone, D-pad window and step), all x2
        sig: [[0x220, 'e62fd62fc62f224ffc7f65d3436c6364'], [0x3c0, '4264018c88ee1a8c'], [0x3d4, '000070410000003f']],
        edits: [[0x3c8, '62bebc38', '62be3c39'], [0x3cc, 'eb51b83d', 'eb51383e'], [0x3d0, '6666e6bf', '666666c0'], [0x3dc, '6666e63f', '66666640']],
      },
      {
        name: 'actors',                        // mice and cats 2x in every mode (sector 13 of 1ST_READ.BIN: the speed getters): mouse constant 1.5 -> 3.0, cat `fmul fr5,fr0` -> `fadd fr0,fr0`
        sig: [[0x390, '2ed42fc703e308f5426510e03335038d46f40ce046f332f44cf052f00b00090026d403e39df510e042653335038d46f40ce046f332f44cf0'], [0x3ca, '0b00090021d3'],
              [0x440, '145d078c34f6018c58f6018cb8e81a8c'], [0x454, 'c8e81a8c7c90018c0655018c']],
        edits: [[0x3c8, '52f0', '00f0'], [0x450, '0000c03f', '00004040']],
      },
      {
        name: 'game speed table',            // sector 203: the Team Battle "Game speed" table (0.25 0.75 1.0 1.25 4.0 of the speed): Fast 4.0 -> 2.0, so that Fast stays the game's own maximum
        sig: [[0x560, '0000010000000200000003000000803e0000403f0000803f0000a03f'], [0x580, '426174746c654d6f64656c7300000000']],
        edits: [[0x57c, '00008040', '00000040']],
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
