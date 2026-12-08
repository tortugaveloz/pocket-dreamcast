// lzma.js : a raw LZMA decoder (no header, no end marker: the output size is given), as CHD's cdlz codec stores it. The properties are the
// ones chdman writes (lc 3, lp 0, pb 2). The output buffer is the dictionary: a CHD hunk is small and decoded on its own.
export function lzmaDecode(src, outLen, lc = 3, lp = 0, pb = 2) {
  const out = new Uint8Array(outLen);
  let ip = 0, range = 0xFFFFFFFF, code = 0;
  // the first byte of an LZMA stream is 0, then the 32-bit code
  ip = 1;
  for (let i = 0; i < 4; i++) code = ((code << 8) | src[ip++]) >>> 0;
  const probs = new Uint16Array(1846 + (0x300 << (lc + lp))).fill(1024);
  // offsets of the model's tables
  const IS_MATCH = 0, IS_REP = 192, IS_REP_G0 = 204, IS_REP_G1 = 216, IS_REP_G2 = 228, IS_REP0_LONG = 240, POS_SLOT = 432, SPEC_POS = 688, ALIGN = 802,
        LEN = 818, REP_LEN = 1332, LITERAL = 1846;
  // LEN layout: choice 0, choice2 1, low[16 posStates][8] at 2, mid[16][8] at 130, high[256] at 258
  const bit = (idx) => {
    const p = probs[idx], bound = (range >>> 11) * p;
    let b;
    if ((code >>> 0) < (bound >>> 0)) { range = bound >>> 0; probs[idx] = p + ((2048 - p) >> 5); b = 0; }
    else { range = (range - bound) >>> 0; code = (code - bound) >>> 0; probs[idx] = p - (p >> 5); b = 1; }
    if (range < 0x1000000) { range = (range << 8) >>> 0; code = ((code << 8) | src[ip++]) >>> 0; }
    return b;
  };
  const direct = (n) => {
    let r = 0;
    while (n--) {
      range = range >>> 1;
      let t = 0;
      if (code >= range) { code = (code - range) >>> 0; t = 1; }
      r = ((r << 1) | t) >>> 0;
      if (range < 0x1000000) { range = (range << 8) >>> 0; code = ((code << 8) | src[ip++]) >>> 0; }
    }
    return r;
  };
  const tree = (base, nbits) => { let m = 1; for (let i = 0; i < nbits; i++) m = (m << 1) | bit(base + m); return m - (1 << nbits); };
  const rtree = (base, nbits) => { let m = 1, r = 0; for (let i = 0; i < nbits; i++) { const b = bit(base + m); m = (m << 1) | b; r |= b << i; } return r; };
  const lenDec = (base, posState) => {
    if (!bit(base)) return tree(base + 2 + (posState << 3), 3);
    if (!bit(base + 1)) return 8 + tree(base + 130 + (posState << 3), 3);
    return 16 + tree(base + 258, 8);
  };
  let state = 0, rep0 = 0, rep1 = 0, rep2 = 0, rep3 = 0, op = 0;
  const pbMask = (1 << pb) - 1, lpMask = (1 << lp) - 1;
  while (op < outLen) {
    const posState = op & pbMask;
    if (!bit(IS_MATCH + (state << 4) + posState)) {
      // literal
      const prev = op ? out[op - 1] : 0;
      const lbase = LITERAL + 0x300 * (((op & lpMask) << lc) + (prev >> (8 - lc)));
      let sym = 1;
      if (state >= 7) {
        let mb = out[op - rep0 - 1];
        while (sym < 0x100) {
          const mbit = (mb >> 7) & 1; mb <<= 1;
          const b = bit(lbase + ((1 + mbit) << 8) + sym);
          sym = (sym << 1) | b;
          if (mbit !== b) break;
        }
      }
      while (sym < 0x100) sym = (sym << 1) | bit(lbase + sym);
      out[op++] = sym & 0xFF;
      state = state < 4 ? 0 : state < 10 ? state - 3 : state - 6;
      continue;
    }
    let len;
    if (bit(IS_REP + state)) {
      if (op === 0) throw new Error('lzma: a repeat at the start');
      if (!bit(IS_REP_G0 + state)) {
        if (!bit(IS_REP0_LONG + (state << 4) + posState)) {      // short rep: one byte
          state = state < 7 ? 9 : 11;
          out[op] = out[op - rep0 - 1]; op++;
          continue;
        }
      } else {
        let dist;
        if (!bit(IS_REP_G1 + state)) dist = rep1;
        else {
          if (!bit(IS_REP_G2 + state)) dist = rep2; else { dist = rep3; rep3 = rep2; }
          rep2 = rep1;
        }
        rep1 = rep0; rep0 = dist;
      }
      len = lenDec(REP_LEN, posState);
      state = state < 7 ? 8 : 11;
    } else {
      rep3 = rep2; rep2 = rep1; rep1 = rep0;
      len = lenDec(LEN, posState);
      state = state < 7 ? 7 : 10;
      const lenState = len < 4 ? len : 3;
      const slot = tree(POS_SLOT + (lenState << 6), 6);
      if (slot < 4) rep0 = slot;
      else {
        const nd = (slot >> 1) - 1;
        let d = ((2 | (slot & 1)) << nd) >>> 0;
        if (slot < 14) d = (d + rtree(SPEC_POS + d - slot - 1, nd)) >>> 0;
        else { d = (d + (direct(nd - 4) << 4)) >>> 0; d = (d + rtree(ALIGN, 4)) >>> 0; }
        rep0 = d;
        if (rep0 === 0xFFFFFFFF) break;                            // an end marker
      }
    }
    len += 2;
    if (rep0 >= op) throw new Error('lzma: distance past the start');
    for (let i = 0; i < len && op < outLen; i++, op++) out[op] = out[op - rep0 - 1];
  }
  return out;
}
