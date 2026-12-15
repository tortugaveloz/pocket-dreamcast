// disc.js : a Dreamcast disc as a CHD holds it -> the files the Pocket core needs (a port of tools/make_disc_image.py and tools/make_disc_json.py).
//   readDisc(chd)  the tracks (their place in the disc, from the CHD's metadata and the sector headers), the IP.BIN's fields
//   makeJson(...)  the instance JSON the core's Game slot takes (bridge memory writes, the data slots)
//   exportTracks   the raw 2352-byte sector files, one a track (what a Redump dump has), written through a sink
// The layout is the core's: the files of the single-density area are placed from LBA 0, those of the high-density area from LBA 45000, one after the other.
export const SEC = 2352, FRAME = 2448, HD_LBA = 45000, MAXT = 10, MAXW = 16, TKB = 0x05000000;

const bcd = (x) => (x >> 4) * 10 + (x & 15);
const isSync = (f) => f[0] === 0 && f[11] === 0 && f.subarray(1, 11).every((b) => b === 255);
const ascii = (b) => String.fromCharCode(...b).replace(/[^\x20-\x7e]/g, ' ').replace(/\s+$/, '');

export async function readDisc(chd) {
  const meta = chd.tracks();
  if (!meta.length) throw new Error('the CHD has no track list (no CHT2 / CHGD metadata): it is not a CD or a GD-ROM image');
  const tracks = [];
  let hd = false;
  for (const m of meta) {
    const audio = m.type === 'AUDIO';
    if (!audio && !['MODE1_RAW', 'MODE2_RAW', 'MODE2_FORM_MIX'].includes(m.type)) throw new Error('track ' + m.n + ' is ' + m.type + ': only raw 2352-byte tracks (MODE1_RAW, AUDIO) are supported');
    if (m.subtype !== 'NONE') throw new Error('track ' + m.n + ' has subcode data (' + m.subtype + '): not supported');
    const t = { n: m.n, mode: audio ? 'AUDIO' : m.type === 'MODE1_RAW' ? 'MODE1/2352' : 'MODE2/2352', ctrl: audio ? 0 : 4, sectors: m.frames, pregap: m.pregap, chdStart: m.chdStart, headerLba: null, firstData: null };
    if (!audio) {                                  // the first data sector's header (its absolute address) places the file: the sectors before it are the pregap
      for (let k = 0; k < Math.min(m.frames, 1200); k++) {
        const f = await chd.frame(m.chdStart + k);
        if (isSync(f)) { t.headerLba = (bcd(f[12]) * 60 + bcd(f[13])) * 75 + bcd(f[14]) - 150 - k; t.firstData = k; break; }
      }
      if (t.headerLba !== null && t.headerLba >= HD_LBA) hd = true;
    }
    t.hd = hd;
    tracks.push(t);
  }
  layout(tracks);
  const warnings = [];
  for (const t of tracks) if (t.headerLba !== null && t.headerLba !== t.lba) warnings.push('track ' + t.n + ': its sector headers say the file starts at LBA ' + t.headerLba + ' and the layout puts it at ' + t.lba);
  // the IP.BIN: the first data sector of the disc's last data track (the high-density area's, else the first), "SEGA SEGAKATANA " at the user data's start
  let ip = null;
  for (const t of [...tracks].reverse()) {
    if (t.firstData === null) continue;
    const f = await chd.frame(t.chdStart + t.firstData);
    if (ascii(f.subarray(16, 32)) === 'SEGA SEGAKATANA') {
      const d = f.subarray(16, 16 + 256);
      ip = { areas: ascii(d.subarray(0x30, 0x38)).replace(/ /g, ''), title: ascii(d.subarray(0x80, 0x100)), product: ascii(d.subarray(0x40, 0x4A)), version: ascii(d.subarray(0x4A, 0x50)), date: ascii(d.subarray(0x50, 0x60)), maker: ascii(d.subarray(0x70, 0x80)) };
      break;
    }
  }
  return { tracks, ip, warnings };
}

export function layout(tracks) {
  let ld = 0, hd = HD_LBA;
  for (const t of tracks) {
    const cur = t.hd ? hd : ld;
    t.lba = cur; t.start = cur + t.pregap; t.end = cur + t.sectors;       // (the file holds its pregap; the track's TOC entry is at INDEX 01)
    if (t.hd) hd = t.end; else ld = t.end;
  }
  return tracks;
}

