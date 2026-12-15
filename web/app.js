// app.js : the page's logic. A CHD is read in place (File.slice), decoded a hunk at a time, and the track files are written to a folder the user picks
// (File System Access API) or offered as downloads. No network use at all.
import { Chd } from './chd.js';
import { readDisc, makeJson, exportDisc, areas, autoMode, MAXF } from './disc.js';
import { detect, makePatcher } from './patches.js';
import { vmsPlan } from './vms.js';
import { zipSync } from './vendor/fflate.js';

const $ = (id) => document.getElementById(id);
let chd = null, disc = null, jsonOk = null, fileName = '', known = null;
const msg = (el, cls, text) => { const d = document.createElement('div'); d.className = 'msg ' + cls; d.textContent = text; el.appendChild(d); };
const clean = (s) => s.replace(/[\\/:*?"<>|\u0000-\u001f]/g, ' ').replace(/\s+/g, ' ').replace(/[. ]+$/, '').trim();
const mb = (n) => n >= 1 << 30 ? (n / (1 << 30)).toFixed(2) + ' GB' : (n / (1 << 20)).toFixed(1) + ' MB';

const curMode = () => ($('keep').checked ? 'tracks' : 'merge');
const drop = $('drop'), fileInput = $('file');
drop.addEventListener('click', () => fileInput.click());
drop.addEventListener('dragover', (e) => { e.preventDefault(); drop.classList.add('over'); });
drop.addEventListener('dragleave', () => drop.classList.remove('over'));
drop.addEventListener('drop', (e) => { e.preventDefault(); drop.classList.remove('over'); pick(e.dataTransfer.files); });
fileInput.addEventListener('change', () => { pick(fileInput.files); });

// the files dropped: .vms files are VMU games (the VMU core), anything else is taken as a CHD (the first one)
function pick(files) {
  files = [...files];
  const vms = files.filter((f) => /\.vms$/i.test(f.name));
  if (vms.length) loadVms(vms); else if (files[0]) load(files[0]);
}

let vmus = [];
async function loadVms(files) {
  for (const id of ['readmsg', 'discmsg', 'outmsg', 'vmulist', 'vmsg']) $(id).textContent = '';
  $('info').hidden = $('opts').hidden = true; chd = disc = known = null; $('patchopt').hidden = true;
  vmus = [];
  for (const f of files) {
    const p = vmsPlan(f.name, new Uint8Array(await f.arrayBuffer()));
    if (p.ok) { if (vmus.some((v) => v.stem === p.stem)) { msg($('vmulist'), 'warn', f.name + ': skipped, another file has the same name'); continue; } vmus.push(p); msg($('vmulist'), 'ok', f.name + ' (' + p.bytes.length + ' bytes): ' + p.jsonName); }
    else msg($('vmulist'), 'warn', f.name + ': skipped, ' + p.why);
  }
  $('vsave').hidden = !window.showDirectoryPicker; $('vsave').disabled = $('vdl').disabled = !vmus.length;
  $('vmucard').hidden = false;
}

// the card's Assets/dreamcast folder from the folder the user picks (the Assets folder of the card, its dreamcast folder, or any folder: a dreamcast folder is made in it)
async function pickDreamcast() {
  let root;
  try { root = await window.showDirectoryPicker({ mode: 'readwrite', id: 'pocket-assets' }); } catch (e) { return null; }
  if (root.name.toLowerCase() === 'dreamcast') return root;
  if (root.name.toLowerCase() !== 'assets') root = await root.getDirectoryHandle('Assets', { create: true });
  return root.getDirectoryHandle('dreamcast', { create: true });
}
const writeFile = async (dir, name, data) => { const w = await (await dir.getFileHandle(name, { create: true })).createWritable(); await w.write(data); await w.close(); };

$('vsave').addEventListener('click', async () => {
  $('vmsg').textContent = '';
  try {
    const dc = await pickDreamcast(); if (!dc) return;
    const jd = await (await dc.getDirectoryHandle('tortuga.DreamcastVMU', { create: true })).getDirectoryHandle('VMU', { create: true });
    const cd = await (await dc.getDirectoryHandle('common', { create: true })).getDirectoryHandle('VMU', { create: true });
    for (const v of vmus) { await writeFile(cd, v.vmsName, v.bytes); await writeFile(jd, v.jsonName, v.json); }
    msg($('vmsg'), 'ok', 'Done: ' + vmus.length + ' game(s) written to ' + dc.name + '/ on the card. Eject it safely before putting it in the Pocket.');
  } catch (e) { msg($('vmsg'), 'bad', e.message); }
});
$('vdl').addEventListener('click', () => {
  const z = {}, enc = new TextEncoder();
  for (const v of vmus) { z['Assets/dreamcast/tortuga.DreamcastVMU/VMU/' + v.jsonName] = enc.encode(v.json); z['Assets/dreamcast/common/VMU/' + v.vmsName] = v.bytes; }
  const a = document.createElement('a'); a.href = URL.createObjectURL(new Blob([zipSync(z, { level: 0 })], { type: 'application/zip' })); a.download = 'vmu-games.zip';
  document.body.appendChild(a); a.click(); a.remove(); setTimeout(() => URL.revokeObjectURL(a.href), 60000);
  msg($('vmsg'), 'ok', 'vmu-games.zip downloaded: unpack it in the root of the SD card.');
});

async function load(file) {
  for (const id of ['readmsg', 'discmsg', 'outmsg']) $(id).textContent = '';
  $('vmucard').hidden = true; vmus = [];
  $('info').hidden = $('opts').hidden = true; chd = disc = known = null; $('patchopt').hidden = true;
  fileName = file.name;
  try {
    chd = await Chd.open(async (o, l) => new Uint8Array(await file.slice(o, o + l).arrayBuffer()), file.size);
    disc = await readDisc(chd);
  } catch (e) { msg($('readmsg'), 'bad', e.message); return; }
  msg($('readmsg'), 'ok', file.name + ': ' + mb(file.size) + ', ' + chd.hunkCount + ' hunks, ' + disc.tracks.length + ' tracks');
  show();
}

function show() {
  const ip = disc.ip, tb = $('tracks').querySelector('tbody');
  $('ipinfo').textContent = '';
  const rows = ip ? [['Title', ip.title], ['Product', ip.product + ' ' + ip.version], ['Date', ip.date], ['Regions', ip.areas || '(none)'], ['Maker', ip.maker]] : [['IP.BIN', 'not found: this does not look like a Dreamcast disc']];
  for (const [k, v] of rows) { const dt = document.createElement('dt'), dd = document.createElement('dd'); dt.textContent = k; dd.textContent = v; $('ipinfo').append(dt, dd); }
  tb.textContent = '';
  for (const t of disc.tracks) {
    const tr = document.createElement('tr');
    for (const v of [t.n, t.mode, t.hd ? 'high density' : 'single density', t.lba, t.sectors, mb(t.sectors * 2352)]) { const td = document.createElement('td'); td.textContent = v; tr.appendChild(td); }
    tb.appendChild(tr);
  }
  for (const w of disc.warnings) msg($('discmsg'), 'warn', w);
  if (!ip) msg($('discmsg'), 'warn', 'No IP.BIN (the "SEGA SEGAKATANA" boot sector) was found.');
  known = detect(ip);                                  // a disc with a known fix (patches.js): applied while the files are written
  $('patchopt').hidden = !known; $('patch').checked = true;
  if (known) { $('patchtext').textContent = known.name + ' detected: ' + known.summary + ' patch'; msg($('discmsg'), 'ok', known.name + ' detected: ' + known.summary + ' patch will be applied to the files (untick it under the options to keep the disc as it is).'); }
  $('game').value = clean(fileName.replace(/\.chd$/i, ''));
  $('keep').checked = disc.tracks.length <= MAXF; $('keep').disabled = disc.tracks.length > MAXF;
  $('keephelp').textContent = disc.tracks.length > MAXF ? 'This disc has ' + disc.tracks.length + ' tracks: the core takes up to ' + MAXF + ' files, so the tracks of each area are joined.' : '';
  $('info').hidden = false; $('opts').hidden = false;
  update();
}

function update() {
  $('outmsg').textContent = '';
  try { jsonOk = makeJson(disc, { game: clean($('game').value), region: $('region').checked, mode: curMode() }); $('save').disabled = $('dl').disabled = false; $('regionhelp').textContent = jsonOk.note; }
  catch (e) {
    jsonOk = null; $('save').disabled = $('dl').disabled = true; $('regionhelp').textContent = '';
    msg($('outmsg'), 'bad', 'This disc cannot be loaded: ' + e.message);
  }
  $('save').hidden = !window.showDirectoryPicker;
}
$('game').addEventListener('input', update); $('region').addEventListener('change', update); $('keep').addEventListener('change', update);

async function run(sink) {
  const game = clean($('game').value), { json } = makeJson(disc, { game, region: $('region').checked, mode: curMode() });
  const p = $('prog'); p.hidden = false; p.value = 0;
  $('save').disabled = $('dl').disabled = true; $('outmsg').textContent = '';
  try {
    await sink.writeJson(game + '.json', json);
    const patcher = known && $('patch').checked ? makePatcher(known) : null;
    await exportDisc(chd, disc, game, sink, (f) => { p.value = f; }, curMode(), patcher);
    if (patcher) { const r = patcher.report(); msg($('outmsg'), r.ok ? 'ok' : 'warn', r.ok ? known.name + ' detected: ' + known.summary + ' patch applied (' + r.done.join(', ') + ').' : known.name + ': patch NOT applied for ' + r.missing.join(', ') + ' (another version of the game?).'); }
    msg($('outmsg'), 'ok', 'Done: ' + game + '.json, ' + (curMode() === 'tracks' ? disc.tracks.length + ' track files, ' + game + '.cue' : areas(disc).length + ' joined disc file(s)') + ' and the track table. ' + sink.where);
  } catch (e) { msg($('outmsg'), 'bad', e.message); }
  $('save').disabled = $('dl').disabled = false; p.hidden = true;
}

$('save').addEventListener('click', async () => {
  let dc;
  try { dc = await pickDreamcast(); } catch (e) { return msg($('outmsg'), 'bad', e.message); }
  if (!dc) return;
  const game = clean($('game').value);
  const common = await (await dc.getDirectoryHandle('common', { create: true })).getDirectoryHandle(game, { create: true });
  const inst = await dc.getDirectoryHandle('tortuga.Dreamcast', { create: true });
  const put = async (dir, name) => { const w = await (await dir.getFileHandle(name, { create: true })).createWritable(); return { write: (b) => w.write(b), close: () => w.close() }; };
  await run({
    where: 'Written to ' + (dc.name) + '/ on the card. Eject it safely before putting it in the Pocket.',
    writeJson: async (name, text) => { const f = await put(inst, name); await f.write(text); await f.close(); },
    openFile: (name) => put(common, name),
  });
});

$('dl').addEventListener('click', async () => {
  const save = (name, parts) => { const a = document.createElement('a'); a.href = URL.createObjectURL(new Blob(parts)); a.download = name; document.body.appendChild(a); a.click(); a.remove(); setTimeout(() => URL.revokeObjectURL(a.href), 60000); };
  await run({
    where: 'Downloaded: put the .json in /Assets/dreamcast/tortuga.Dreamcast/ and the .bin files in /Assets/dreamcast/common/<game>/ on the card.',
    writeJson: async (name, text) => save(name, [text]),
    openFile: async (name) => { const parts = []; return { write: async (b) => { parts.push(b); }, close: async () => save(name, parts) }; },
  });
});
