import * as core from "./core.js";
import * as cards from "./card.js";
import * as listen from "./listen.js";
import * as logo from "./logo.js";
import * as mine from "./mine.js";
import * as work from "./work.js";
import { fail, has, lang, onLang, put, render, setLang, t } from "./i18n.js";
const $ = (id) => document.getElementById(id);
const mb1 = (n) => `${(n / 1e6).toLocaleString("ko-KR", { minimumFractionDigits: 1, maximumFractionDigits: 1 })} MB`;
const mb = (n) => `${Math.ceil(n / 1e6).toLocaleString()} MB`;
const sizeOf = (n) => (n < 1e6 ? `${Math.ceil(n / 1e3)} KB` : mb1(n));

const MODELS = [
  { id: "tx16smk3", name: "RadioMaster TX16S MK3", screen: "c800x480", uf2: true },
  // 제품은 따로 고르지만 펌웨어 파일(file)은 하나: GX15 Max와 GX15, TX16S MK2와 MK1
  { id: "tx16s-mk2", file: "tx16s", name: "RadioMaster TX16S MK2", untested: true, screen: "c480x272", uf2: false },
  { id: "tx16s-mk1", file: "tx16s", name: "RadioMaster TX16S MK1", untested: true, screen: "c480x272", uf2: false },
  { id: "gx15-max", file: "gx15", name: "RadioMaster GX15 Max", untested: true, screen: "c480x320", uf2: true },
  { id: "gx15", file: "gx15", name: "RadioMaster GX15", untested: true, screen: "c480x320", uf2: true },
];
// 음성 목록의 묶음. 화면 언어의 음성이 먼저, 묶음 안은 이름순
const voiceLang = (id) => (id.startsWith("korean") ? "ko" : "en");
const TAGS = { "english-mitama": "tag.nc", "english-mitama-computer": "tag.nc", "english-mitama-radio": "tag.nc" };

// 처음에 골라 둘 음성: 화면 언어에 맞춤. 직접 바꾼 뒤에는 건드리지 않음
const FIRST_VOICE = { ko: "korean-female", en: "english-nana" };
let voiceTouched = false;
const firstVoice = () => { if (!voiceTouched) for (const i of document.querySelectorAll("[name=voice]")) i.checked = i.value === FIRST_VOICE[lang]; };

const canWrite = isSecureContext && !!window.showDirectoryPicker;
let parts, card = null, drive = null, busy = false, fwSent = false;
let stage = "fw"; // 보이는 단계. 기록은 단계마다 따로 있고, 폴더를 고르거나 쓰는 동안에는 단계를 바꿀 수 없음

// text는 글자나 () => t("...")처럼 만드는 함수. 함수로 넘겨야 말을 바꿀 때 함께 바뀜
const make = (text) => (typeof text === "function" ? text() : text);
function log(text, cls) {
  const line = document.createElement("div"), at = new Date().toLocaleTimeString("sv-SE");
  put(line, () => `${at}  ${make(text)}`);
  if (cls) line.className = cls;
  $(`log-${stage}`).append(line);
  $(`log-${stage}`).scrollTop = $(`log-${stage}`).scrollHeight;
}
const done = (s, yes) => put($(`tab-${s}`).lastElementChild, () => (yes ? t("done", t(`${s}.h`)) : t(`${s}.h`)));
const next = (key) => put($("next-title"), () => t(key));
function info(id, text, cls) { put($(id), text); $(id).className = cls; }
function ask(title, text, yes) {
  $("ask-title").textContent = title; $("ask-text").textContent = text; $("ask-yes").textContent = yes;
  $("ask").returnValue = "";
  $("ask").showModal();
  $("ask-no").focus();
  return new Promise((r) => $("ask").addEventListener("close", () => r($("ask").returnValue === "yes"), { once: true }));
}
$("ask-yes").onclick = () => $("ask").close("yes");
$("ask-no").onclick = () => $("ask").close("");

function explain(e) {
  if (e.name === "QuotaExceededError" || (!e.text && /space|quota/i.test(e.message))) return t("err.space");
  if (e.name === "NotAllowedError") return t("err.denied");
  if (e.name === "NotFoundError") return t("err.notfound");
  if (e.name === "InvalidStateError") return t("err.gone");
  if (e.message === "Failed to fetch") return t("err.fetch");
  const m = e.text?.() ?? e.message;
  return /[.!?]$/.test(m) ? m : `${m}.`;
}
const detail = (e) => `${e.name}: ${e.text?.() ?? e.message}${e.path ? ` (${e.path})` : ""}`;

const chosen = () => [...document.querySelectorAll("[name=voice]:checked")].map((i) => i.value);
const LEGACY = "r18"; // ELRS 공식 이전 화면. 버전 목록의 맨 끝에 둠
const elrsPick = () => { const v = document.querySelector("[name=elrs]:checked").value; return v === "official" && $("elrs-version").value === LEGACY ? "legacy" : v; };
const bfPick = () => document.querySelector("[name=bf]:checked").value;
const pickedGroups = () => parts.images.filter((g, i) => document.querySelector(`[name=group][value="${i}"]`).checked);
const officialVoice = (id) => parts.official.find((v) => v.id === id);
const plainName = (id) => { const o = officialVoice(id); return has(`voice.${id}`) ? t(`voice.${id}`) : o ? `${o.lang} · ${o.name}` : id; };
const voiceName = (id) => (officialVoice(id) ? t("voice.official", plainName(id)) : plainName(id));
const groupName = (g) => (has(`group.${g.name}`) ? t(`group.${g.name}`) : g.name);
const modelName = (m) => m.name;
const part = (text, key) => text?.match(new RegExp(`^${key}=(.*)$`, "m"))?.[1].trim() ?? null;
const full = () => document.querySelector("[name=range]:checked").value === "full";
const setRange = (v) => (document.querySelector(`[name=range][value=${v}]`).checked = true);
const sdModel = () => MODELS.find((m) => m.id === $("sd-model").value);
const fwModel = () => MODELS.find((m) => m.id === $("fw-model").value);
const board = (m) => m?.file ?? m?.id; // 펌웨어 파일 이름과 조종기 Board-ID에 쓰는 이름
const fwVersion = () => $("fw-version").value || part(parts.versions, "kharma"); // 처음에는 최신
const fwPart = () => parts?.firmware.find((f) => f.path.startsWith(`kharma-${board(fwModel())}-${fwModel()?.uf2 ? fwVersion() : part(parts.versions, "kharma")}.`));
// 받아 둔 펌웨어의 판을 새것부터
function listVersions() {
  const now = part(parts.versions, "kharma"), before = fwVersion();
  options($("fw-version"), parts.firmware.map((f) => f.path.match(/-(\d+\.\d+\.\d+)\.\w+$/)[1]), now, before);
  const legacy = $("elrs-version").value === LEGACY;
  for (const kind of ["elrs", "bf"]) options($(`${kind}-version`), officialVersions(kind), officialVersions(kind)[0], officialVersion(kind));
  $("elrs-version").append(new Option(t("elrs.legacy"), LEGACY));
  if (legacy) $("elrs-version").value = LEGACY;
  for (const s of ["elrs-version", "bf-version"]) $(s).setAttribute("aria-label", t("fw.version"));
}
const newest = (list) => [...new Set(list)].sort((a, b) => b.localeCompare(a, "en", { numeric: true }));
function options(select, list, now, value) {
  select.replaceChildren(...newest(list).map((v) => new Option(v === now ? t("fw.latest", v) : v, v)));
  select.value = value;
}
// ELRS와 Betaflight 공식 화면의 판. 파일 목록은 판마다 v1.2.0/ 같은 폴더로 시작
const official = (kind) => parts[kind === "bf" ? "betaflight" : kind].official;
const officialVersions = (kind) => newest(official(kind).map((f) => f.path.slice(1, f.path.indexOf("/"))));
const officialVersion = (kind) => { const all = officialVersions(kind), v = $(`${kind}-version`).value; return all.includes(v) ? v : all[0]; }; // 처음에는 최신
const officialFiles = (kind) => official(kind).filter((f) => f.path.startsWith(`v${officialVersion(kind)}/`));
const VERSION_DIR = /^(v[\d.]+|legacy|kharma)\//;
// 다른 공식 판에만 있는 파일. 판을 바꾸면 지움
function otherVersions(kind) {
  const keep = new Set(officialFiles(kind).map((f) => f.path.replace(VERSION_DIR, "")));
  return [...new Set(official(kind).map((f) => f.path.replace(VERSION_DIR, "")).flatMap((p) => (p.endsWith(".lua") ? [p, `${p}c`] : [p])))].filter((p) => !keep.has(p) && !keep.has(p.replace(/c$/, "")));
}

