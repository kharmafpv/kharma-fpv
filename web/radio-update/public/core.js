// 파일 처리: 목록, 백업 zip, 지우기, 쓰기, UF2 확인
import { fail } from "./i18n.js";
export const CLUSTER = 32768;
const KNOWN = ["RADIO", "MODELS", "SOUNDS", "SCRIPTS", "IMAGES", "LOGS", "FIRMWARE", "THEMES", "WIDGETS", "TEMPLATES", "SCREENSHOTS", "EEPROM"];
export const KEEP = ["RADIO", "MODELS", "EEPROM"];
// 운영체제가 만든 항목은 백업하지도 지우지도 않음
const isSystem = (n) => n.startsWith(".") || n === "System Volume Information" || n === "$RECYCLE.BIN";

export const onCard = (files) => files.reduce((s, f) => s + Math.ceil(f.size / CLUSTER) * CLUSTER, 0);

async function children(dir) {
  const out = [];
  for await (const h of dir.values()) out.push(h);
  return out.sort((a, b) => a.name.localeCompare(b.name));
}

export async function inspectCard(root) {
  const items = (await children(root)).filter((h) => !isSystem(h.name));
  const dirs = items.filter((h) => h.kind === "directory").map((h) => h.name);
  const known = dirs.filter((n) => KNOWN.includes(n.toUpperCase()));
  const uf2 = items.some((h) => h.name.toUpperCase() === "INFO_UF2.TXT");
  const empty = items.length === 0;
  // 문서 폴더 같은 엉뚱한 곳을 지우지 않도록, 조종기 폴더가 충분히 보일 때만 허용
  const ok = !uf2 && (empty || known.length >= 2 || (known.length === 1 && dirs.length === 1));
  return { ok, uf2, empty, dirs };
}

// 읽지 못한 폴더는 bad에 모으고 계속함
export async function walk(dir, only, prefix = "", bad = null, stop = () => false) {
  const out = [];
  let list;
  try { list = await children(dir); } catch (e) {
    if (!bad) throw e;
    bad.push({ path: prefix, error: e });
    return out;
  }
  for (const h of list) {
    if (stop()) throw stopped();
    if (isSystem(h.name)) continue;
    if (!prefix && only && !only.includes(h.name.toUpperCase())) continue;
    const p = prefix + h.name;
    if (h.kind === "directory") {
      out.push({ path: p + "/", dir: true });
      out.push(...(await walk(h, null, p + "/", bad, stop)));
    } else out.push({ path: p, handle: h });
  }
  return out;
}

const TABLE = Uint32Array.from({ length: 256 }, (_, n) => {
  for (let k = 0; k < 8; k++) n = n & 1 ? (n >>> 1) ^ 0xedb88320 : n >>> 1;
  return n >>> 0;
});
export function crc32(bytes) {
  let c = 0xffffffff;
  for (let i = 0; i < bytes.length; i++) c = TABLE[(c ^ bytes[i]) & 255] ^ (c >>> 8);
  return (c ^ 0xffffffff) >>> 0;
}

// 압축하지 않는 zip(음성은 압축해도 거의 줄지 않음)
function header(entry, central) {
  const name = new TextEncoder().encode(entry.path);
  const buf = new Uint8Array((central ? 46 : 30) + name.length);
  const v = new DataView(buf.buffer);
  const d = new Date(entry.time);
  const year = Math.max(1980, d.getFullYear());
  v.setUint32(0, central ? 0x02014b50 : 0x04034b50, true);
  let o = 4;
  if (central) (v.setUint16(o, 20, true), (o += 2));
  v.setUint16(o, 20, true);
  v.setUint16(o + 2, 0x0800, true); // UTF-8 이름
  v.setUint16(o + 6, (d.getHours() << 11) | (d.getMinutes() << 5) | (d.getSeconds() >> 1), true);
  v.setUint16(o + 8, ((year - 1980) << 9) | ((d.getMonth() + 1) << 5) | d.getDate(), true);
  v.setUint32(o + 10, entry.crc, true);
  v.setUint32(o + 14, entry.size, true);
  v.setUint32(o + 18, entry.size, true);
  v.setUint16(o + 22, name.length, true);
  if (central) {
    v.setUint32(38, entry.dir ? 0x10 : 0, true);
    v.setUint32(42, entry.offset, true);
  }
  buf.set(name, central ? 46 : 30);
  return buf;
}

