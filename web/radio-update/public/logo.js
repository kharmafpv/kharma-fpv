// 내 로고: 시작 화면, 메뉴 버튼, 빠른 메뉴의 로고를 내 그림으로 바꿈. 끌어서 옮기고 확대해 자른 뒤 조종기가 쓰는 크기의 PNG로 만듦
// 펌웨어 규칙(저장소 radio/src):
// - 파일 이름은 sdcard.h의 SPLASH_FILE, LOGO_MENU_FILE, LOGO_QUICK_FILE. 메뉴 버튼과 빠른 메뉴는 펌웨어 0.6.0부터
// - 메뉴 버튼과 빠른 메뉴는 흰 바탕의 검은 모양이고, 크기가 기본 로고와 다르면 쓰지 않음(bitmaps.cpp). 색은 테마가 칠함
import * as core from "./core.js";
import { fail, put, t } from "./i18n.js";
const FILES = { splash: "splash.png", menu: "logo_menu_button.png", quick: "logo_quick_menu.png" };
const BIG = { menu: [44, 47], quick: [168, 60] }, SMALL = { menu: [32, 35], quick: [122, 44] }; // 화면 너비 800, 480의 기본 로고 크기
const BACK = "rgb(25 25 25)", INK = "rgb(239 239 239)", ZOOM = 8, MAX_FILE = 40e6, MAX_SIDE = 2048;

const slots = [];
let env; // { list, screen(), busy(), changed() }
const path = (s) => `IMAGES/${FILES[s.kind]}`;
const sizeOf = (s) => { const [w, h] = env.screen() ?? [800, 480]; return s.kind === "splash" ? [w, h] : (w === 800 ? BIG : SMALL)[s.kind]; };
const name = (s) => t(`logo.${s.kind}`);

// 고른 그림(pic)은 card(SD카드에 있는 것), 기본 로고로 되돌리기(reset)보다 먼저임
export const count = () => slots.filter((s) => s.pic).length;
export const ready = () => slots.every((s) => !s.error && (!s.pic || env.screen()));
export const jobs = () => slots.filter((s) => s.pic && s.out && env.screen()).map((s) => ({ path: path(s), size: s.out.byteLength, data: s.out, name: name(s) }));
export const resets = () => slots.filter((s) => s.reset && s.card && !s.pic).map((s) => ({ label: name(s), path: path(s) }));
export const paths = Object.values(FILES).map((f) => `IMAGES/${f}`);
// 카드를 지울 때도 남길 로고
export const keeps = () => slots.filter((s) => s.card && !s.reset).map((s) => path(s).toLowerCase());
export const settled = () => Promise.all(slots.map((s) => { if (s.timer) { clearTimeout(s.timer); encode(s); } return s.job; }));