const SMALL = 5; // 용량 내역의 순서: 음성, ELRS와 Betaflight, 이미지, Locator, EdgeTX 파일, 안내
// 이 판의 파일만 받게 파일의 시각을 붙임
const at = (f) => (f.time ? `?t=${f.time}` : "");
function plan() {
  const files = new Map();
  const small = t("item.small");
  const add = (rank, item, list, url, strip = "", to = "") => { for (const f of list) { const path = to + f.path.slice(strip.length); files.set(path, { rank, item, path, size: f.size, time: f.time, url: url + f.path.split("/").map(encodeURIComponent).join("/") + at(f) }); } };
  // 나중에 넣는 것이 우선: EdgeTX 공식 파일 → KHARMA 파일
  if (full() && sdModel()) add(4, t("item.base"), parts.base[sdModel().screen], "base/", sdModel().screen + "/");
  if ($("locator").checked) add(3, "Model Locator", parts.locator, "sdcard/");
  const e = elrsPick(), groups = pickedGroups();
  if (e === "kharma") add(1, t("item.elrs.kharma"), parts.elrs.kharma, "sdcard/");
  if (e === "official") add(1, `${t("item.elrs.official")} ${officialVersion("elrs")}`, officialFiles("elrs"), "elrs/", `v${officialVersion("elrs")}/`);
  if (e === "legacy") add(1, t("item.elrs.legacy"), parts.elrs.legacy, "elrs/", "legacy/");
  const b = bfPick();
  if (b === "kharma") add(1, t("item.bf.kharma"), parts.betaflight.kharma, "betaflight/", "kharma/");
  if (b === "official") add(1, `${t("item.bf.official")} ${officialVersion("bf")}`, officialFiles("bf"), "betaflight/", `v${officialVersion("bf")}/`);
  for (const g of groups) add(2, t("item.image", groupName(g)), g.files, "sdcard/");
  // 내 이미지는 url 대신 브라우저에 있는 내용(data)을 씀
  for (const j of mine.jobs()) files.set(j.path, { rank: 2, item: t("item.image", t("mine.h")), ...j });
  for (const j of logo.jobs()) files.set(j.path, { rank: 2, item: t("item.logo", j.name), ...j });
  if (groups.length) add(SMALL, small, [parts.imagesReadme], "sdcard/");
  for (const v of chosen()) {
    if (officialVoice(v)) add(0, t("item.voice", voiceName(v)), officialVoice(v).files, "voices/", "", "SOUNDS/");
    else { add(0, t("item.voice", voiceName(v)), parts.voices[v], "sdcard/"); add(SMALL, small, [parts.credits], "sdcard/"); }
  }
  return [...files.values()];
}

// 화면 아래 띠: 고른 것을 모두 합친 용량과 내역
let onCardNow = null, scanId = 0;
async function scanCard() {
  const id = ++scanId;
  onCardNow = null;
  if (!card) return showUsage();
  showUsage();
  const after = late;
  late = null;
  const r = await core.listing(card, () => id !== scanId).catch(() => null);
  if (id === scanId) { onCardNow = r ? core.sizesOf(r) : "failed"; showUsage(); mine.update(); }
  if (after) checkedLate(after, id === scanId ? r : null);
}
// 확인을 건너뛴 넣기: 넣은 뒤 용량을 세려고 읽은 목록으로 마저 확인. 다 읽지 못했으면(카드를 뺌) 빠졌다고 하지 않음
let late = null;
function checkedLate({ jobs, mine: w, next, ui }, r) {
  const known = r && !r.bad.length, had = known ? core.present(r, jobs) : null, lost = known ? jobs.filter((j) => !had.has(j)) : [], gone = lost.map((j) => j.path);
  const key = !known ? "late.unknown" : gone.length ? "late.bad" : "late.good";
  log(() => t(key, gone.length), known && !gone.length ? "good" : "bad");
  if (work.opened() !== w || busy) return;
  if (!gone.length) return work.end(w.state, w.text, { next: () => [t(key), make(next)].filter(Boolean).join("\n"), bad: w.bad, buttons: w.buttons });
  // 넣은 뒤 화면의 선택이 카드에 맞춰 바뀌었으므로(빠진 것은 꺼짐) 넣을 때 고른 것으로 되돌림
  choose(ui);
  $("wipe").checked = false; $("skip").checked = true;
  done("sd", false); refresh();
  if (ui.voices.includes(ui.active)) $("active").value = ui.active;
  work.end("warn", () => t(key, gone.length), { next: () => [t("late.retry"), lost.some((j) => j.data) && t("late.mine"), make(next)].filter(Boolean).join("\n"), bad: { title: () => t("work.bad.write", gone.length), paths: gone }, buttons: ["retry", "close"] });
  work.show();
}
function showUsage() {
  const jobs = [...plan(), { rank: SMALL, item: t("item.small"), path: "kharma-versions.txt", size: 300 }, { rank: SMALL, item: t("item.small"), path: "RADIO/voice.txt", size: 24 }];
  // SD카드를 읽었으면 차이만: 이미 같은 크기로 있는 것은 빼고, 끈 것은 줄어드는 양으로
  const diff = card && onCardNow instanceof Map && !$("wipe").checked, was = (j) => (diff ? core.onCard([{ size: onCardNow.get(j.path.toLowerCase()) ?? 0 }]) : 0);
  const rows = Map.groupBy(jobs, (j) => j.item), grows = (list) => list.reduce((n, j) => n + core.onCard([j]) - was(j), 0), total = grows(jobs);
  const drops = removals().map((r) => [r, core.onCard(filesOf(r).map(([, size]) => ({ size })))]), less = drops.reduce((n, [, size]) => n + size, 0);
  const row = (name, size, bold) => { const tr = document.createElement("tr"); for (const t of [name, typeof size === "string" ? size : mb1(size)]) tr.append(Object.assign(document.createElement("td"), { textContent: t, style: bold ? "font-weight:700" : "" })); return tr; };
  $("usage-rows").replaceChildren(...[...rows].sort((a, b) => a[1][0].rank - b[1][0].rank).map(([n, f]) => [n, grows(f)]).filter(([, size]) => size || !diff).map(([n, size]) => row(n, size)), ...drops.map(([r, size]) => row(t("usage.drop", r.label), diff ? `−${mb1(size)}` : t("usage.counting"))), row(t("usage.sum"), diff ? t("usage.diff", mb1(total), mb1(less)) : total, true));
  put($("need"), diff ? t("usage.diff", mb1(total), mb1(less)) : t("about", mb1(total)));
  const wipe = $("wipe").checked, keep = $("keep").checked;
  let after = !usable().length ? t("usage.novoice") : full() && !sdModel() ? t("usage.nomodel") : !mine.ready() ? t("usage.mine") : !logo.ready() ? t("usage.logo") : !card ? t("usage.nocard") : "";
  let wipeText = wipe ? (keep ? t("usage.wipe.keep") : t("usage.wipe.all")) : t("usage.wipe.no");
  if (busy) after = "";
  else if (card && onCardNow === null) after ||= t("usage.counting");
  else if (card && onCardNow === "failed") after ||= t("usage.failed");
  else if (card) {
    const sum = (m) => core.onCard([...m.values()].map((size) => ({ size })));
    const left = new Map([...onCardNow].filter(([p]) => !wipe || (keep && (core.KEEP.includes(p.split("/")[0].toUpperCase()) || logo.keeps().includes(p)))));
    if (wipe) wipeText += t("usage.wiped", mb1(sum(onCardNow) - sum(left)));
    for (const p of [...elrsLeftovers(elrsPick()), ...bfLeftovers(), ...removals().flatMap((r) => r.paths)]) for (const k of [...left.keys()]) if (k === p.toLowerCase() || k.startsWith(p.toLowerCase() + "/")) left.delete(k);
    for (const j of jobs) left.set(j.path.toLowerCase(), j.size);
    after ||= t("usage.after", mb1(sum(left)), mb1(sum(onCardNow)));
  }
  $("after").textContent = after;
  $("usage-wipe").textContent = wipeText;
}

