// flac.js : a FLAC frame decoder for CHD's cdfl codec: the stream is FLAC frames with no "fLaC" marker and no metadata (44.1 kHz, 2 channels, 16 bits).
// Returns { samples: the interleaved 16-bit samples, used: the bytes the frames take }. The frames' CRCs are not checked (the CHD's own hunk CRC and SHA-1 are).
export function flacDecode(src, nSamples) {
  const out = new Int16Array(nSamples * 2);
  let pos = 0, bitbuf = 0, bits = 0, op = 0;
  const readBits = (n) => {                      // n <= 32
    let v = 0;
    while (n > 0) {
      if (bits === 0) { bitbuf = pos < src.length ? src[pos] : 0; pos++; bits = 8; }
      const take = Math.min(n, bits);
      v = v * (1 << take) + ((bitbuf >> (bits - take)) & ((1 << take) - 1));
      bits -= take; n -= take;
    }
    return v;
  };
  const readSigned = (n) => { if (n === 0) return 0; const v = readBits(n); return v >= 2 ** (n - 1) ? v - 2 ** n : v; };
  const readUnary = () => { let n = 0; while (readBits(1) === 0) { n++; if (pos > src.length + 8) throw new Error('flac: unary past the end'); } return n; };
  const align = () => { bits = 0; };
  while (op < nSamples) {
    // frame header
    align();
    const sync = readBits(14);
    if (sync !== 0x3FFE) throw new Error('flac: lost sync at byte ' + (pos - 2));
    readBits(1); readBits(1);                      // reserved, blocking strategy
    const bsCode = readBits(4), srCode = readBits(4), chCode = readBits(4), ssCode = readBits(3); readBits(1);
    // the UTF-8 coded frame / sample number
    const first = readBits(8);
    let extra = first >= 0xFC ? 5 : first >= 0xF8 ? 4 : first >= 0xF0 ? 3 : first >= 0xE0 ? 2 : first >= 0xC0 ? 1 : 0;
    if (first >= 0xFE) extra = 6;
    for (let i = 0; i < extra; i++) readBits(8);
    let blockSize;
    if (bsCode === 1) blockSize = 192;
    else if (bsCode >= 2 && bsCode <= 5) blockSize = 576 << (bsCode - 2);
    else if (bsCode === 6) blockSize = readBits(8) + 1;
    else if (bsCode === 7) blockSize = readBits(16) + 1;
    else if (bsCode >= 8) blockSize = 256 << (bsCode - 8);
    else throw new Error('flac: reserved block size');
    if (srCode === 12) readBits(8); else if (srCode === 13 || srCode === 14) readBits(16);
    readBits(8);                                   // CRC-8
    const sampleBits = [0, 8, 12, 0, 16, 20, 24, 0][ssCode] || 16;
    const nch = chCode < 8 ? chCode + 1 : 2;
    if (nch !== 2) throw new Error('flac: ' + nch + ' channels');
    const ch = [new Int32Array(blockSize), new Int32Array(blockSize)];
    for (let c = 0; c < 2; c++) {
      let bps = sampleBits;
      if ((chCode === 8 && c === 1) || (chCode === 9 && c === 0) || (chCode === 10 && c === 1)) bps++;
      subframe(ch[c], blockSize, bps);
    }
    align(); readBits(16);                         // CRC-16
    if (chCode === 8) for (let i = 0; i < blockSize; i++) ch[1][i] = ch[0][i] - ch[1][i];                       // left / side
    else if (chCode === 9) for (let i = 0; i < blockSize; i++) ch[0][i] = ch[0][i] + ch[1][i];                  // side / right
    else if (chCode === 10) for (let i = 0; i < blockSize; i++) {                                               // mid / side
      const side = ch[1][i]; let mid = ch[0][i] * 2 + (side & 1);
      ch[0][i] = (mid + side) >> 1; ch[1][i] = (mid - side) >> 1;
    }
    for (let i = 0; i < blockSize && op < nSamples; i++, op++) { out[op * 2] = ch[0][i]; out[op * 2 + 1] = ch[1][i]; }
  }
  return { samples: out, used: pos };

  function subframe(buf, n, bps) {
    readBits(1);
    const type = readBits(6);
    let wasted = 0;
    if (readBits(1)) wasted = readUnary() + 1;
    bps -= wasted;
    if (type === 0) { const v = readSigned(bps); buf.fill(v); }
    else if (type === 1) { for (let i = 0; i < n; i++) buf[i] = readSigned(bps); }
    else if (type >= 8 && type <= 15) {
      const order = type & 7;
      for (let i = 0; i < order; i++) buf[i] = readSigned(bps);
      residual(buf, n, order);
      for (let i = order; i < n; i++) {
        let p;
        switch (order) {
          case 0: p = 0; break;
          case 1: p = buf[i - 1]; break;
          case 2: p = 2 * buf[i - 1] - buf[i - 2]; break;
          case 3: p = 3 * buf[i - 1] - 3 * buf[i - 2] + buf[i - 3]; break;
          default: p = 4 * buf[i - 1] - 6 * buf[i - 2] + 4 * buf[i - 3] - buf[i - 4];
        }
        buf[i] += p;
      }
    } else if (type >= 32) {
      const order = (type & 31) + 1;
      for (let i = 0; i < order; i++) buf[i] = readSigned(bps);
      const prec = readBits(4) + 1, shift = readSigned(5);
      const coef = new Array(order);
      for (let i = 0; i < order; i++) coef[i] = readSigned(prec);
      residual(buf, n, order);
      for (let i = order; i < n; i++) {
        let s = 0;
        for (let j = 0; j < order; j++) s += coef[j] * buf[i - 1 - j];
        buf[i] += shift >= 0 ? Math.floor(s / 2 ** shift) : s * 2 ** -shift;
      }
    } else throw new Error('flac: subframe type ' + type);
    if (wasted) for (let i = 0; i < n; i++) buf[i] *= 2 ** wasted;
  }
  function residual(buf, n, order) {
    const method = readBits(2);
    if (method > 1) throw new Error('flac: residual method ' + method);
    const pbits = method === 0 ? 4 : 5, esc = method === 0 ? 15 : 31;
    const porder = readBits(4), nparts = 1 << porder;
    let i = order;
    for (let p = 0; p < nparts; p++) {
      const cnt = (n >> porder) - (p === 0 ? order : 0);
      const k = readBits(pbits);
      if (k === esc) {
        const nb = readBits(5);
        for (let j = 0; j < cnt; j++) buf[i++] = readSigned(nb);
      } else {
        for (let j = 0; j < cnt; j++) {
          const q = readUnary();
          const u = q * 2 ** k + (k ? readBits(k) : 0);
          buf[i++] = (u & 1) ? -((u + 1) / 2) : u / 2;
        }
      }
    }
  }
}