// 카드의 모든 항목과 크기를 한 번에 읽음. 백업과 「이미 있는 파일 확인」이 함께 씀.
// 크기를 읽지 못한 파일은 lost로 두고 bad에도 모음. 카드 맨 위를 읽지 못하면 멈춤
export async function listing(root, stop = () => false) {
  const bad = [], items = await walk(root, null, "", bad, stop);
  if (bad.some((b) => !b.path)) throw bad[0].error;
  await each(items.filter((i) => !i.dir), async (i) => {
    if (stop()) throw stopped();
    try { i.size = (await i.handle.getFile()).size; } catch (e) { i.lost = true; bad.push({ path: i.path, error: e }); }
  });
  return { items, bad };
}
// 목록에 같은 크기로 있는 것을 고름. FAT는 대소문자를 가리지 않음. 크기를 읽지 못한 것은 없는 것으로 봄
const plain = (p) => p.toLowerCase().normalize("NFC");
export function present({ items }, jobs) {
  const at = new Map(items.filter((i) => !i.dir && !i.lost).map((i) => [plain(i.path), i.size]));
  return new Set(jobs.filter((j) => at.get(plain(j.path)) === j.size));
}

// 먼저 전체를 세고(counted로 알림), 담은 뒤 zip을 다시 읽어 센 것과 맞춰 봄.
// 읽지 못한 파일은 건너뛰되 bad로 돌려줌: 하나라도 있으면 완료된 백업이 아님
// list: listing()의 결과. stop: 함께 하던 일이 실패하면 참이 되어 멈춤
export async function backup(list, saveHandle, only, progress, counted = () => {}, stop = () => false) {
  const ours = (x) => !only || only.includes(x.path.split("/")[0].toUpperCase());
  const bad = list.bad.filter(ours), items = list.items.filter(ours);
  const files = items.filter((i) => !i.dir);
  if (!files.length) throw fail("err.backup.none");
  if (items.length > 65000) throw fail("err.backup.many");
  const plan = { files: files.length, bytes: files.reduce((n, i) => n + (i.size ?? 0), 0), all: list.items.filter((i) => !i.dir).length };
  counted(plan);
  const out = await saveHandle.createWritable();
  const entries = [];
  let offset = 0;
  try {
    for (const [i, item] of items.entries()) {
      if (stop()) throw stopped();
      if (item.lost) continue;
      let data = new Uint8Array(), time = Date.now();
      if (!item.dir) {
        try {
          const file = await item.handle.getFile();
          data = new Uint8Array(await file.arrayBuffer());
          time = file.lastModified;
          if (data.length !== item.size) throw fail("err.size", item.path);
        } catch (e) { bad.push({ path: item.path, error: e }); continue; }
      }
      const e = { path: item.path, dir: item.dir, size: data.length, crc: crc32(data), time, offset };
      const h = header(e, false);
      offset += h.length + data.length;
      if (offset > 0xf0000000) throw fail("err.backup.big");
      await out.write(h);
      if (data.length) await out.write(data);
      e.dataAt = offset - data.length;
      entries.push(e);
      progress(i + 1, items.length, item.path);
    }
    const start = offset;
    for (const e of entries) {
      const h = header(e, true);
      await out.write(h);
      offset += h.length;
    }
    const end = new DataView(new ArrayBuffer(22));
    end.setUint32(0, 0x06054b50, true);
    end.setUint16(8, entries.length, true);
    end.setUint16(10, entries.length, true);
    end.setUint32(12, offset - start, true);
    end.setUint32(16, start, true);
    await out.write(end.buffer);
    await out.close();
  } catch (e) {
    await out.abort().catch(() => {});
    throw e;
  }
  // 저장된 파일을 다시 읽어 전부 확인
  const saved = await saveHandle.getFile();
  if (saved.size !== offset + 22) throw fail("err.backup.size");
  for (const [i, e] of entries.entries()) {
    if (stop()) throw stopped();
    const data = new Uint8Array(await saved.slice(e.dataAt, e.dataAt + e.size).arrayBuffer());
    if (crc32(data) !== e.crc) throw fail("err.backup.crc", e.path);
    progress(i + 1, entries.length, e.path, true);
  }
  const done = entries.filter((e) => !e.dir), bytes = done.reduce((n, e) => n + e.size, 0);
  if (!bad.length && (done.length !== plan.files || bytes !== plan.bytes)) throw fail("err.backup.count", done.length, plan.files);
  return { files: done.length, bytes, plan, bad };
}