// 조종기 버전 화면이 읽는 파일. 이번에 넣지 않은 부품은 SD카드에 적혀 있던 값을 그대로 둠
function versionsText(before, gone = []) {
  const old = before?.split("\n").filter((l) => !gone.some((k) => l.startsWith(`${k}=`))).join("\n"); // 이번에 지운 부품은 뺌
  const v = chosen(), e = elrsPick(), ours = (k) => part(parts.versions, k);
  const set = {
    voices: [v.some((x) => !officialVoice(x)) && ours("voices"), v.some(officialVoice) && "2.12.3 EdgeTX official"].filter(Boolean).join(", "),
    images: pickedGroups().length ? ours("images") : part(old, "images"),
    "elrs-script": { kharma: ours("elrs-script"), official: `${officialVersion("elrs")} ExpressLRS official`, legacy: "r18 ExpressLRS official", none: part(old, "elrs-script") }[e],
    "betaflight-script": { kharma: ours("betaflight-script"), official: `${officialVersion("bf")} Betaflight official`, none: part(old, "betaflight-script") }[bfPick()],
    "model-locator": $("locator").checked ? ours("model-locator") : full() ? "1.12 EdgeTX official" : part(old, "model-locator"),
  };
  return ["# Written by the KHARMA FPV web page.", ...["kharma", "firmware", "bootloader"].map((k) => `${k}=${ours(k)}`), ...Object.entries(set).filter(([, x]) => x).map(([k, x]) => `${k}=${x}`)].join("\n") + "\n";
}
// 고른 ELRS 화면 말고 다른 것은 지움(같은 이름의 도구가 두 개 나오지 않도록)
const elrsLeftovers = (e) => e === "none" ? [] : [
  ...["elrs", "elrsV2", "elrsV3"].flatMap((n) => [`${n}.lua`, `${n}.luac`]).filter((n) => n !== { kharma: "elrsV3.lua", legacy: "elrs.lua" }[e]),
  ...(e === "official" ? [] : ["ExpressLRS"]),
].map((n) => `SCRIPTS/TOOLS/${n}`).concat(e === "official" ? otherVersions("elrs") : []);
// 공식 Betaflight 스크립트로 바꾸면 KHARMA 판에만 있는 파일은 지움
const bfLeftovers = () => bfPick() === "official" ? ["ui_kharma", "TEMPLATES/800x480"].flatMap((n) => [`SCRIPTS/BF/${n}.lua`, `SCRIPTS/BF/${n}.luac`]).concat(otherVersions("bf")) : [];

/* ---------- SD카드에 있는 것에 맞추기 ---------- */
// found: 읽은 결과. synced: 설정을 카드에 맞췄으므로, 켜져 있던 것을 끄면 지움. 맞추지 않았으면(이어서 넣기 등) 아무것도 지우지 않음
let found = null, synced = false;
const usable = () => [...chosen(), ...(found && !$("wipe").checked ? found.otherVoices : [])]; // 조종기에서 쓸 수 있는 음성: 고른 것과 카드에만 있는 것
// 카드에 있던 것 중 끈 것. paths는 폴더나 파일
function removals() {
  if (!found || $("wipe").checked) return [];
  const out = [], add = (label, paths, key) => out.push({ label, paths, key });
  for (const r of logo.resets()) add(t("item.logo", r.label), [r.path]);
  if (!synced) return out;
  for (const v of found.voices) if (!chosen().includes(v)) add(t("item.voice", voiceName(v)), [`SOUNDS/${v}`]);
  // 「넣지 않음」으로 바꾸면 카드의 ELRS 화면을 모두, 다른 것으로 바꾸면 있던 것만
  if (found.elrs !== "none" && elrsPick() !== found.elrs) add(t(`item.elrs.${found.elrs}`), cards.tops((elrsPick() === "none" ? Object.values(parts.elrs).flat() : parts.elrs[found.elrs]).map((f) => f.path.replace(VERSION_DIR, ""))), elrsPick() === "none" && "elrs-script");
  if (found.bf !== "none" && bfPick() === "none") add(t(`item.bf.${found.bf}`), cards.tops(parts.betaflight[found.bf].map((f) => f.path.replace(VERSION_DIR, ""))), "betaflight-script");
  const on = pickedGroups();
  for (const g of parts.images) if (found.groups.includes(g.name) && !on.includes(g)) add(t("item.image", groupName(g)), g.files.map((f) => f.path), !on.length && "images");
  if (found.locator && !$("locator").checked) add("Model Locator", cards.tops(parts.locator.map((f) => f.path)), "model-locator");
  return out;
}
// 지울 파일과 크기. 이번에 넣을 파일은 빼고
function filesOf(r, sizes = onCardNow) {
  if (!(sizes instanceof Map)) return [];
  const keep = new Set(plan().map((j) => j.path.toLowerCase())), low = r.paths.map((p) => p.toLowerCase());
  return [...sizes].filter(([k]) => !keep.has(k) && low.some((p) => k === p || k.startsWith(p + "/")));
}
const settings = () => JSON.stringify({ ...snapshot(), mine: 0 });
const pickElrs = (e) => { document.querySelector(`[name=elrs][value=${e === "legacy" ? "official" : e}]`).checked = true; if (e === "legacy") $("elrs-version").value = LEGACY; else if (e === "official") $("elrs-version").value = officialVersion("elrs"); };
// 카드에 있는 대로 설정을 바꿈. KHARMA 데이터가 없는 카드는 알아본 것만 맞추고 나머지는 권장값을 둠. 바뀐 것이 있으면 true
function sync() {
  const before = settings(), f = found, check = (name, on) => { for (const i of document.querySelectorAll(`[name=${name}]`)) { i.checked = on(i.value); if (name === "group") i.dispatchEvent(new Event("change")); } };
  if (f.kharma || f.voices.length) { voiceTouched = true; check("voice", (v) => f.voices.includes(v)); }
  if (f.kharma || f.elrs !== "none") pickElrs(f.elrs);
  if (f.kharma || f.bf !== "none") check("bf", (v) => v === f.bf);
  for (const [kind, v] of [["elrs", f.elrsVersion], ["bf", f.bfVersion]]) if (officialVersions(kind).includes(v)) $(`${kind}-version`).value = v;
  if (f.kharma || f.groups.length) check("group", (v) => f.groups.includes(parts.images[v].name));
  if (f.kharma || f.locator) $("locator").checked = f.locator;
  // 파일이 같은 기종은 카드로 구별되지 않으므로, 이미 고른 것이 맞으면 그대로 둠
  if (f.models.length && !f.models.includes($("sd-model").value)) $("sd-model").value = f.models.find((m) => MODELS.find((x) => x.id === m).name === flashed()?.model) ?? f.models[0];
  synced = true;
  refresh();
  if (f.kharma && f.active && usable().includes(f.active)) $("active").value = f.active;
  return settings() !== before;
}
async function readCard(done = false) {
  found = null; synced = false;
  found = await cards.read(card, parts);
  await logo.readCard(card, done);
  cardVersions = found.versions;
}
function showFound() {
  const wipe = $("wipe").checked;
  for (const l of document.querySelectorAll("#voices label")) {
    const on = found?.active === l.querySelector("input").value;
    let tag = l.querySelector(".using");
    if (!on) { if (tag) { put(tag, ""); tag.remove(); if (!l.querySelector(".tag")) l.classList.remove("tagged"); } continue; }
    if (!tag) { tag = Object.assign(document.createElement("span"), { className: "tag using" }); l.children[1].after(tag); l.classList.add("tagged"); put(tag, () => t("tag.using")); }
  }
  put($("active-off"), () => (found?.active && synced && !usable().includes(found.active) ? t("voices.off", voiceName(found.active), $("active").value ? voiceName($("active").value) : "") : ""));
  const o = found && { voices: found.otherVoices, ...found.others }, some = o ? Object.entries(o).filter(([, l]) => l.length) : [];
  $("only").hidden = !some.length;
  showCardVoices();
  put($("only-text"), () => (some.length ? [t(wipe ? "only.wipe" : "only"), ...some.map(([k, l]) => `${t(`only.${k}`)}: ${l.slice(0, 8).map((n) => (k === "voices" && n === found.active ? `${n} (${t("tag.using")})` : n)).join(", ")}${l.length > 8 ? ` ${t("work.more", l.length - 8)}` : ""}`)].join("\n") : ""));
}

// 카드에만 있는 음성: 카드의 파일로 미리 듣기
let heard = "";
function showCardVoices() {
  const list = found?.otherVoices ?? [], key = JSON.stringify([scanId, list]);
  if (key === heard) return;
  heard = key;
  for (const b of $("only-voices").querySelectorAll("button")) listen.drop(b);
  $("only-voices").replaceChildren(...list.map((v) => {
    const row = Object.assign(document.createElement("div"), { className: "voice" }), root = card;
    row.append(listen.button(`card:${v}`, () => v, async () => {
      const wavs = async (dir) => (await core.names(root, dir)).filter((x) => !x.dir).map((x) => `${dir}/${x.name}`);
      const paths = listen.pick([...(await wavs(`SOUNDS/${v}/SYSTEM`)), ...(await wavs(`SOUNDS/${v}`))]);
      return (await Promise.all(paths.map((p) => core.fileAt(root, p)))).filter(Boolean);
    }), Object.assign(document.createElement("span"), { textContent: v }));
    return row;
  }));
}

