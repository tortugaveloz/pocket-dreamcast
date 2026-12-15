// vms.js : a VMU game (.vms) for the VMU core (tortuga.DreamcastVMU): the instance JSON that lets the core's Game slot pick it. A port of tools/make_vms_json.py
// (the page and the tool write the same JSON and the same paths; tests/test_vms.mjs compares them).
//   Assets/dreamcast/tortuga.DreamcastVMU/VMU/<name>.json   the Game slot's file
//   Assets/dreamcast/common/VMU/<name>.vms                  the game, where the JSON's slot 23 points
// The card is Saves/dreamcast/common/<name>.vmu (slot 21): created with the game on it if it does not exist, loaded as it is if it does.
export const MAX_VMS = 0x10000;                         // the core's staging RAM

const printable = (b, n) => { for (let i = 0; i < n; i++) if (b[i] < 32 || b[i] >= 127) return false; return true; };

// vmsPlan(fileName, bytes) -> { ok, stem, jsonName, json, vmsName, why }
export function vmsPlan(fileName, bytes) {
  const base = fileName.replace(/^.*[\\/]/, '').replace(/\.[^.]*$/, '');
  const stem = base.replace(/[\\/:*?"<>|]/g, '_');
  const no = (why) => ({ ok: false, stem, why });
  if (bytes.length === 0) return no('empty');
  if (bytes.length > MAX_VMS) return no(bytes.length + ' bytes: the core installs games up to 64 KiB');
  if (bytes.length >= 16 && printable(bytes, 16)) return no('starts with 16 printable characters: a data file, not a game');
  const inst = { instance: { magic: 'APF_VER_1', data_path: '', data_slots: [{ id: 21, filename: stem + '.vmu' }, { id: 23, filename: 'VMU/' + stem + '.vms' }], memory_writes: [] } };
  return { ok: true, stem, jsonName: stem + '.json', json: JSON.stringify(inst, null, 4), vmsName: stem + '.vms', bytes };
}
