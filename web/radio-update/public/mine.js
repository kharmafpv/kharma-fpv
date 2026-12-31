// 내 이미지: PC의 그림을 펌웨어가 읽는 모양으로 바꿈. 파일은 서버로 보내지 않고 브라우저 안에서만 다룸
// 펌웨어 규칙(저장소 radio/src):
// - 폴더는 /IMAGES, 시작 화면은 splash.png, 종료 화면은 shutdown.png (sdcard.h)
// - 모델 이미지 이름은 확장자까지 14글자(dataconstants.h LEN_BITMAP_NAME), 길면 목록에 안 나옴(filechoice.cpp)
// - 파일 이름은 코드 페이지 437이라 한글을 못 씀(ffconf.h). 그래서 영문, 숫자, _ -만
// - 시작 화면은 화면에 맞춰 늘리지만(static.cpp), 종료 화면은 그대로 가운데에 그리고 투명도를 버림(startup_shutdown.cpp)
import { fail, put, t } from "./i18n.js";
const FIXED = { splash: "splash", shutdown: "shutdown" };
const BOX = [280, 150]; // 모델 이미지: KHARMA가 함께 주는 이미지와 같은 크기
const MAX_FILE = 40e6, KEEP_BELOW = 500e3, NAME = 10;
const RESERVED = /^(splash|shutdown|con|prn|aux|nul|com\d|lpt\d)$/i;

const items = [];
let env; // { list, screen(), taken(), onCard(), changed() }: 화면 쪽에서 넘겨줌

export const count = () => items.length;
export const needsScreen = () => items.some((i) => FIXED[i.kind]);
export const ready = () => items.every((i) => !problem(i));
export const jobs = () => items.filter((i) => i.out).map((i) => ({ path: path(i), size: i.out.byteLength, data: i.out }));
const path = (i) => `IMAGES/${FIXED[i.kind] ?? i.name}.png`;
const same = (a, b) => a.toLowerCase() === b.toLowerCase();

// 막아야 하는 문제. 없으면 null
function problem(i) {
  if (i.error) return () => i.error.text?.() ?? t("mine.err.read");
  if (!FIXED[i.kind]) {
    if (!/^[A-Za-z0-9_-]+$/.test(i.name)) return () => t("mine.err.name", NAME);
    if (RESERVED.test(i.name)) return () => t("mine.err.reserved", i.name);
  }
  if (items.some((o) => o !== i && same(path(o), path(i)))) return () => t(FIXED[i.kind] ? "mine.err.one" : "mine.err.twice");
  if (env.taken(true).some((p) => same(p, path(i)))) return () => t("mine.err.kharma");
  if (FIXED[i.kind] && !env.screen()) return () => t("mine.err.model");
  return i.out ? null : () => t("mine.working");
}

function freeName(file) {
  const used = [...env.taken(false), ...items.map(path)].map((p) => p.toLowerCase());
  const base = file.replace(/\.[^.]*$/, "").normalize("NFKD").replace(/[^A-Za-z0-9_-]+/g, "_").replace(/^_+|_+$/g, "").slice(0, NAME) || "image";
  for (let n = 1; ; n++) {
    const name = n === 1 ? base : base.slice(0, NAME - String(n).length) + n;
    if (!RESERVED.test(name) && !used.includes(`images/${name}.png`.toLowerCase())) return name;
  }
}