let cardVersions = null;
const flashed = () => { try { return JSON.parse(localStorage.getItem("kharma-flashed")); } catch { return null; } };
const when = (x) => { const d = new Date(x); return isNaN(d) ? x : d.toLocaleString(lang === "ko" ? "ko-KR" : "en-GB", { dateStyle: "medium", timeStyle: "short" }); };
function showMatch() {
  const now = part(parts.versions, "kharma"), min = part(parts.versions, "firmware"), f = flashed(), onCard = part(cardVersions, "kharma");
  const lines = [[t("match.data", now)]];
  if (!f) lines.push([t("match.none", min)]);
  else if (f.version === now) lines.push([t("match.same", f.version, f.model, when(f.when)), "good"]);
  else lines.push([t("match.old", f.version, now)]);
  if (card) lines.push(onCard === now ? [t("match.card.same", onCard), "good"] : onCard ? [t("match.card.old", onCard, now), "bad"] : [t("match.card.none")]);
  $("match").replaceChildren(...lines.map(([t, c]) => Object.assign(document.createElement("p"), { textContent: t, className: c ?? "" })));
}

// 넣기를 막는 것과 고칠 자리. 없으면 null
let told = "";
const missing = (s) =>
  !canWrite ? [() => t("blocked.status"), "blocked"]
  : s === "fw" ? (!fwModel() ? [() => t("model.pick"), "fw-model"] : null)
  : !usable().length ? [() => t("usage.novoice"), "voices"]
  : full() && !sdModel() ? [() => t("usage.needmodel"), "sd-model"]
  : !mine.ready() ? [() => t("usage.mine"), "my-drop"]
  : !logo.ready() ? [() => t("usage.logo"), "logo-box"] : null;
function tell(s) {
  const m = missing(s);
  if (!m) return false;
  told = s; refresh();
  $(m[1]).scrollIntoView({ block: "center" });
  return true;
}

let pending = null, reloaded = false;
let mineScreen = "";
function refresh() {
  if (!parts) return;
  // 기종이 바뀌면 종료 화면과 로고를 그 화면 크기로 다시 만듦
  $("my-model").value = $("logo-model").value = $("sd-model").value;
  $("my-screen").hidden = !mine.needsScreen();
  if (mineScreen !== (sdModel()?.screen ?? "")) { mineScreen = sdModel()?.screen ?? ""; mine.reconvert(); logo.reconvert(); }
  mine.update(); logo.update();
  const v = usable(), before = $("active").value;
  $("active").replaceChildren(...v.map((n) => new Option(voiceName(n), n)));
  if (v.includes(before)) $("active").value = before;
  $("active").disabled = busy || !v.length;
  showFound();
  $("backup-opts").hidden = !$("backup").checked;
  $("wipe-opts").hidden = !$("wipe").checked;
  $("range-opts").hidden = !full();
  $("range-warn").hidden = !$("wipe").checked || full();
  $("base-size").textContent = sdModel() ? mb(core.onCard(parts.base[sdModel().screen])) : "";
  showUsage();
  // 넣기는 작업 중이 아니면 늘 켜 둠. 못 하는 이유는 누른 뒤에 알리고, 풀리면 지움
  for (const s of ["sd", "fw"]) {
    $(`${s}-go`).disabled = busy;
    if (told === s && !missing(s)) told = "";
    put($(`${s}-why`), () => (told === s && missing(s)?.[0]()) || "");
  }
  $("sd-go").textContent = t(busy ? "sd.go.busy" : $("wipe").checked ? "sd.go.wipe" : pending?.phase === "write" ? "sd.go.resume" : "sd.go");
  showPending();
  $("fw-go").textContent = t(busy ? "fw.go.busy" : "fw.go");
  for (const [s, h, key] of [["sd", card, "sd.pick"], ["fw", drive?.handle, "uf2.pick"]]) { $(`${s}-pick`).lastElementChild.textContent = h ? t("picked", h.name) : t(key); $(`${s}-pick`).classList.toggle("set", !!h); }
  $("scope-warn").hidden = !($("backup").checked && $("wipe").checked && document.querySelector("[name=scope]:checked").value === "settings");
  const m = fwModel(), f = fwPart();
  $("fw-file").textContent = !m ? "" : !f ? t("fw.nofile") : t(!m.uf2 ? "fw.nouf2" : m.file ? "fw.shared" : "fw.file", f.path);
  // 이 페이지에서 펌웨어를 쓸 수 없는 기종은 쓰기 칸을 빼고 2단계로 안내. 주 단추는 다음에 누를 것 하나
  const manual = !!m && (!m.uf2 || !f), nextUp = manual || fwSent;
  $("fw-write").hidden = manual;
  $("fw-manual").hidden = !manual;
  $("fw-version-row").hidden = $("fw-older").hidden = !!m && !m.uf2;
  $("fw-go").classList.toggle("main", !nextUp);
  $("go-sd").classList.toggle("main", nextUp);
  $("fw-pick").disabled = !canWrite || busy;
  $("sd-pick").disabled = !canWrite || busy;
  for (const i of document.querySelectorAll("#sd input:not([type=text]), #sd-model, #lanes, #my-model, #logo-model, #my-add, #fw-model, #fw-version, #elrs-version, #bf-version, nav button, #go-sd, #go-fw")) i.disabled = busy;
}

async function run(task) {
  listen.stop();
  busy = true; $("newer").hidden = true; refresh();
  try { await task(); } finally { busy = false; refresh(); checkBuild(); }
}
// 작업 중에 탭을 닫거나 새로 고치면 브라우저가 물음
addEventListener("beforeunload", (e) => { if (busy) { e.preventDefault(); e.returnValue = true; } });

function show(s) {
  stage = s; listen.stop();
  $("warning").open = s === "fw"; // 2단계에서는 접어 넣기 단추가 바로 보이게
  for (const o of ["sd", "fw"]) { $(o).hidden = o !== s; $(`tab-${o}`).setAttribute("aria-selected", o === s); }
  history.replaceState(null, "", `#${s}`);
  if (parts) showMatch();
}
for (const s of ["sd", "fw"]) {
  $(`tab-${s}`).onclick = () => show(s);
  $(`go-${s}`).onclick = () => { show(s); document.querySelector("nav").scrollIntoView(); };
}
// 작업 중에는 단계를 바꾸지 않으므로 주소도 지금 단계로 되돌림
addEventListener("hashchange", () => { if (busy) return history.replaceState(null, "", `#${stage}`); show(location.hash === "#sd" ? "sd" : "fw"); document.querySelector("nav").scrollIntoView(); });
$("copy").onclick = async () => {
  await navigator.clipboard.writeText([navigator.userAgent, t(`${stage}.name`), ...[...$(`log-${stage}`).children].map((l) => l.textContent)].join("\n"));
  put($("copy"), () => t("copied")); setTimeout(() => put($("copy"), () => t("copy")), 1500);
};
work.init({
  retry: (s) => $(`${s}-go`).click(),
  go2: () => { show("sd"); document.querySelector("nav").scrollIntoView(); },
});

/* ---------- SD카드 ---------- */
async function pickCard() {
  let changed = false;
  try {
    const h = await showDirectoryPicker({ id: "kharma-sd", mode: "readwrite" });
    card = null; cardVersions = null; found = null; synced = false;
    info("sd-info", () => t("sd.reading"), "sub");
    if (pending?.phase !== "write" && pending) pending.saved = null; // 다른 카드일 수 있으므로 백업부터 다시
    const c = await core.inspectCard(h);
    if (c.uf2) info("sd-info", () => t("sd.isuf2"), "bad");
    else if (!c.ok) info("sd-info", () => t("sd.not", h.name), "bad");
    else {
      card = h;
      if (c.empty) setRange("full"); else await readCard();
      // 이어서 넣을 것이 있으면 그때 고른 것이 우선
      changed = !!found && !pending && sync();
      const kharma = found?.kharma, resumed = !!pending;
      info("sd-info", () => (c.empty ? t("sd.empty", h.name) : `${t("sd.ok", h.name)} ${resumed ? "" : t(kharma ? "sd.synced" : "sd.synced.none")}`), "good");
    }
    const used = !!card;
    log(() => t("log.sd", h.name, c.dirs.join(", "), used));
  } catch (e) {
    if (e.name !== "AbortError") { card = null; info("sd-info", () => explain(e), "bad"); log(() => detail(e), "bad"); }
  }
  showMatch();
  return changed;
}
$("sd-pick").onclick = () => run(pickCard).finally(scanCard);
// 파일 창은 누른 직후에만 열 수 있음. 폴더를 고르고 확인하는 사이 시간이 지났으면 한 번 더 누르게 함
async function pickSave(options) {
  try { return await showSaveFilePicker(options); }
  catch (e) {
    if (e.name !== "SecurityError") throw e;
    if (!(await ask(t("sd.save"), t("sd.save.text"), t("sd.save.yes")))) throw new DOMException("", "AbortError");
    return showSaveFilePicker(options);
  }
}