const gone = (e) => e.name === "NotFoundError";
// 폴더째 지우기(removeEntry recursive)를 쓰지 않음: macOS는 FAT에서 파일을 지울 때 짝인 ._파일도 함께 지우는데,
// 브라우저는 처음에 본 목록대로 그 ._파일을 또 지우려다 NotFoundError로 멈춤. 그래서 하나씩 지우고 없는 것은 넘어감.
// same: 그대로 둘 파일(소문자 경로). 넣을 것과 똑같아 지웠다가 다시 쓸 필요가 없는 것
async function removeTree(parent, h, path, bad, tick, same = new Set()) {
  if (h.kind === "file" && same.has(path.toLowerCase().replace(/(^|\/)\._([^/]+)$/, "$1$2"))) return;
  if (h.kind === "directory") {
    // 지우는 동안 목록이 바뀔 수 있어 빌 때까지 다시 봄. ._파일은 짝과 함께 사라지므로 맨 나중에
    for (let turn = 0; turn < 3; turn++) {
      let list;
      try { list = await children(h); } catch (e) { if (gone(e)) return; bad.push({ path, error: e }); return; }
      if (!list.length) break;
      if (turn) for (let n = bad.length - 1; n >= 0; n--) if (bad[n].path.startsWith(path + "/")) bad.splice(n, 1); // 다시 해 볼 것
      const side = (x) => x.name.startsWith("._");
      for (const x of [...list.filter((x) => !side(x)), ...list.filter(side)]) await removeTree(h, x, `${path}/${x.name}`, bad, tick, same);
      if (holds(same, path)) { if (!bad.some((b) => b.path.startsWith(path + "/"))) break; }
    }
    if (holds(same, path)) return; // 둘 파일이 있는 폴더는 남김
  }
  try { await parent.removeEntry(h.name); } catch (e) {
    // 안에 남은 것이 이미 bad에 있으면 폴더는 따로 적지 않음
    if (!gone(e) && !bad.some((b) => b.path.startsWith(path + "/"))) bad.push({ path, error: e });
  }
  if (h.kind === "file" && !h.name.startsWith("._")) tick(path);
}

// 지우지 못한 것은 bad로 모아 돌려주고 끝까지 계속함
const holds = (same, path) => { const p = path.toLowerCase() + "/"; for (const x of same) if (x.startsWith(p)) return true; return false; };
export async function erase(root, keepSettings, same, progress, tune = tuner()) {
  const items = (await children(root)).filter((h) => !isSystem(h.name) && !(keepSettings && KEEP.includes(h.name.toUpperCase())));
  const names = items.map((h) => h.name), bad = [];
  // 먼저 파일을 여럿씩 함께 지움. 여기서 못 지운 것, ._파일, 폴더는 아래에서 하나씩 다시 보며 지우고 그래도 안 되면 bad에 적음
  const files = [];
  const collect = async (parent, h, path) => {
    if (h.kind === "file") { if (!h.name.startsWith("._") && !same.has(path.toLowerCase())) files.push({ parent, name: h.name, path }); return; }
    for (const x of await children(h).catch(() => [])) await collect(h, x, `${path}/${x.name}`);
  };
  for (const h of items) await collect(root, h, h.name);
  let n = 0;
  await tuned(files, tune, (f) => f.parent.removeEntry(f.name).then(() => progress(++n, files.length, f.path), () => {}));
  for (const h of items) if (h.kind === "directory" || files.every((f) => f.path !== h.name) || await root.getFileHandle(h.name).then(() => true, () => false)) await removeTree(root, h, h.name, bad, (p) => progress(++n, Math.max(n, files.length), p), same);
  const left = (await children(root)).filter((h) => names.includes(h.name) && !holds(same, h.name) && !same.has(h.name.toLowerCase()) && !bad.some((b) => b.path.split("/")[0] === h.name));
  for (const h of left) bad.push({ path: h.name, error: fail("err.erase", h.name) });
  return { names, files: n, bad };
}