const canvas = (w, h) => new OffscreenCanvas(w, h);
// 색 있는 그림을 모양(투명도)으로. 투명한 곳이 있으면 그것을 쓰고, 없으면 네 모서리의 색을 바탕으로 보고 지움. 여백은 잘라 냄
function shapeOf(pic) {
  const { width: w, height: h } = pic, cv = canvas(w, h), g = cv.getContext("2d", { willReadFrequently: true });
  g.drawImage(pic, 0, 0);
  const img = g.getImageData(0, 0, w, h), d = img.data, n = w * h;
  let clear = 0;
  for (let i = 3; i < d.length; i += 4) if (d[i] < 128) clear++;
  if (clear < n / 200) {
    const at = [0, w - 1, (h - 1) * w, n - 1].map((i) => i * 4), back = [0, 1, 2].map((c) => at.map((i) => d[i + c]).sort((a, b) => a - b)[1]);
    const far = (i) => Math.hypot(d[i] - back[0], d[i + 1] - back[1], d[i + 2] - back[2]);
    let most = 1;
    for (let i = 0; i < d.length; i += 4) most = Math.max(most, far(i));
    // 바탕의 얼룩(압축 자국)은 버리고, 가장자리의 부드러움은 남김
    for (let i = 0; i < d.length; i += 4) d[i + 3] = Math.max(0, Math.min(1, (far(i) / most - 0.12) / 0.48)) * 255;
  }
  let x0 = w, y0 = h, x1 = -1, y1 = -1;
  for (let i = 0; i < n; i++) {
    d[i * 4] = d[i * 4 + 1] = d[i * 4 + 2] = 0;
    if (d[i * 4 + 3] < 32) continue;
    const x = i % w, y = (i / w) | 0;
    if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y;
  }
  if (x1 < 0) throw fail("logo.err.empty");
  g.putImageData(img, 0, 0);
  const cut = canvas(x1 - x0 + 1, y1 - y0 + 1);
  cut.getContext("2d").drawImage(cv, -x0, -y0);
  return cut;
}
// 흰 바탕의 검은 모양(펌웨어 파일)을 투명 바탕의 모양으로
function shapeFrom(mask) {
  const cv = canvas(mask.width, mask.height), g = cv.getContext("2d");
  g.fillStyle = "#fff"; g.fillRect(0, 0, cv.width, cv.height); g.drawImage(mask, 0, 0);
  const img = g.getImageData(0, 0, cv.width, cv.height), d = img.data;
  for (let i = 0; i < d.length; i += 4) { d[i + 3] = 255 - d[i]; d[i] = d[i + 1] = d[i + 2] = 0; }
  g.putImageData(img, 0, 0);
  return cv;
}
const read = async (blob) => {
  const pic = await createImageBitmap(blob).catch(() => { throw fail("mine.err.read"); }), k = MAX_SIDE / Math.max(pic.width, pic.height);
  return k < 1 ? createImageBitmap(pic, { resizeWidth: Math.max(1, Math.round(pic.width * k)), resizeHeight: Math.max(1, Math.round(pic.height * k)), resizeQuality: "high" }) : pic;
};

// 그림이 놓이는 자리. x, y는 그림 가운데(틀에 대한 비율), zoom은 전체가 들어가는 크기의 몇 배인지
function place(s, w, h) {
  const k = Math.min(w / s.pic.width, h / s.pic.height) * s.zoom, pw = s.pic.width * k, ph = s.pic.height * k;
  // 틀보다 크면 빈 곳이 생기지 않게, 작으면 틀 밖으로 나가지 않게
  const hold = (c, p, f) => { const a = p / 2, b = f - p / 2; return Math.min(Math.max(c * f, Math.min(a, b)), Math.max(a, b)) / f; };
  s.x = hold(s.x, pw, w); s.y = hold(s.y, ph, h);
  return [s.x * w - pw / 2, s.y * h - ph / 2, pw, ph];
}
function paint(s, g, w, h, ink) {
  g.imageSmoothingQuality = "high";
  if (s.kind === "splash") { g.fillStyle = BACK; g.fillRect(0, 0, w, h); g.drawImage(s.pic, ...place(s, w, h)); return; }
  g.clearRect(0, 0, w, h);
  g.drawImage(s.pic, ...place(s, w, h));
  tint(g, w, h, ink);
}
function tint(g, w, h, ink) {
  g.globalCompositeOperation = "source-in"; g.fillStyle = ink; g.fillRect(0, 0, w, h);
  g.globalCompositeOperation = "destination-over"; g.fillStyle = ink === INK ? BACK : "#fff"; g.fillRect(0, 0, w, h);
  g.globalCompositeOperation = "source-over";
}
// 기본 로고나 SD카드의 로고를 그대로 보임
function still(s, g, w, h) {
  const own = s.card && !s.reset, pic = own ? s.card.pic : s.base;
  g.imageSmoothingQuality = "high";
  g.clearRect(0, 0, w, h);
  if (s.kind === "splash") {
    g.fillStyle = BACK; g.fillRect(0, 0, w, h);
    if (!pic) return;
    if (own) { const k = Math.min(w / pic.width, h / pic.height); g.drawImage(pic, (w - pic.width * k) / 2, (h - pic.height * k) / 2, pic.width * k, pic.height * k); return; }
    const k = w / 800, bar = 146 * k; // startup_shutdown.cpp의 자리
    g.drawImage(pic, (w - pic.width * k) / 2, h * 0.35 - (pic.height * k) / 2, pic.width * k, pic.height * k);
    g.fillStyle = "rgb(66 66 66)"; g.fillRect((w - bar) / 2, (h * 57) / 80, bar, 4 * k);
    return;
  }
  if (pic) g.drawImage(pic, 0, 0, w, h);
  tint(g, w, h, INK);
}
function draw(s) {
  const [w, h] = sizeOf(s), k = Math.max(1, Math.ceil(560 / w)), show = (cv, cw, ch) => { cv.width = cw; cv.height = ch; const g = cv.getContext("2d"); if (s.pic) paint(s, g, cw, ch, INK); else still(s, g, cw, ch); };
  show(s.stage, w * k, h * k);
  s.stage.style.aspectRatio = `${w} / ${h}`;
  if (s.real) show(s.real, w, h);
  s.range.value = s.zoom;
}
async function encode(s) {
  s.timer = 0;
  const run = (s.run = {});
  if (!s.pic || !env.screen()) { s.out = null; return; }
  s.job = (async () => {
    const [w, h] = sizeOf(s), cv = canvas(w, h);
    paint(s, cv.getContext("2d"), w, h, "#000");
    const out = new Uint8Array(await (await cv.convertToBlob({ type: "image/png" })).arrayBuffer());
    if (run === s.run) { s.out = out; env.changed(); }
  })();
  return s.job;
}
function changed(s) { draw(s); clearTimeout(s.timer); s.timer = setTimeout(() => encode(s), 150); }
const zoomTo = (s, z) => { s.zoom = Math.min(ZOOM, Math.max(1, z)); changed(s); };