$("sd-go").onclick = async () => {
  if (busy) return;
  await Promise.all([mine.settled(), logo.settled()]);
  if (busy || tell("sd")) return;
  let changed = false;
  await run(async () => { if (!card) changed = await pickCard(); });
  // 설정이 카드에 맞춰 바뀌었으면 넣기 전에 보고 다시 누르게 함
  if (changed) { info("sd-info", () => t("sd.synced.look"), "good"); $("sd-info").scrollIntoView({ block: "center" }); return scanCard(); }
  // 빈 카드를 고르면 범위가 공식 기본까지로 바뀌므로 다시 확인
  if (!card || tell("sd")) return scanCard();
  await run(writeCard).finally(scanCard);
};
/* ---------- 이어서 넣기 ---------- */
// 끝나지 않은 넣기. phase: start(카드 그대로), erase(지우다 멈춤), write(지우기는 끝났거나 없었고 일부만 들어감)
// 페이지를 새로 고쳐도 남게 브라우저에 적어 둠. 받은 파일(got)과 백업 내용은 이 페이지에만 있음
const PENDING = "kharma-pending";
// 받은 파일은 그만두어도 이 페이지에 남겨 다음에 다시 받지 않음(다 넣으면 비움)
let received = new Map();
// 동시 처리: 고른 값을 이 브라우저에 기억
const LANES = "kharma-lanes";
try { const v = localStorage.getItem(LANES); if ([...$("lanes").options].some((o) => o.value === v)) $("lanes").value = v; } catch { }
$("lanes").onchange = () => { try { localStorage.setItem(LANES, $("lanes").value); } catch { } };
// 진행 팝업에 보일 동시 개수와 속도. 지우기는 크기가 없어 파일 수로
const laneText = (tune, erasing) => { const n = tune.limit, s = tune.speed(); return () => `${t("lanes.now", n)}${!s ? "" : ` · ${erasing ? t("lanes.files", Math.round(s.files)) : `${mb1(s.bytes)}/s`}`}`; };
const snapshot = () => ({
  voices: chosen(), active: $("active").value, elrs: elrsPick(), elrsVersion: officialVersion("elrs"), bf: bfPick(), bfVersion: officialVersion("bf"), groups: pickedGroups().map((g) => g.name), range: full() ? "full" : "kharma", model: $("sd-model").value,
  scope: document.querySelector("[name=scope]:checked").value, mine: mine.count() + logo.count(), ...Object.fromEntries(["locator", "backup", "wipe", "keep", "skip"].map((i) => [i, $(i).checked])),
});
function keepPending() {
  const { got, saved, ...rest } = pending;
  try { localStorage.setItem(PENDING, JSON.stringify({ ...rest, savedName: saved?.name ?? rest.savedName })); } catch (e) { log(() => detail(e), "bad"); }
}
function forget() { pending = null; reloaded = false; localStorage.removeItem(PENDING); }
// 새로 고친 뒤: 골랐던 것을 그대로 되돌림
function restore() {
  let p;
  try { p = JSON.parse(localStorage.getItem(PENDING)); } catch { }
  if (!p?.ui) return;
  reloaded = true;
  choose(p.ui);
  if (p.phase === "write") { $("wipe").checked = false; $("backup").checked = false; }
  pending = { ...p, saved: null, got: new Map() };
  refresh();
  if (p.ui.voices.includes(p.ui.active)) $("active").value = p.ui.active;
}
// 적어 둔 것대로 화면의 선택을 되돌림
function choose(u) {
  const box = (name, on) => { for (const i of document.querySelectorAll(`[name=${name}]`)) { i.checked = on(i.value); if (name === "group") i.dispatchEvent(new Event("change")); } };
  voiceTouched = true;
  box("voice", (v) => u.voices.includes(v)); box("group", (v) => u.groups.includes(parts.images[v].name));
  for (const [name, v] of [["bf", u.bf ?? "none"], ["range", u.range], ["scope", u.scope]]) box(name, (x) => x === v);
  pickElrs(u.elrs);
  for (const [kind, v] of [["elrs", u.elrs === "legacy" ? null : u.elrsVersion], ["bf", u.bfVersion]]) if (officialVersions(kind).includes(v)) $(`${kind}-version`).value = v;
  for (const i of ["locator", "backup", "wipe", "keep"]) $(i).checked = u[i];
  $("skip").checked = !!u.skip;
  $("sd-model").value = u.model;
}
function showPending() {
  const p = pending;
  $("pending").hidden = !p || busy;
  if (!p || busy) return;
  put($("pending-text"), () => [t(`pending.${p.phase}`, when(p.when)), p.phase === "write" && t(p.erased ? "pending.off.erased" : "pending.off"), (p.saved?.name ?? p.savedName) && t("work.backup.at", p.saved?.name ?? p.savedName), reloaded && p.ui.mine && t("pending.mine", p.ui.mine)].filter(Boolean).join("\n"));
}
$("pending-drop").onclick = () => { $("backup").checked = pending.ui.backup; forget(); refresh(); };

/* ---------- 새 판 알림 ---------- */
// 작업 중에는 묻지도 알리지도 않음. 서버가 꺼져 있거나 판을 알려 주지 않으면 그대로 둠
async function checkBuild() {
  if (busy || document.hidden || !parts?.build || !$("newer").hidden) return;
  const r = await fetch("version.json", { cache: "no-store" }).then((x) => (x.ok ? x.json() : null)).catch(() => null);
  if (!busy && r?.build && r.build !== parts.build) $("newer").hidden = false;
}
setInterval(checkBuild, 30000);
document.addEventListener("visibilitychange", checkBuild);
$("newer-go").onclick = () => location.reload();

