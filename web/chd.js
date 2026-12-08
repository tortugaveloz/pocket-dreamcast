// chd.js : a reader of CHD v5 files (MAME's compressed hunks of data) as chdman makes them from a CD or a GD-ROM: the header, the (compressed) map, the
// metadata chain with the track list, and the cd codecs cdlz / cdzl / cdfl / cdzs. Everything is read through read(offset, length) -> Promise<Uint8Array>,
// so a file of a gigabyte is never held in memory: a hunk (8 frames of 2448 bytes) at a time. Nothing leaves the machine.
import { inflateSync } from './vendor/fflate.js';
import { decompress as zstdDecompress } from './vendor/fzstd.js';
import { lzmaDecode } from './lzma.js';
import { flacDecode } from './flac.js';
import { eccGenerate, SYNC } from './ecc.js';

const FRAME = 2448, SECTOR = 2352, SUBCODE = 96;
const T_NONE = 4, T_SELF = 5, T_PARENT = 6, T_RLE_SMALL = 7, T_RLE_LARGE = 8, T_SELF_0 = 9, T_SELF_1 = 10, T_PARENT_SELF = 11, T_PARENT_0 = 12, T_PARENT_1 = 13;
const tag = (s) => (s.charCodeAt(0) << 24 | s.charCodeAt(1) << 16 | s.charCodeAt(2) << 8 | s.charCodeAt(3)) >>> 0;
const be = (b, o, n) => { let v = 0; for (let i = 0; i < n; i++) v = v * 256 + b[o + i]; return v; };

class Bits {                                           // a big-endian bit reader
  constructor(b) { this.b = b; this.p = 0; }
  peek(n) { let v = 0; for (let i = 0; i < n; i++) { const q = this.p + i, by = this.b[q >> 3] || 0; v = (v << 1) | ((by >> (7 - (q & 7))) & 1); } return v; }
  read(n) { const v = this.peek(n); this.p += n; return v; }
}
function huffman(numcodes, maxbits, br) {              // the map's tree: run-length coded code lengths, canonical codes
  const nb = maxbits >= 16 ? 5 : maxbits >= 8 ? 4 : 3, len = new Uint8Array(numcodes);
  for (let n = 0; n < numcodes;) {
    const v = br.read(nb);
    if (v !== 1) len[n++] = v;
    else {
      const w = br.read(nb);
      if (w === 1) len[n++] = 1;
      else { let rep = br.read(nb) + 3; while (rep--) len[n++] = w; }
    }
  }
  const histo = new Uint32Array(33), code = new Uint32Array(numcodes);
  for (let i = 0; i < numcodes; i++) if (len[i] <= 32) histo[len[i]]++;
  let start = 0;
  for (let c = 32; c > 0; c--) { const next = (start + histo[c]) >>> 1; histo[c] = start; start = next; }
  for (let i = 0; i < numcodes; i++) if (len[i]) code[i] = histo[len[i]]++;
  const lut = new Uint16Array(1 << maxbits);
  for (let i = 0; i < numcodes; i++) if (len[i]) {
    const shift = maxbits - len[i], s = code[i] << shift;
    for (let k = 0; k < (1 << shift); k++) lut[s + k] = (i << 5) | len[i];
  }
  return () => { const e = lut[br.peek(maxbits)]; br.p += e & 31; return e >> 5; };
}