// 지금 SD카드에 있는 파일의 크기. FAT는 대소문자를 가리지 않으므로 소문자로 모음
export const sizesOf = ({ items }) => new Map(items.filter((i) => !i.dir).map((i) => [i.path.toLowerCase(), i.size ?? 0]));

export async function dirOf(root, path) {
  let d = root;
  for (const p of path.split("/").slice(0, -1)) d = await d.getDirectoryHandle(p, { create: true });
  return d;
}

export async function writeFile(root, path, data, dir = null) {
  const h = await (dir ?? (await dirOf(root, path))).getFileHandle(path.split("/").pop(), { create: true });
  const w = await h.createWritable();
  try {
    await w.write(data);
    await w.close();
  } catch (e) {
    await w.abort().catch(() => {});
    throw e;
  }
  const size = data.byteLength ?? data.size ?? new TextEncoder().encode(data).length;
  if ((await h.getFile()).size !== size) throw fail("err.size", path);
}

// 서버에 닿지 못하면 ask()로 멈추고 사람이 「다시 연결」을 누를 때까지 기다림(false면 그만두기). 서버가 준 답이 틀린 것은 다시 해도 같으므로 바로 멈춤.
// 함께 받던 파일이 한꺼번에 끊겨도 한 번만 묻고, 다시 연결하기 전에 시작한 받기가 늦게 실패하면 묻지 않고 다시 받음
let asking = null, joined = 0;
const reconnect = (ask) => (asking ??= ask().finally(() => { joined = performance.now(); asking = null; }));
export async function download(url, size, ask = async () => false, stop = () => false, signal = null) {
  for (;;) {
    if (asking) await asking;
    if (stop()) throw stopped();
    const since = performance.now();
    try {
      const r = await fetch(url, { signal: AbortSignal.any([AbortSignal.timeout(30000), ...(signal ? [signal] : [])]) });
      if (r.status === 409) throw Object.assign(fail("err.newer"), { newer: true });
      if (!r.ok) throw Object.assign(fail("err.get", r.status, url), { again: r.status >= 500 || r.status === 429 });
      const data = await r.blob();
      // 목록에 적힌 내용의 해시와 다르면 페이지를 연 뒤 새 판이 올라온 것(판이 섞이지 않게)
      const want = url.match(/\?t=([0-9a-f]{16})$/)?.[1];
      if (want && !(await sha256(await data.arrayBuffer())).startsWith(want)) throw Object.assign(fail("err.newer"), { newer: true });
      if (data.size !== size) throw fail("err.getsize", url);
      return data;
    } catch (e) {
      const again = e.again || e.name === "TypeError" || e.name === "TimeoutError" || e.name === "AbortError";
      if (!again) throw e;
      if (stop()) throw stopped();
      if (since < joined) continue;
      if (!(await reconnect(ask))) throw stopped();
    }
  }
}
const stopped = () => Object.assign(fail("err.fetch"), { stopped: true });