const mark = (j) => (j.data ? "" : `${j.path}|${j.size}|${j.time ?? ""}`); // 이미 쓴 파일의 목록에 적는 이름. 내 이미지는 적지 않고 늘 다시 씀
async function writeCard() {
  scanId++;
  $("usage-more").open = false;
  done("sd", false);
  const wipe = $("wipe").checked, keep = $("keep").checked, skip = $("skip").checked, elrs = elrsPick(), active = $("active").value, screen = full() ? sdModel().screen : null, images = pickedGroups(), myCount = mine.count(), logos = logo.jobs().map((j) => t("item.logo", j.name));
  const jobs = plan(), again = !wipe && pending?.phase === "write" ? pending : null, settingsOnly = document.querySelector("[name=scope]:checked").value === "settings";
  // 끈 것 지우기. 지우다 멈춘 것을 이어서 할 때는 그때 정한 것
  const drops = wipe ? [] : again ? again.drops ?? [] : pending?.drops?.length ? pending.drops : removals(), dropActive = found?.active && synced && !wipe && !usable().includes(found.active) ? voiceName(found.active) : null;
  const before = !drops.length ? null : onCardNow instanceof Map ? onCardNow : core.sizesOf(await core.listing(card));
  let step = "backup", touched = !!pending && pending.phase !== "start", saved = pending?.saved ?? null, left = [];
  // 끝나지 않으면 다음에 이어서 할 수 있게 적어 둠
  const ui = snapshot();
  pending = { when: Date.now(), phase: again ? "write" : touched ? "erase" : "start", erased: again?.erased ?? false, saved, ui: again ? { ...ui, backup: again.ui.backup } : ui, drops, gone: [...(pending?.gone ?? []), ...drops.map((r) => r.key).filter(Boolean)], wrote: again?.wrote ?? [], got: received };
  const now = pending;
  work.open("sd", [...($("backup").checked ? ["backup"] : []), "get", ...(wipe || drops.length ? ["erase"] : []), "write", "check"]);
  // 단계마다 걸린 시간을 기록에 남김
  const spent = [], lanes = [];
  let since = performance.now();
  const lap = (key) => { const x = performance.now(); spent.push([key, (x - since) / 1000]); since = x; };
  const cancel = () => { if (!touched) forget(); work.end("cancel", () => t(touched ? "sd.cancelled.part" : "sd.cancelled"), { next: savedAt(saved) }); };
  // 백업과 받기를 함께. 하나가 실패하면 다른 것도 멈추고, 둘 다 멈춘 뒤에 알림(뒤에 남은 일이 다시 하기와 겹치지 않게)
  const halt = new AbortController(), stop = () => halt.signal.aborted, had = new Set(), backing = $("backup").checked;
  const together = async (tasks) => {
    let first = null;
    await Promise.all(tasks.map(async ([key, task]) => {
      const t0 = performance.now();
      try { await task(); spent.push([key, (performance.now() - t0) / 1000]); }
      catch (e) { if (first) return; first = e; step = key; halt.abort(); work.unpause(); }
    }));
    since = performance.now();
    if (first) throw first;
  };
  // 카드의 목록은 한 번만 읽어 백업과 「이미 있는 파일 확인」에 함께 씀
  const needList = !!again || skip;
  let reading = null;
  const list = () => (reading ??= (async () => { if (again) await core.sweep(card, jobs); return core.listing(card, stop); })());
  const backUp = async () => {
    const tick = (text, part = null, file = "") => work.tick(text, part, file, "", "backup"), note = (x) => work.note(x, "backup");
    work.start("backup", () => t("sd.checking"));
    const { empty } = await core.inspectCard(card);
    if (empty) { log(() => t("log.nobackup")); return work.skip("backup", () => t("work.empty")); }
    if (saved && !saved.bad.length && saved.settingsOnly === settingsOnly) { note(() => t("work.saved", saved.name, saved.files)); return work.finish("backup"); } // 다시 하기: 방금 한 백업을 씀
    const d = new Date(), day = `${d.toLocaleDateString("sv-SE")}-${d.toLocaleTimeString("sv-SE").slice(0, 5).replace(":", "")}`; // 시각까지: 다시 할 때 앞의 백업을 덮어쓰지 않게
    tick(() => t("sd.waitsave"), 0);
    // 저장 창은 누른 직후에만 열리므로 목록을 기다리지 않고 먼저 엶. 목록은 그동안 읽음
    const choosing = pickSave({ id: "kharma-backup", suggestedName: `radio-sd-backup-${day}.zip`, types: [{ description: "zip", accept: { "application/zip": [".zip"] } }] });
    list().catch(() => {}); // 오류는 아래에서 기다릴 때 나옴
    const save = await choosing;
    if (await card.resolve(save)) throw fail("err.backup.incard");
    tick(() => t("sd.counting"));
    // 담기를 앞 80%, 다시 읽어 확인하기를 뒤 20%로 셈
    const r = await core.backup(await list(), save, settingsOnly ? core.KEEP : null, (i, n, p, check) => tick(() => t(check ? "sd.verifying" : "sd.backing", i, n), check ? 0.8 + (0.2 * i) / n : (0.8 * i) / n, p),
      (c) => log(() => (settingsOnly ? t("log.scope.settings", c.files, sizeOf(c.bytes), c.all) : t("log.scope.all", c.files, sizeOf(c.bytes)))), stop);
    saved = now.saved = { name: save.name, settingsOnly, ...r };
    note(() => t("work.saved", save.name, r.files));
    for (const b of r.bad) log(() => t("log.lost", b.path, detail(b.error)), "bad");
    if (!r.bad.length) log(() => t("log.backup", save.name, r.files, sizeOf(r.bytes)), "good");
    else if (!stop()) {
      const few = r.bad.slice(0, 5).map((b) => b.path).join("\n");
      if (!(await ask(t("sd.lost", r.bad.length), t("sd.lost.text", r.bad.length > 5 ? t("more", few, r.bad.length - 5) : few), t("sd.lost.yes")))) throw Object.assign(new Error(), { stopped: true, declined: true });
    }
    work.finish("backup");
  };
  const getFiles = async () => {
    work.start("get", () => t(needList ? "sd.reading" : "sd.checking"));
    if (needList) {
      const there = await list();
      // 이어서 할 때: 그 작업에서 이미 쓴 것이 카드에 그 크기로 있으면 건너뜀. 끊기기 직전에 쓴 것은 다 저장되지 않았을 수 있어 다시 씀
      if (again) {
        const wrote = new Set((again.wrote ?? []).slice(0, -16));
        for (const j of core.present(there, jobs.filter((j) => wrote.has(mark(j))))) had.add(j);
        now.wrote = [...had].map(mark);
        const n = had.size;
        log(() => t("log.resume", n));
      }
      // 옵션을 켰으면 같은 크기로 있는 것도
      if (skip) {
        for (const j of core.present(there, jobs)) had.add(j);
        log(() => t("log.diff", jobs.length, had.size, jobs.length - had.size));
      }
    }
    const need = jobs.filter((j) => !had.has(j));
    await core.getAll(need, now.got, (d, n, p) => work.tick(() => t("sd.getting", mb(d), mb(n)), d / n, p, "", "get"), () => {
      keepPending(); // 멈춘 사이 새로 고쳐도 고른 것이 남게
      log(() => t("log.offline"), "bad");
      return work.pause(() => t("err.fetch"), () => t(touched ? "sd.pause.part" : "sd.pause"), "get");
    }, halt.signal);
    work.note(() => [t("work.files", need.length), had.size && t("work.skipped", had.size)].filter(Boolean).join("\n"), "get");
    work.finish("get");
  };
  try {
    await together([...(backing ? [["backup", backUp]] : []), ["get", getFiles]]);
    const todo = jobs.filter((j) => !had.has(j)), size = todo.reduce((n, j) => n + j.size, 0), skipped = had.size, same = new Set([...[...had].map((j) => j.path.toLowerCase()), ...(keep ? logo.keeps() : [])]);
    if (wipe) {
      step = "erase";
      work.go("erase", () => t("work.confirm"));
      work.tick(() => t("work.confirm"), 0);
      const what = t(keep ? "sd.ask.keep" : "sd.ask.all");
      const kept = !saved ? t("sd.ask.nobackup") : settingsOnly ? t("sd.ask.settings", saved.name, saved.files, saved.plan.all) : saved.bad.length ? `${saved.name}\n${t("sd.lost", saved.bad.length)}` : t("sd.ask.full", saved.name, saved.files);
      if (!(await ask(t("sd.ask", card.name), `${what}${skipped ? `\n${t("sd.ask.same", skipped)}` : ""}\n\n${kept}`, t("sd.ask.yes")))) { log(() => t("log.noerase")); return cancel(); }
      touched = now.erased = true;
      now.phase = "erase"; cardVersions = null;
      keepPending();
      since = performance.now();
      const tune = core.tuner(+$("lanes").value), r = await core.erase(card, keep, same, (i, n, p) => work.tick(() => t("sd.erasing", i, n), i / n, p, laneText(tune, true)), tune);
      lanes.push(["erase", tune.limit]);
      left = r.bad;
      work.note(() => t("work.files", r.files));
      log(() => t("log.erased", r.names.join(", "), r.files));
      for (const b of left) log(() => t("log.left", b.path, detail(b.error)), "bad");
      lap("erase");
    }
    if (drops.length) {
      step = "erase";
      work.go("erase", () => t("work.confirm"));
      work.tick(() => t("work.confirm"), 0);
      const lines = drops.map((r) => t("sd.drop.line", r.label, filesOf(r, before).length));
      if (!(await ask(t("sd.drop", drops.length), [lines.join("\n"), dropActive && t("voices.off", dropActive, voiceName(active)), saved ? savedAt(saved)() : t("sd.ask.nobackup")].filter(Boolean).join("\n\n"), t("sd.drop.yes")))) { log(() => t("log.noerase")); return cancel(); }
      touched = true; now.phase = "erase";
      keepPending();
      const keepThese = new Set(jobs.map((j) => j.path.toLowerCase())), paths = drops.flatMap((r) => r.paths);
      for (const [i, p] of paths.entries()) { await core.removeIfThere(card, p, keepThese); work.tick(() => t("sd.erasing", i + 1, paths.length), (i + 1) / paths.length, p); }
      now.drops = [];
      work.note(() => t("sd.dropped", drops.length));
      log(() => t("log.dropped", lines.join(", ")));
      lap("erase");
    }
    step = "write";
    work.go("write", () => t("sd.checking"));
    touched = true; now.phase = "write";
    keepPending();
    const t0 = performance.now();
    // 작은 파일이 많아 시간은 크기보다 파일 수를 따라감. 막대와 남은 시간도 파일 수로
    const tune = core.tuner(+$("lanes").value);
    const marks = new Map(todo.map((j) => [j.path, mark(j)]));
    let kept = t0;
    await core.writeAll(card, todo, now.got, (d, n, p, i, all) => { if (marks.get(p)) now.wrote.push(marks.get(p)); if (performance.now() - kept > 2000) { kept = performance.now(); keepPending(); } const sec = (performance.now() - t0) / 1000, left = sec > 5 && i < all ? (sec / i) * (all - i) : 0; work.tick(() => `${t("sd.writing", i, all, mb(d))}${left > 5 ? ` · ${left < 60 ? t("left.sec", Math.ceil(left / 10) * 10) : t("left.min", Math.ceil(left / 60))}` : ""}`, i / all, p, laneText(tune)); }, tune);
    if (todo.length) lanes.push(["write", tune.limit]);
    for (const p of elrsLeftovers(elrs)) if (await core.removeIfThere(card, p)) log(() => t("log.elrs", p));
    for (const p of bfLeftovers()) await core.removeIfThere(card, p);
    work.note(() => `${t("work.files", todo.length)}, ${sizeOf(size)}${skipped ? `\n${t("work.skipped", skipped)}` : ""}`);
    lap("write");
    step = "check";
    work.go("check", () => t("sd.checking"));
    // 도중에 건너뛰면 본 데까지만. 이미 찾은 것이 있으면 그래도 실패로 알림
    let enough = false;
    work.skippable(() => { enough = true; });
    const { bad: wrong, seen } = await core.check(card, jobs, (i, n, p) => work.tick(() => t("sd.check", i, n), i / n, p), () => enough);
    work.skippable(null);
    if (wrong.length) throw Object.assign(fail("err.check", wrong.length), { left: wrong });
    const partly = seen < jobs.length;
    if (partly) log(() => t("log.skipcheck", seen, jobs.length));
    const text = versionsText(cardVersions, now.gone);
    await core.writeFile(card, "kharma-versions.txt", text);
    step = "voicetxt";
    await core.writeFile(card, "RADIO/voice.txt", active);
    work.note(() => (partly ? t("work.seen", seen, jobs.length) : t("work.files", jobs.length)));
    cardVersions = text;
    showMatch();
    lap("check");
    const sec = (performance.now() - t0) / 1000;
    log(() => t("log.time", spent.map(([k, s]) => `${t(`work.step.${k}`)} ${s.toFixed(1)}`).join(", "), lanes.map(([k, n]) => `${t(`work.step.${k}`)} ${n}`).join(", ")));
    log(() => t("log.sd.done", todo.length, sec.toFixed(0), screen ? t("log.range.full", screen) : t("log.range.kharma"), active, elrs, bfPick(), [...images.map(groupName), ...(myCount ? [t("images.count", t("mine.h"), myCount)] : []), ...logos].join(", ")), "good");
    done("sd", true);
    $("backup").checked = now.ui.backup;
    forget(); received = new Map();
    try { await readCard(true); sync(); } catch (e) { log(() => detail(e), "bad"); } // 다음에는 지금 카드와 견줌. 다 넣은 뒤라 읽지 못해도(카드를 바로 뺌) 실패가 아님
    work.end(left.length ? "warn" : "done", () => (left.length ? t("sd.done.bad", left.length) : t("sd.done")), { next: () => [partly && t("late.now"), make(savedAt(saved))].filter(Boolean).join("\n"), bad: { title: () => t("work.bad.erase", left.length), paths: left.map((b) => b.path) } });
    if (partly) late = { jobs, mine: work.opened(), next: savedAt(saved), ui };
  } catch (e) {
    if (e.stopped) { log(() => t(e.declined ? "log.declined" : "log.stopped")); if (touched) keepPending(); return cancel(); }
    if (e.name === "AbortError" && step === "backup") { log(() => t("log.nosave")); return cancel(); }
    log(() => t("log.fail", t(`step.${step}`), detail(e)), "bad");
    const after = e.newer ? (touched ? "sd.after.newer.part" : "sd.after.newer") : !touched ? "sd.after.backup" : now.erased ? "sd.after.erased" : "sd.after.write", at = savedAt(saved);
    keepPending();
    if (now.phase === "write") { $("wipe").checked = false; $("backup").checked = false; } // 이미 지우고 백업했으므로 다시 하지 않음
    const bad = e.left ? { title: () => t("work.bad.write", e.left.length), paths: e.left } : e.path ? { title: () => t("work.bad.at"), paths: [e.path] } : null;
    work.end("fail", () => t("sd.fail", t(`step.${step}`), explain(e)), { next: () => [t(after), make(at)].filter(Boolean).join("\n"), bad, at: step === "voicetxt" ? "check" : step, buttons: e.newer ? ["close"] : ["retry", "close"] });
  }
}
// 브라우저는 폴더 경로를 알려 주지 않으므로 파일 이름과 「고른 폴더」로 알림
const savedAt = (saved) => (saved ? () => t("work.backup.at", saved.name) : "");