export class Chd {
  static async open(read, size) {
    const h = await read(0, 124);
    if (String.fromCharCode(...h.subarray(0, 8)) !== 'MComprHD') throw new Error('not a CHD file');
    const version = be(h, 12, 4);
    if (version !== 5) throw new Error('CHD version ' + version + ': only version 5 (chdman 0.15 and later) is supported. Convert it with a current chdman (chdman copy -i old.chd -o new.chd)');
    const c = new Chd();
    c.read = read;
    c.compressors = [0, 1, 2, 3].map((i) => be(h, 16 + 4 * i, 4));
    c.logicalBytes = be(h, 32, 8); c.mapOffset = be(h, 40, 8); c.metaOffset = be(h, 48, 8);
    c.hunkBytes = be(h, 56, 4); c.unitBytes = be(h, 60, 4);
    c.rawSha1 = [...h.subarray(64, 84)].map((x) => x.toString(16).padStart(2, '0')).join('');
    c.hunkCount = Math.ceil(c.logicalBytes / c.hunkBytes);
    if (c.compressors[0] === 0) throw new Error('uncompressed CHD: not supported');
    await c.readMap();
    await c.readMeta();
    c.cache = new Map();
    return c;
  }
  async readMap() {
    const hd = await this.read(this.mapOffset, 16);
    const mapBytes = be(hd, 0, 4), first = be(hd, 4, 6), lengthBits = hd[12], selfBits = hd[13], parentBits = hd[14];
    const data = await this.read(this.mapOffset + 16, mapBytes);
    const br = new Bits(data), dec = huffman(16, 8, br);
    const types = new Uint8Array(this.hunkCount);
    let rep = 0, last = 0;
    for (let i = 0; i < this.hunkCount; i++) {
      if (rep > 0) { types[i] = last; rep--; continue; }
      const v = dec();
      if (v === T_RLE_SMALL) { types[i] = last; rep = 2 + dec(); }
      else if (v === T_RLE_LARGE) { types[i] = last; rep = 2 + 16 + (dec() << 4); rep += dec(); }
      else types[i] = last = v;
    }
    const n = this.hunkCount;
    this.mapType = new Uint8Array(n); this.mapLen = new Uint32Array(n); this.mapOff = new Float64Array(n); this.mapCrc = new Uint16Array(n);
    let cur = first, lastSelf = 0, lastParent = 0;
    for (let i = 0; i < n; i++) {
      let type = types[i], off = cur, len = 0, crc = 0;
      switch (type) {
        case 0: case 1: case 2: case 3: len = br.read(lengthBits); cur += len; crc = br.read(16); break;
        case T_NONE: len = this.hunkBytes; cur += len; crc = br.read(16); break;
        case T_SELF: off = br.read(selfBits); lastSelf = off; break;
        case T_PARENT: off = br.read(parentBits); lastParent = off; break;
        case T_SELF_1: lastSelf++; /* fallthrough */
        case T_SELF_0: type = T_SELF; off = lastSelf; break;
        case T_PARENT_SELF: type = T_PARENT; off = Math.floor(i * this.hunkBytes / this.unitBytes); lastParent = off; break;
        case T_PARENT_1: lastParent += this.hunkBytes / this.unitBytes; /* fallthrough */
        case T_PARENT_0: type = T_PARENT; off = lastParent; break;
        default: throw new Error('CHD map: unknown hunk type ' + type);
      }
      this.mapType[i] = type; this.mapLen[i] = len; this.mapOff[i] = off; this.mapCrc[i] = crc;
    }
  }
  async readMeta() {
    this.meta = [];
    let o = this.metaOffset;
    while (o) {
      const e = await this.read(o, 16), len = be(e, 5, 3);
      const d = await this.read(o + 16, len);
      this.meta.push({ tag: String.fromCharCode(...e.subarray(0, 4)), data: new TextDecoder().decode(d).replace(/\0+$/, '') });
      o = be(e, 8, 8);
    }
  }
  // the disc's tracks as the metadata lists them (CHT2 / CHTR: a CD; CHGD: a GD-ROM, with PAD frames between the areas)
  tracks() {
    const out = [];
    for (const m of this.meta) {
      if (!['CHT2', 'CHTR', 'CHGD', 'CHGT'].includes(m.tag)) continue;
      const g = (k) => { const r = new RegExp(k + ':(\\S+)').exec(m.data); return r ? r[1] : null; };
      out.push({ tag: m.tag, n: +g('TRACK'), type: g('TYPE'), subtype: g('SUBTYPE'), frames: +g('FRAMES'), pad: +(g('PAD') || 0), pregap: +(g('PREGAP') || 0), pgtype: g('PGTYPE') || '', postgap: +(g('POSTGAP') || 0) });
    }
    let at = 0;                                        // where each track's frames start in the CHD: every track is padded to a multiple of 4 frames
    for (const t of out) { t.chdStart = at; at += t.frames + ((4 - t.frames % 4) % 4); }
    return out;
  }
  async hunk(i) {
    const hit = this.cache.get(i);
    if (hit) return hit;
    const type = this.mapType[i], len = this.mapLen[i], off = this.mapOff[i];
    let out;
    if (type === T_NONE) out = await this.read(off, this.hunkBytes);
    else if (type === T_SELF) out = await this.hunk(off);
    else if (type <= 3) out = this.codec(this.compressors[type], await this.read(off, len));
    else throw new Error('CHD hunk ' + i + ': type ' + type + ' (a parent CHD is needed)');
    if (this.cache.size > 64) this.cache.delete(this.cache.keys().next().value);
    this.cache.set(i, out);
    return out;
  }
  codec(c, src) {
    const frames = this.hunkBytes / FRAME;
    if (c !== tag('cdlz') && c !== tag('cdzl') && c !== tag('cdfl') && c !== tag('cdzs')) throw new Error('CHD codec ' + String.fromCharCode(c >>> 24, (c >> 16) & 255, (c >> 8) & 255, c & 255) + ' is not supported (a disc is cdlz / cdzl / cdfl / cdzs)');
    let base, sub, flags = null;
    if (c === tag('cdfl')) {                           // cdfl: the audio's FLAC frames, then the subcode's deflate; no ECC flags, no length field (audio has no ECC)
      const r = flacDecode(src, frames * SECTOR / 4);
      base = new Uint8Array(frames * SECTOR);
      for (let k = 0; k < r.samples.length; k++) { base[2 * k] = (r.samples[k] >> 8) & 255; base[2 * k + 1] = r.samples[k] & 255; }
      sub = inflateSync(src.subarray(r.used), { out: new Uint8Array(frames * SUBCODE) });
    } else {                                           // cdlz / cdzl / cdzs: the ECC flags (a bit a frame), the base data's length, the base data, the subcode
      const eccBytes = Math.ceil(frames / 8), lenBytes = this.hunkBytes < 65536 ? 2 : 3;
      const baseLen = lenBytes === 2 ? be(src, eccBytes, 2) : be(src, eccBytes, 3), head = eccBytes + lenBytes;
      const baseSrc = src.subarray(head, head + baseLen), subSrc = src.subarray(head + baseLen);
      flags = src;
      if (c === tag('cdzs')) { base = zstdDecompress(baseSrc, new Uint8Array(frames * SECTOR)); sub = zstdDecompress(subSrc, new Uint8Array(frames * SUBCODE)); }
      else {
        base = c === tag('cdlz') ? lzmaDecode(baseSrc, frames * SECTOR) : inflateSync(baseSrc, { out: new Uint8Array(frames * SECTOR) });
        sub = inflateSync(subSrc, { out: new Uint8Array(frames * SUBCODE) });
      }
    }
    const out = new Uint8Array(this.hunkBytes);
    for (let f = 0; f < frames; f++) {
      out.set(base.subarray(f * SECTOR, (f + 1) * SECTOR), f * FRAME);
      out.set(sub.subarray(f * SUBCODE, (f + 1) * SUBCODE), f * FRAME + SECTOR);
      if (flags && (flags[f >> 3] & (1 << (f & 7)))) { out.set(SYNC, f * FRAME); eccGenerate(out, f * FRAME); }
    }
    return out;
  }
  // frame n of the CHD (2448 bytes: 2352 of sector and 96 of subcode)
  async frame(n) {
    const per = this.hunkBytes / FRAME, h = await this.hunk(Math.floor(n / per)), k = (n % per) * FRAME;
    return h.subarray(k, k + FRAME);
  }
}
