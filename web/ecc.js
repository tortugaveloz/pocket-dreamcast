// ecc.js : the CD sector's error correction, regenerated where CHD's cd codecs strip it (the sync header and the EDC / ECC bytes of a sector that is valid are
// not stored; the flag is one bit a frame in the hunk's header). Mode 1 and mode 2 form 1 / 2 (ECMA-130, as chdman / libchdr's ecc_generate do it).
const F = new Uint8Array(256), B = new Uint8Array(256), EDC = new Uint32Array(256);
for (let i = 0; i < 256; i++) {
  const j = (i << 1) ^ (i & 0x80 ? 0x11D : 0);
  F[i] = j & 0xFF; B[i ^ (j & 0xFF)] = i;
  let e = i;
  for (let k = 0; k < 8; k++) e = (e >>> 1) ^ (e & 1 ? 0xD8018001 : 0);
  EDC[i] = e >>> 0;
}
export const SYNC = Uint8Array.of(0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0);
function edc(s, from, to) { let e = 0; for (let i = from; i < to; i++) e = ((e >>> 8) ^ EDC[(e ^ s[i]) & 0xFF]) >>> 0; return e; }
function block(s, base, major, minor, mult, inc, dest) {
  const size = major * minor;
  for (let m = 0; m < major; m++) {
    let idx = (m >> 1) * mult + (m & 1), a = 0, b = 0;
    for (let k = 0; k < minor; k++) {
      const t = s[base + idx]; idx += inc; if (idx >= size) idx -= size;
      a ^= t; b ^= t; a = F[a];
    }
    a = B[F[a] ^ b];
    s[dest + m] = a; s[dest + m + major] = a ^ b;
  }
}
function putLE(s, at, v) { s[at] = v & 255; s[at + 1] = (v >>> 8) & 255; s[at + 2] = (v >>> 16) & 255; s[at + 3] = (v >>> 24) & 255; }
export function eccGenerate(s, o) {                    // s: the buffer, o: the sector's offset (2352 bytes)
  const v = s.subarray(o, o + 2352);
  const mode = v[15];
  if (mode === 1) {
    putLE(v, 2064, edc(v, 0, 2064));
    v.fill(0, 2068, 2076);
    block(v, 12, 86, 24, 2, 86, 2076); block(v, 12, 52, 43, 86, 88, 2248);
  } else if (mode === 2) {
    const form2 = (v[18] & 0x20) !== 0;
    if (form2) putLE(v, 2348, edc(v, 16, 2348));
    else {
      putLE(v, 2072, edc(v, 16, 2072));
      const save = [v[12], v[13], v[14], v[15]]; v[12] = v[13] = v[14] = v[15] = 0;
      block(v, 12, 86, 24, 2, 86, 2076); block(v, 12, 52, 43, 86, 88, 2248);
      v[12] = save[0]; v[13] = save[1]; v[14] = save[2]; v[15] = save[3];
    }
  }
}