// 동시 개수를 고정하지 않고 속도를 보며 1~8 사이에서 맞춤(리더기, 조종기 USB, 카드마다 다름).
// 옆 개수의 속도와 견주어 가장 빠른 쪽으로 하나씩 옮기고, 비슷하면(5% 안) 적은 쪽을 씀. 상황이 바뀔 수 있어 가끔 다시 잼
const MOST = 8, FILE_COST = 160000; // 파일마다 드는 부가 쓰기(잰 값)를 바이트로 쳐서, 큰 파일과 작은 파일이 섞여도 속도를 견줄 수 있게
// fixed: 고른 개수로 고정(0이면 자동). 쓰기에 실패하면 고정이어도 줄임
export function tuner(fixed = 0, start = 4) {
  const began = performance.now(), recent = []; // 최근 3초에 끝난 것: 화면에 보일 속도
  let limit = fixed || start, rate = {}, cost = 0, count = 0, since = performance.now(), turns = 0;
  const reset = () => { cost = count = 0; since = performance.now(); };
  return {
    get limit() { return limit; },
    // 초당 바이트와 파일 수. 아직 잴 만큼 지나지 않았으면 null
    speed() {
      const now = performance.now(), sec = Math.min(3000, now - began) / 1000;
      while (recent.length && now - recent[0][0] > 3000) recent.shift();
      return sec < 0.3 ? null : { bytes: recent.reduce((n, x) => n + x[1], 0) / sec, files: recent.length / sec };
    },
    done(bytes) {
      recent.push([performance.now(), bytes]);
      if (fixed) return;
      cost += bytes + FILE_COST; count++;
      const sec = (performance.now() - since) / 1000;
      if (count < limit * 3 || sec < 0.3) return;
      if (++turns % 12 === 0) rate = {};
      const now = cost / sec, up = limit + 1, down = limit - 1;
      rate[limit] = rate[limit] ? (rate[limit] + now) / 2 : now;
      if (up <= MOST && !rate[up] && !(rate[down] > rate[limit] * 0.95)) limit = up;
      else if (down >= 1 && !rate[down]) limit = down;
      else {
        const near = [down, limit, up].filter((n) => rate[n]), best = Math.max(...near.map((n) => rate[n]));
        limit = near.find((n) => rate[n] >= best * 0.95);
      }
      reset();
    },
    slow() { limit = Math.max(1, limit >> 1); rate = {}; reset(); },
  };
}
// 동시 개수를 tune에 맞춰 늘리고 줄이며 모두 함
async function tuned(jobs, tune, work) {
  let next = 0, active = 0, failed = null;
  await new Promise((finish) => {
    const more = () => {
      while (!failed && active < tune.limit && next < jobs.length) {
        const j = jobs[next++];
        active++;
        work(j).then(() => tune.done(j.size ?? 0), (e) => { failed ??= Object.assign(e, { path: j.path }); }).finally(() => { active--; more(); });
      }
      if (!active) finish();
    };
    more();
  });
  if (failed) throw failed;
}

// 넷씩 함께. 하나가 실패하면 새로 시작하지 않고 멈춤
async function each(jobs, work) {
  let next = 0, failed = null;
  await Promise.all(Array.from({ length: 4 }, async () => {
    while (!failed && next < jobs.length) {
      const j = jobs[next++];
      try { await work(j, () => !!failed); } catch (e) { failed ??= Object.assign(e, { path: j.path }); }
    }
  }));
  if (failed) throw failed;
}

// 넣을 파일을 SD카드에 손대기 전에 모두 받아 둠. 그 뒤에는 서버가 꺼지거나 판이 바뀌어도 끝까지 넣음
// signal: 함께 하던 백업이 실패하면 받던 것도 바로 멈춤
export async function getAll(jobs, got, progress, ask, signal = null) {
  const total = jobs.reduce((s, j) => s + j.size, 0);
  let done = 0;
  await each(jobs, async (j, stop) => {
    if (signal?.aborted) throw stopped();
    if (!j.data && !got.has(j.url)) got.set(j.url, await download(j.url, j.size, ask, () => stop() || !!signal?.aborted, signal));
    progress((done += j.size), total, j.path);
  });
}