const isPng = (b) => b.length > 8 && [0x89, 0x50, 0x4e, 0x47].every((x, n) => b[n] === x);
export const settled = () => Promise.all(items.map((i) => i.job));
const convert = (i) => (i.job = work(i));
async function work(i) {
  const run = (i.run = {}), screen = env.screen(), fixed = FIXED[i.kind];
  i.out = i.error = null;
  if (!fixed || screen) {
    try {
      const pic = await createImageBitmap(new Blob([i.bytes])).catch(() => { throw fail("mine.err.read"); });
      const [bw, bh] = fixed ? screen : BOX;
      // 비율은 그대로. 모델 이미지는 줄이기만 하고, 시작과 종료 화면은 화면에 맞게 키우기도 함
      const scale = Math.min(bw / pic.width, bh / pic.height, fixed ? Infinity : 1);
      const w = Math.max(1, Math.round(pic.width * scale)), h = Math.max(1, Math.round(pic.height * scale));
      const resized = w !== pic.width || h !== pic.height, png = isPng(i.bytes);
      let out = i.bytes;
      if (resized || !png || i.kind === "shutdown" || out.length > KEEP_BELOW) {
        const cv = new OffscreenCanvas(w, h), g = cv.getContext("2d");
        if (i.kind === "shutdown") { g.fillStyle = "rgb(25 25 25)"; g.fillRect(0, 0, w, h); }
        g.imageSmoothingQuality = "high";
        g.drawImage(pic, 0, 0, w, h);
        out = new Uint8Array(await (await cv.convertToBlob({ type: "image/png" })).arrayBuffer());
      }
      const from = [pic.width, pic.height];
      pic.close();
      if (run !== i.run) return; // 그사이 종류나 기종이 바뀜
      i.out = out;
      i.note = () => [resized ? t("mine.resized", ...from, w, h) : t("mine.size", w, h), !png && t("mine.topng")].filter(Boolean).join(" · ");
    } catch (e) {
      if (run !== i.run) return;
      i.error = e;
    }
  }
  draw(i);
  env.changed();
}

function draw(i) {
  if (i.shown !== i.out) {
    if (i.url) URL.revokeObjectURL(i.url);
    i.shown = i.out;
    i.url = i.out && URL.createObjectURL(new Blob([i.out], { type: "image/png" }));
    if (i.url) i.img.src = i.url; else i.img.removeAttribute("src");
  }
  i.img.hidden = !i.url;
}

// 이름, 종류, 다른 이미지가 바뀔 때마다 안내를 고침
export function update() {
  for (const i of items) {
    const p = problem(i), replaces = !p && env.onCard(path(i));
    i.input.value = FIXED[i.kind] ?? i.name;
    i.input.disabled = env.busy() || !!FIXED[i.kind];
    i.select.disabled = i.remove.disabled = env.busy();
    put(i.text, () => [i.out && i.note(), p ? p() : replaces && t("mine.replaces")].filter(Boolean).join(" · "));
    i.text.className = p && !(i.run && !i.out && !i.error && (!FIXED[i.kind] || env.screen())) ? "bad" : "";
    i.input.setAttribute("aria-invalid", !!p);
    for (const o of i.select.options) o.textContent = t(`mine.kind.${o.value}`);
    i.input.setAttribute("aria-label", t("mine.name"));
    i.select.setAttribute("aria-label", t("mine.kind"));
    i.remove.setAttribute("aria-label", t("mine.remove", i.file));
    i.remove.title = t("mine.remove", i.file);
  }
}
export const reconvert = () => Promise.all(items.filter((i) => FIXED[i.kind]).map(convert));

const el = (tag, props) => Object.assign(document.createElement(tag), props);
export async function add(files) {
  for (const f of files) {
    const i = { file: f.name, kind: "model", name: freeName(f.name) };
    i.img = el("img", { alt: "" });
    i.select = el("select"); i.select.append(...["model", "splash", "shutdown"].map((k) => new Option("", k)));
    i.input = el("input", { type: "text", maxLength: NAME, spellcheck: false, autocomplete: "off" });
    i.remove = el("button", { type: "button", className: "remove", textContent: "×" });
    i.text = el("small");
    const name = el("div", { className: "name" }); name.append(i.input, ".png");
    const fig = el("figure"); fig.append(i.img, i.remove, i.select, name, i.text);
    i.select.onchange = () => { i.kind = i.select.value; convert(i); update(); env.changed(); };
    i.input.oninput = () => { i.name = i.input.value; env.changed(); };
    i.remove.onclick = () => { items.splice(items.indexOf(i), 1); if (i.url) URL.revokeObjectURL(i.url); i.run = {}; put(i.text, ""); fig.remove(); env.changed(); };
    items.push(i);
    env.list.append(fig);
    env.changed();
    // 내용을 바로 읽어 둠: SD카드에 있던 파일을 골라도 지운 뒤에 다시 넣을 수 있음
    try {
      if (f.size > MAX_FILE) throw fail("mine.err.big", MAX_FILE / 1e6);
      i.bytes = new Uint8Array(await f.arrayBuffer());
    } catch (e) { i.error = e.text ? e : fail("mine.err.read"); draw(i); env.changed(); continue; }
    await convert(i);
  }
}
export const init = (e) => { env = e; };