async function choose(s, file) {
  const run = (s.pick = {});
  try {
    if (file.size > MAX_FILE) throw fail("mine.err.big", MAX_FILE / 1e6);
    const pic = await read(file), use = s.kind === "splash" ? pic : shapeOf(pic);
    if (run !== s.pick) return;
    Object.assign(s, { pic: use, error: null, zoom: 1, x: 0.5, y: 0.5, reset: false });
  } catch (e) { if (run !== s.pick) return; Object.assign(s, { pic: null, out: null, error: e.text ? e : fail("mine.err.read") }); }
  draw(s); await encode(s); env.changed();
}
const drop = (s) => { s.pick = s.run = {}; clearTimeout(s.timer); Object.assign(s, { pic: null, out: null, error: null, timer: 0 }); };

// SD카드에 있는 로고를 읽음. card가 없으면 비움. done: 방금 고른 그림을 넣었으므로 카드의 것으로 봄
export async function readCard(card, done = false) {
  for (const s of slots) {
    s.card = null;
    if (done) drop(s);
    if (card) {
      const file = await core.fileAt(card, path(s)).catch(() => null);
      if (file) { const pic = await read(file).catch(() => null); s.card = { size: pic && [pic.width, pic.height], pic: pic && (s.kind === "splash" ? pic : shapeFrom(pic)) }; }
    }
    if (!s.card) s.reset = false;
    draw(s);
  }
}
export function reconvert() { for (const s of slots) { draw(s); if (s.pic) encode(s); } }

export function update() {
  const busy = env.busy(), screen = env.screen();
  for (const s of slots) {
    const [w, h] = sizeOf(s), own = s.card && !s.reset;
    s.fig.classList.toggle("edit", !!s.pic && !busy);
    s.add.disabled = s.range.disabled = busy;
    s.zoomRow.hidden = !s.pic;
    s.fix.hidden = !s.pic && !own && !s.error; s.fix.disabled = busy;
    s.undo.hidden = !(s.card && (s.pic || s.reset || s.error)); s.undo.disabled = busy;
    s.stage.tabIndex = s.pic && !busy ? 0 : -1;
    const wrong = own && !s.pic && screen && s.kind !== "splash" && (s.card.size?.[0] !== w || s.card.size?.[1] !== h);
    const state = s.error ? () => s.error.text() : s.pic ? (screen ? () => t("logo.new") : () => t("mine.err.model")) : s.reset ? () => t("logo.reset") : wrong ? () => t("logo.wrong") : own ? () => t("logo.card") : () => t("logo.base");
    put(s.text, () => [state(), screen && `${w}×${h}`].filter(Boolean).join(" · "));
    s.text.className = s.error || (s.pic && !screen) || wrong ? "bad" : "";
  }
}