function toc(tracks, hd) {
  const area = tracks.filter((t) => t.hd === hd), b = new Uint8Array(408).fill(255);
  const be24 = (fad) => [(fad >> 16) & 255, (fad >> 8) & 255, fad & 255];
  for (const t of area) b.set([t.ctrl << 4 | 1, ...be24(t.start + 150)], (t.n - 1) * 4);
  const f = area[0], l = area[area.length - 1];
  b.set([f.ctrl << 4 | 1, f.n, 0, 0], 396); b.set([l.ctrl << 4 | 1, l.n, 0, 0], 400); b.set([l.ctrl << 4 | 1, ...be24(l.end + 150)], 404);
  return b;
}
export function infoBlock(tracks) {
  const b = new Uint8Array(1024 * 4), hasHd = tracks.some((t) => t.hd);
  b.set(toc(tracks, false), 0);
  let ntoc = 1;
  if (hasHd) { b.set(toc(tracks, true), 0x200); ntoc = 2; }
  b[0x400] = hasHd ? 0x80 : 0x10; b[0x401] = ntoc;
  const last = tracks[tracks.length - 1], be24 = (fad) => [(fad >> 16) & 255, (fad >> 8) & 255, fad & 255];
  const ses = [[ntoc, last.end + 150], [1, tracks.find((t) => !t.hd).start + 150]];
  if (hasHd) ses.push([2, tracks.find((t) => t.hd).start + 150]);
  b[0x402] = ses.length;
  ses.forEach(([n, fad], i) => b.set([n, ...be24(fad)], 0x408 + 4 * i));
  return b;
}
const bswap32 = (v) => (((v & 255) << 24) | ((v >>> 8 & 255) << 16) | ((v >>> 16 & 255) << 8) | (v >>> 24)) >>> 0;
const hex = (v) => '0x' + v.toString(16).toUpperCase().padStart(8, '0');

// the memory writes the Pocket makes when the instance loads (rtl/soc/dc_discfeed.sv: the bridge addresses from 0x05000000, at most 16)
export function writes(tracks, limit = MAXW) {
  if (tracks.length > MAXT) throw new Error(tracks.length + ' tracks: the core takes ' + MAXT + ' (data slots 2 to 11)');
  const ib = infoBlock(tracks), info = new Uint32Array(ib.buffer);
  const dflt = (i) => (i < 99 || (i >= 128 && i < 227)) ? 0xFFFFFFFF : 0;
  const w = [];
  for (let i = 0; i < 264; i++) if (info[i] !== dflt(i)) w.push([TKB + 4 * i, info[i]]);
  tracks.forEach((t, k) => { if (k || t.lba) w.push([TKB + 0x800 + 4 * k, t.lba]); });          // (track 0's file at LBA 0 is the table's reset value: no write)
  w.push([TKB + 0xFFC, ((0x4443 << 16) | tracks.length) >>> 0]);
  if (w.length > limit) throw new Error(w.length + ' memory writes: the Pocket hangs on more than ' + MAXW + ' (the disc has too many tracks for its table)');
  return w;
}

export const REGIONS = { J: 'jp', U: 'usa', E: 'eu' };
// the file names of a track: <game> (Track N).bin, as Redump names them
export const trackFile = (game, t) => game + ' (Track ' + t.n + ').bin';

export const TBL_SLOT = 20;

// the disc's files: the tracks of each area joined into one file (the sectors of an area are contiguous in the layout), in the order of the areas
export function areas(disc) {
  const out = [];
  for (const hd of [false, true]) { const ts = disc.tracks.filter((t) => t.hd === hd); if (ts.length) out.push(ts); }
  return out;
}
export const areaFile = (game, n) => game + ' (Area ' + (n + 1) + ').bin';

// the 4 KB track table the Pocket loads at bridge address 0x05000000 (rtl/soc/dc_discfeed.sv): the information block's words 0-511, each file's first LBA from +0x800, the mark at +0xFFC
export function trackTable(disc, mode = autoMode(disc)) {
  const t = new Uint8Array(4096), v = new DataView(t.buffer);
  t.set(infoBlock(disc.tracks).subarray(0, 0x800), 0);
  const first = mode === 'tracks' ? disc.tracks.map((x) => x.lba) : areas(disc).map((a) => a[0].lba);       // the first sector of each file
  first.forEach((l, k) => v.setUint32(0x800 + 4 * k, l, true));
  v.setUint32(0xFFC, ((0x4443 << 16) | first.length) >>> 0, true);
  return t;
}
// a disc of up to MAXF tracks is written as its own tracks (Redump's layout: a .bin a track); more tracks are joined by area
export const MAXF = 15;
export const autoMode = (disc) => (disc.tracks.length <= MAXF ? 'tracks' : 'merge');
// a standard cue sheet of the tracks written as separate files (REM HIGH-DENSITY AREA as Redump writes it for a GD-ROM)
export function cueText(disc, game) {
  const L = [], f2 = (n) => String(n).padStart(2, '0');
  let hd = false;
  for (const t of disc.tracks) {
    if (t.n === 1 || (t.hd && !hd)) L.push(t.hd ? 'REM HIGH-DENSITY AREA' : 'REM SINGLE-DENSITY AREA');
    hd = hd || t.hd;
    L.push('FILE "' + trackFile(game, t) + '" BINARY', '  TRACK ' + f2(t.n) + ' ' + t.mode);
    if (t.pregap) { const p = t.pregap; L.push('    INDEX 00 00:00:00', '    INDEX 01 ' + f2(Math.floor(p / 4500)) + ':' + f2(Math.floor(p / 75) % 60) + ':' + f2(p % 75)); }
    else L.push('    INDEX 01 00:00:00');
  }
  return L.join('\n') + '\n';
}
export const tableFile = (game) => game + '.tbl';