// jobs: [{ path, size, url 또는 data }]
export async function writeAll(root, jobs, got, progress, tune = tuner()) {
  // 폴더를 먼저 만들어 동시에 만들 때 생기는 충돌을 피함
  const dirs = new Map(), dirName = (j) => j.path.slice(0, j.path.lastIndexOf("/") + 1);
  for (const d of new Set(jobs.map(dirName))) dirs.set(d, await dirOf(root, d));
  const total = jobs.reduce((s, j) => s + j.size, 0), written = new Set();
  let done = 0;
  try {
    await tuned(jobs, tune, async (j) => {
      const put = () => writeFile(root, j.path, j.data ?? got.get(j.url), dirs.get(dirName(j)));
      try { await put(); } catch (e) {
        // 공간 부족과 권한은 다시 해도 같음. 나머지는 동시 개수를 줄이고 한 번 더
        if (e.name === "QuotaExceededError" || e.name === "NotAllowedError") throw e;
        tune.slow();
        await put();
      }
      written.add(j);
      progress((done += j.size), total, j.path, written.size, jobs.length);
    });
  } catch (e) {
    throw Object.assign(e, { left: jobs.filter((j) => !written.has(j)).map((j) => j.path) });
  }
}
// 쓰다가 카드가 빠지면 브라우저의 임시 파일(이름.crswap)이 남음. 우리가 넣는 파일의 것만 지움
export async function sweep(root, jobs) {
  const names = Map.groupBy(jobs, (j) => j.path.slice(0, j.path.lastIndexOf("/") + 1));
  let n = 0;
  for (const [dir, list] of names) {
    const d = await dirOf(root, dir), ours = new Set(list.map((j) => j.path.slice(dir.length).toLowerCase()));
    for (const h of await children(d)) {
      const m = h.name.toLowerCase().match(/^(.+?)(\.\d+)?\.crswap$/);
      if (m && ours.has(m[1])) await d.removeEntry(h.name).then(() => n++, () => {});
    }
  }
  return n;
}
export async function fileAt(root, path) {
  try {
    let d = root;
    for (const p of path.split("/").slice(0, -1)) d = await d.getDirectoryHandle(p);
    return await (await d.getFileHandle(path.split("/").pop())).getFile();
  } catch (e) {
    if (e.name === "NotFoundError") return null;
    throw Object.assign(e, { path });
  }
}
// 다 넣은 뒤 다시 봄: 파일이 모두 있고 크기가 같은지. 다르거나 없는 것의 경로를 돌려줌
// 넷씩 함께 봄(하나씩 보면 몇 배 느림). stop이 참이 되면 거기까지만 보고, 본 개수를 seen으로 알림
export async function check(root, jobs, progress, stop = () => false) {
  const bad = [];
  let seen = 0;
  await each(jobs, async (j) => {
    if (stop()) return;
    if ((await fileAt(root, j.path))?.size !== j.size) bad.push(j.path);
    progress(++seen, jobs.length, j.path);
  });
  return { bad, seen };
}

// 폴더 안의 이름들. 없으면 빈 목록
export async function names(root, path) {
  let d = root;
  try { for (const p of path.split("/")) d = await d.getDirectoryHandle(p); return (await children(d)).filter((h) => !isSystem(h.name)).map((h) => ({ name: h.name, dir: h.kind === "directory" })); }
  catch (e) { if (e.name === "NotFoundError" || e.name === "TypeMismatchError") return []; throw e; }
}
export const readText = async (root, path) => (await fileAt(root, path))?.text() ?? null;

// same: 그대로 둘 파일(소문자 경로)
export async function removeIfThere(root, path, same) {
  try {
    let d = root;
    const parts = path.split("/");
    for (const p of parts.slice(0, -1)) d = await d.getDirectoryHandle(p);
    const h = (await children(d)).find((x) => x.name.toLowerCase() === parts.at(-1).toLowerCase());
    if (!h) return false;
    const bad = [];
    await removeTree(d, h, path, bad, () => {}, same);
    if (bad.length) throw Object.assign(bad[0].error, { path: bad[0].path });
    return true;
  } catch (e) {
    if (e.name === "NotFoundError") return false;
    throw e;
  }
}

// UF2 파일 안의 기종 이름(확장 태그 0x650d9d)과 블록 구성을 확인
export function readUf2(buffer) {
  const v = new DataView(buffer);
  if (!buffer.byteLength || buffer.byteLength % 512) throw fail("err.uf2");
  const blocks = buffer.byteLength / 512;
  let device = null;
  for (let b = 0; b < blocks; b++) {
    const o = b * 512;
    if (v.getUint32(o, true) !== 0x0a324655 || v.getUint32(o + 4, true) !== 0x9e5d5157 || v.getUint32(o + 508, true) !== 0x0ab16f30)
      throw fail("err.uf2.block", b);
    if (v.getUint32(o + 24, true) !== blocks) throw fail("err.uf2.count");
    if (b === 0 && v.getUint32(o + 8, true) & 0x8000) {
      let p = o + 32 + v.getUint32(o + 16, true);
      while (p < o + 508) {
        const len = v.getUint8(p);
        if (len < 4) break;
        if ((v.getUint32(p, true) >>> 8) === 0x650d9d) device = new TextDecoder().decode(new Uint8Array(buffer, p + 4, len - 4));
        p += (len + 3) & ~3;
      }
    }
  }
  return { blocks, device };
}

export async function sha256(buffer) {
  return [...new Uint8Array(await crypto.subtle.digest("SHA-256", buffer))].map((b) => b.toString(16).padStart(2, "0")).join("");
}