const el = (tag, props, ...kids) => { const x = Object.assign(document.createElement(tag), props); x.append(...kids); return x; };
const label = (tag, key, props) => { const x = el(tag, props); x.dataset.t = key; return x; };
export function init(e) {
  env = e;
  for (const kind of Object.keys(FILES)) {
    const s = { kind, zoom: 1, x: 0.5, y: 0.5 };
    s.stage = el("canvas", { className: "stage" }); s.stage.dataset.tLabel = `logo.${kind}`;
    s.real = kind === "splash" ? null : el("canvas");
    s.text = el("small");
    s.range = el("input", { type: "range", min: 1, max: ZOOM, step: 0.01, value: 1 }); s.range.dataset.tLabel = "logo.zoom";
    s.zoomRow = el("div", { className: "zoom", hidden: true }, label("span", "logo.zoom"), s.range);
    s.file = el("input", { type: "file", accept: "image/*", hidden: true });
    s.add = label("button", "logo.add", { type: "button" }); s.fix = label("button", "logo.fix", { type: "button", hidden: true }); s.undo = label("button", "logo.undo", { type: "button", className: "link", hidden: true });
    s.fig = el("figure", { className: "logo" }, label("figcaption", `logo.${kind}`), s.stage, ...(s.real ? [el("div", { className: "real" }, s.real, label("small", "logo.real"))] : []), s.zoomRow, s.text, el("div", { className: "buttons" }, s.add, s.fix, s.undo), s.file);
    s.add.onclick = () => s.file.click();
    s.file.onchange = () => { const f = s.file.files[0]; s.file.value = ""; if (f) choose(s, f); };
    s.fix.onclick = () => { drop(s); s.reset = !!s.card; draw(s); env.changed(); };
    s.undo.onclick = () => { drop(s); s.reset = false; draw(s); env.changed(); };
    s.range.oninput = () => zoomTo(s, +s.range.value);
    const on = () => s.pic && !env.busy();
    s.stage.onpointerdown = (e) => { if (on() && e.button === 0) { s.stage.setPointerCapture(e.pointerId); s.from = [e.clientX, e.clientY, s.x, s.y]; } };
    s.stage.onpointermove = (e) => { if (!s.from || !on()) return; const r = s.stage.getBoundingClientRect(); s.x = s.from[2] + (e.clientX - s.from[0]) / r.width; s.y = s.from[3] + (e.clientY - s.from[1]) / r.height; changed(s); };
    s.stage.onpointerup = s.stage.onpointercancel = () => { s.from = null; };
    s.stage.addEventListener("wheel", (e) => { if (!on()) return; e.preventDefault(); zoomTo(s, s.zoom * Math.exp(-e.deltaY / 400)); }, { passive: false });
    s.stage.onkeydown = (e) => {
      const move = { ArrowLeft: [-1, 0], ArrowRight: [1, 0], ArrowUp: [0, -1], ArrowDown: [0, 1] }[e.key], z = { "+": 1.1, "=": 1.1, "-": 1 / 1.1 }[e.key];
      if (!on() || (!move && !z)) return;
      e.preventDefault();
      if (z) return zoomTo(s, s.zoom * z);
      const [w, h] = sizeOf(s); s.x += move[0] / w; s.y += move[1] / h; changed(s);
    };
    slots.push(s);
    env.list.append(s.fig);
    fetch(`logos/${kind}.png`).then((r) => r.blob()).then(read).then((p) => { s.base = kind === "splash" ? p : shapeFrom(p); draw(s); }).catch(() => {});
    draw(s);
  }
}
// 그림을 로고 칸에 끌어다 놓음
export const dropOn = (target, files) => { const s = slots.find((x) => x.fig.contains(target)); if (s && files[0]) choose(s, files[0]); return !!s; };