// opts: { game, region: bool (BIOS and flash named by the disc's region, files in the common folder), mode: 'tracks' | 'merge' | 'writes' (default: the disc's own tracks up to MAXF of them, else joined by area; 'writes' is the earlier format, the table as memory writes) }
export function makeJson(disc, opts) {
  const { tracks, ip } = disc, game = opts.game;
  const slots = [];
  let note = '';
  if (opts.region) {
    const areasStr = ip ? ip.areas : '', cand = [...'UJE'].filter((c) => areasStr.includes(c)); if (!cand.length) cand.push('U');
    const stem = (s) => 'dc_' + s + '_' + REGIONS[cand[0]] + '.bin';
    slots.push({ id: 0, filename: stem('boot') }, { id: 1, filename: stem('flash') });
    note = 'BIOS ' + stem('boot') + ', flash ' + stem('flash') + ' (the disc is ' + (areasStr || 'of no known region') + ')';
  }
  const pre = opts.region ? game + '/' : '';
  let mem = [];
  const mode = opts.mode || autoMode(disc);
  if (mode === 'writes') {
    const w = writes(tracks);
    tracks.forEach((t, k) => slots.push({ id: 2 + k, filename: pre + trackFile(game, t) }));
    mem = w.map(([a, v]) => ({ address: hex(a), data: hex(bswap32(v)) }));
  } else {
    if (mode === 'tracks') tracks.forEach((t, k) => slots.push({ id: 2 + k, filename: pre + trackFile(game, t) }));
    else areas(disc).forEach((a, k) => slots.push({ id: 2 + k, filename: pre + areaFile(game, k) }));
    slots.push({ id: TBL_SLOT, filename: pre + tableFile(game) });
  }
  // the memory card (slot 21, nonvolatile, parameters 0x20 in both cores' data.json): named here, so that the Pocket keeps it in Saves/dreamcast/common/<game>.vmu for both cores
  slots.push({ id: 21, filename: game + '.vmu' });
  const inst = { instance: { magic: 'APF_VER_1', data_path: opts.region ? '' : game + '/', data_slots: slots, memory_writes: mem } };
  return { json: JSON.stringify(inst, null, 4), note };
}

function swapBytes(b, at, n) { for (let i = at; i < at + n; i += 2) { const x = b[i]; b[i] = b[i + 1]; b[i + 1] = x; } }

// patcher (patches.js makePatcher, optional): changes the sectors that hold a known game's code while they are written
// the disc's files through sink.openFile(name) -> { write(Uint8Array), close() }: the tracks as they are (a .bin a track and a cue sheet) or each area's tracks joined into one file, and the track table
export async function exportDisc(chd, disc, game, sink, progress = () => {}, mode = autoMode(disc), patcher = null) {
  const total = disc.tracks.reduce((s, t) => s + t.sectors, 0);
  let done = 0;
  const groups = mode === 'tracks' ? disc.tracks.map((t) => [t]) : areas(disc);
  for (let n = 0; n < groups.length; n++) {
    const out = await sink.openFile(mode === 'tracks' ? trackFile(game, groups[n][0]) : areaFile(game, n));
    const BATCH = 256;
    let buf = new Uint8Array(BATCH * SEC), k = 0;
    for (const t of groups[n]) {
      for (let i = 0; i < t.sectors; i++) {
        const f = await chd.frame(t.chdStart + i);
        buf.set(f.subarray(0, SEC), k * SEC);
        if (t.mode === 'AUDIO') swapBytes(buf, k * SEC, SEC);         // a CHD holds audio big-endian; the .bin (and the core) have Red Book's order, the left sample's low byte first
        else if (patcher) patcher.apply(buf.subarray(k * SEC, (k + 1) * SEC));      // (patches.js: a known game's own code, fixed in the sector)
        if (++k === BATCH) { await out.write(buf.slice(0, k * SEC)); k = 0; }
        if (++done % 2000 === 0) progress(done / total, t);
      }
    }
    if (k) await out.write(buf.slice(0, k * SEC));
    await out.close();
  }
  if (mode === 'tracks') { const c = await sink.openFile(game + '.cue'); await c.write(new TextEncoder().encode(cueText(disc, game))); await c.close(); }
  const tb = await sink.openFile(tableFile(game)); await tb.write(trackTable(disc, mode)); await tb.close();
  progress(1, null);
}