/* ---------- 펌웨어 ---------- */
async function pickDrive() {
  drive = null;
  try {
    const h = await showDirectoryPicker({ id: "kharma-uf2", mode: "readwrite" });
    let text;
    try { text = await (await (await h.getFileHandle("INFO_UF2.TXT")).getFile()).text(); }
    catch (e) {
      if (e.name !== "NotFoundError") throw e;
      info("fw-info", () => t("uf2.not", h.name), "bad");
      return log(() => t("log.notuf2", h.name));
    }
    drive = { handle: h, board: text.match(/^Board-ID:\s*(\S+)/m)?.[1] ?? null };
    log(() => t("log.uf2", h.name, text.trim().replace(/\s*\r?\n/g, " / ")));
    showBoard();
  } catch (e) {
    if (e.name !== "AbortError") { info("fw-info", () => explain(e), "bad"); log(() => detail(e), "bad"); }
  }
}
$("fw-pick").onclick = () => run(pickDrive);
function showBoard() {
  if (!drive) return info("fw-info", "", "");
  const { board: found, handle } = drive, id = board(fwModel()), same = found === id;
  info("fw-info", () => (same ? t("uf2.same", handle.name, found) : t("uf2.differs", id ?? t("unknown"), found ?? t("unknown"))), same ? "good" : "bad");
}

$("fw-go").onclick = async () => {
  if (busy || tell("fw")) return;
  if (!drive) await run(pickDrive);
  if (drive) await run(writeDrive);
};
async function writeDrive() {
  const m = fwModel(), id = board(m), f = fwPart(), version = f.path.match(/-(\d+\.\d+\.\d+)\.uf2$/)?.[1];
  let step = "check", sent = false;
  done("fw", false);
  fwSent = false;
  next("next.before");
  work.open("fw", ["file", "open", "data", "close"]);
  try {
    work.go("file", () => t("fw.checking"));
    const data = await (await core.download(`firmware/${f.path}${at(f)}`, f.size, () => { log(() => t("log.offline"), "bad"); return work.pause(() => t("err.fetch"), () => t("fw.pause"), "file"); })).arrayBuffer();
    if ((await core.sha256(data)) !== f.sha256) throw fail("err.sum");
    const uf2 = core.readUf2(data);
    if (uf2.device !== id) throw fail("err.device", uf2.device);
    log(() => t("log.file", f.path, uf2.blocks, uf2.device, f.sha256.slice(0, 12)));
    const same = drive.board === id;
    const found = drive.board ?? t("unknown"), key = same ? "fw.ask" : "fw.askdiff";
    work.tick(() => t("work.confirm.fw"), 1);
    const yes = await ask(t(key), same ? t("fw.ask.text", modelName(m), version) : t("fw.askdiff.text", id, found, version), t(`${key}.yes`));
    if (!yes) { log(() => t("log.nowrite")); return work.end("cancel", () => t("fw.cancelled")); }
    if (!same) log(() => t("log.differs", id, found), "bad");
    // 단계마다 기록: 드라이브가 진짜 저장장치가 아니라 어디서 실패하는지가 이번 시험의 핵심
    const t0 = performance.now(), ok = (key, cls) => { const sec = ((performance.now() - t0) / 1000).toFixed(1); log(() => t("log.step", t(`step.${key}`), sec), cls); };
    work.note(f.path.split("/").pop());
    work.go("open", () => t("fw.writing"));
    step = "create"; const h = await drive.handle.getFileHandle("KHARMA.UF2", { create: true }); ok("create");
    step = "open"; const w = await h.createWritable(); ok("open");
    work.go("data", () => t("fw.writing")); step = "data"; sent = fwSent = true; await w.write(data); ok("data");
    work.note(sizeOf(f.size)); work.go("close", () => t("fw.writing")); step = "close"; await w.close(); ok("close", "good");
    done("fw", true);
    next("next.done");
    localStorage.setItem("kharma-flashed", JSON.stringify({ version, model: m.name, when: new Date().toISOString() }));
    $("sd-model").value = m.id;
    work.end("done", () => t("fw.done"), { buttons: ["go", "close"] });
  } catch (e) {
    if (e.stopped) { log(() => t("log.stopped")); return work.end("cancel", () => t("fw.cancelled")); }
    log(() => t("log.fail", t(`step.${step}`), detail(e)), "bad");
    if (sent) next("next.maybe");
    // 보낸 뒤의 오류는 들어갔을 수도 있음: 조종기 화면으로 판단하게 하고 두 길을 모두 둠
    work.end(sent ? "unsure" : "fail", () => t(sent ? "fw.fail.sent" : "fw.fail", t(`step.${step}`), explain(e)), { next: () => t(sent ? "fw.after.sent" : "fw.after"), buttons: sent ? ["close", "retry", "go"] : ["retry", "close"] });
  } finally { if (sent) { drive = null; info("fw-info", () => t("uf2.again"), "sub"); $("next-steps").hidden = false; } }
}

/* ---------- 시작 ---------- */
for (const s of ["sd", "fw"]) done(s, false);
put($("copy"), () => t("copy"));
next("next.before");
show(location.hash === "#sd" ? "sd" : "fw");
$("sd-link").textContent = `${location.origin}/#sd`;
for (const s of ["sd-model", "my-model", "logo-model", "fw-model"]) $(s).append(new Option("", ""), ...MODELS.map((m) => new Option("", m.id)));
// 말을 바꾸면 다시 만들 것
onLang(() => {
  for (const s of ["sd-model", "my-model", "logo-model", "fw-model"]) for (const o of $(s).options) o.textContent = o.value ? modelName(MODELS.find((m) => m.id === o.value)) : t("model.pick");
  if (parts) { if (!busy) firstVoice(); listVersions(); showMatch(); refresh(); }
});
for (const b of document.querySelectorAll("[data-lang]")) b.onclick = () => setLang(b.dataset.lang);
const screenSize = () => sdModel()?.screen.slice(1).split("x").map(Number);
logo.init({ list: $("logos"), busy: () => busy, changed: () => refresh(), screen: screenSize });
render();
const imagePaths = (all) => parts.images.filter((g, i) => !all || document.querySelector(`[name=group][value="${i}"]`).checked).flatMap((g) => g.files.map((f) => f.path));
mine.init({
  list: $("mine"), busy: () => busy, changed: () => refresh(),
  screen: screenSize,
  taken: (chosenOnly) => (parts ? imagePaths(chosenOnly) : []),
  onCard: (p) => onCardNow instanceof Map && !$("wipe").checked && onCardNow.has(p.toLowerCase()),
});
$("my-add").onclick = () => $("my-file").click();
$("my-file").onchange = async () => { const f = [...$("my-file").files]; $("my-file").value = ""; await mine.add(f); };
for (const s of ["my-model", "logo-model"]) $(s).onchange = () => { $("sd-model").value = $(s).value; refresh(); };
const notOver = () => { for (const x of document.querySelectorAll(".over")) x.classList.remove("over"); };
// 그림을 칸 밖에 놓아도 브라우저가 그 파일을 열어 페이지가 사라지지 않게 함
addEventListener("dragover", (e) => { if (!e.dataTransfer.types.includes("Files")) return; e.preventDefault(); const at = e.target.closest?.("#my-drop, .logo"), on = !!at && !busy; e.dataTransfer.dropEffect = on ? "copy" : "none"; for (const x of document.querySelectorAll("#my-drop, .logo")) x.classList.toggle("over", on && x === at); });
addEventListener("dragleave", (e) => { if (!e.relatedTarget) notOver(); });
addEventListener("drop", (e) => { if (!e.dataTransfer.types.includes("Files")) return; e.preventDefault(); notOver(); if (busy || !parts || logo.dropOn(e.target, e.dataTransfer.files)) return; if (e.target.closest?.("#my-drop")) mine.add([...e.dataTransfer.files]); });
{ const m = MODELS.find((x) => x.name === flashed()?.model); if (m) $("sd-model").value = m.id; }
$("fw-model").onchange = () => { $("sd-model").value ||= $("fw-model").value; showBoard(); refresh(); };
for (const i of ["locator", "backup", "keep", "sd-model", "fw-version"]) $(i).onchange = refresh;
// 버전을 바꾸면 그 줄도 고름
for (const kind of ["elrs", "bf"]) $(`${kind}-version`).onchange = () => { document.querySelector(`[name=${kind}][value=official]`).checked = true; refresh(); };
$("usage-more").ontoggle = () => { $("usage-body").hidden = !$("usage-more").open; };
for (const i of document.querySelectorAll("[name=range], [name=elrs], [name=bf], [name=scope]")) i.onchange = refresh;
// 지우면 공식 파일도 사라지므로 전체를 기본으로. 그 뒤 직접 바꿀 수 있음
$("wipe").onchange = () => { setRange($("wipe").checked ? "full" : "kharma"); refresh(); };
if (!canWrite) {
  $("blocked").hidden = false;
  put($("blocked"), () => (isSecureContext ? t("blocked.browser") : t("blocked.address", location.host, location.port || 80)));
  $("copy").hidden = !navigator.clipboard;
}
try {
  const r = await fetch("manifest.json", { cache: "no-store" });
  if (!r.ok) throw fail("err.server", r.status);
  parts = await r.json();
  const box = (name, value, text, files, checked = false) => {
    const l = document.createElement("label"), i = Object.assign(document.createElement("input"), { type: "checkbox", name, value, checked, onchange: () => { if (name === "voice") voiceTouched = true; refresh(); } });
    const label = document.createElement("span");
    put(label, text);
    l.append(i, label, Object.assign(document.createElement("span"), { className: "size", textContent: mb(core.onCard(files)) }));
    return l;
  };
  // 음성 줄을 한 번만 만들고, 말이 바뀌면 순서만 바꿔 다시 놓음(고른 것은 그대로)
  const rows = new Map();
  const voiceRow = (id, files, official) => {
    const item = document.createElement("div"), l = box("voice", id, () => plainName(id), files);
    if (TAGS[id]) { const tag = Object.assign(document.createElement("span"), { className: "tag" }); put(tag, () => t(TAGS[id])); l.children[1].after(tag); l.classList.add("tagged"); }
    const row = Object.assign(document.createElement("div"), { className: "voice" });
    row.append(l, listen.button(id, () => plainName(id), () => Promise.all(listen.pick(files.map((f) => f.path)).map(async (p) => {
      const r = await fetch((official ? "voices/" : "sdcard/") + p.split("/").map(encodeURIComponent).join("/") + at(files.find((f) => f.path === p)));
      if (!r.ok) throw new Error(`${r.status} ${p}`);
      return r.blob();
    }))));
    item.append(row);
    if (official) {
      const source = Object.assign(document.createElement("p"), { className: "source" }), small = document.createElement("small");
      small.dataset.t = has(`source.${id}`) ? `source.${id}` : "source.none";
      source.append(small); item.append(source);
    }
    rows.set(id, { item, group: `${official ? "o" : "k"}.${voiceLang(id)}` });
  };
  for (const n of Object.keys(parts.voices)) voiceRow(n, parts.voices[n]);
  for (const v of parts.official) voiceRow(v.id, v.files, true);
  $("voices").append(...[...rows.values()].map((r) => r.item)); // 먼저 화면에 넣어야 render()가 기본값과 출처 문구를 채움
  onLang(() => {
    const other = lang === "ko" ? "en" : "ko", first = FIRST_VOICE[lang], put1 = [];
    for (const g of ["rec", `k.${lang}`, `k.${other}`, `o.${lang}`, `o.${other}`]) {
      const ids = [...rows.keys()].filter((id) => (g === "rec" ? id === first : id !== first && rows.get(id).group === g)).sort((a, b) => plainName(a).localeCompare(plainName(b), lang));
      if (ids.length) put1.push(Object.assign(document.createElement("h3"), { textContent: t(`voices.${g}`) }), ...ids.map((id) => rows.get(id).item));
    }
    $("voices").replaceChildren(...put1); refresh();
  });
  parts.images.forEach((g, n) => {
    const thumbs = Object.assign(document.createElement("div"), { className: "thumbs" });
    for (const f of g.files) {
      const name = f.path.split("/").pop().replace(/\.\w+$/, ""), fig = document.createElement("figure");
      fig.append(Object.assign(document.createElement("img"), { src: "sdcard/" + f.path.split("/").map(encodeURIComponent).join("/"), alt: "", loading: "lazy" }), Object.assign(document.createElement("figcaption"), { textContent: name }));
      thumbs.append(fig);
    }
    const l = box("group", String(n), () => t("images.count", groupName(g), g.files.length), g.files, true);
    l.firstChild.addEventListener("change", () => thumbs.classList.toggle("off", !l.firstChild.checked));
    $("images").append(l, thumbs);
  });
  render();
  restore();
} catch (e) { for (const s of ["fw", "sd"]) info(`${s}-info`, () => t("err.parts", e.text?.() ?? e.message), "bad"); }
