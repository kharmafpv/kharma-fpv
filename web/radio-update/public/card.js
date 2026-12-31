// 고른 SD카드에 무엇이 들어 있는지 읽음. 폴더 목록과 작은 파일만 보므로 금방 끝남
import * as core from "./core.js";
import { paths as logos } from "./logo.js";
const BOARDS = { tx16smk3: ["tx16smk3"], gx15: ["gx15", "gx15-max"], tx16s: ["tx16s-mk2", "tx16s-mk1"] }; // radio.yml의 board. 파일이 같은 기종은 구별되지 않음
// 한 부품이 차지하는 폴더나 파일: SCRIPTS/TOOLS/x, WIDGETS/x처럼 다른 것과 섞이지 않는 가장 위
export function tops(paths) {
  const out = new Set();
  for (const p of paths) {
    const s = p.split("/"), n = s[0] === "SCRIPTS" && ["TOOLS", "TELEMETRY", "FUNCTIONS", "MIXES"].includes(s[1]) ? 3 : 2, top = s.slice(0, n).join("/");
    out.add(top);
    if (s.length === n && top.endsWith(".lua")) out.add(top + "c"); // 조종기가 만든 .luac도 함께
  }
  return [...out];
}

// known: 우리가 넣을 수 있는 것. { voices, official, elrs, betaflight, images, locator, base }
export async function read(root, known) {
  const names = (path) => core.names(root, path), text = (path) => core.readText(root, path);
  const [sounds, tools, widgets, themes, images, bf, voiceTxt, radio, versions] = await Promise.all([
    names("SOUNDS"), names("SCRIPTS/TOOLS"), names("WIDGETS"), names("THEMES"), names("IMAGES"), names("SCRIPTS/BF"),
    text("RADIO/voice.txt"), text("RADIO/radio.yml"), text("kharma-versions.txt"),
  ]);
  const has = (list, name) => list.some((x) => x.name.toLowerCase() === name.toLowerCase());
  const [elrsText, locatorText] = await Promise.all([has(tools, "elrsV3.lua") ? text("SCRIPTS/TOOLS/elrsV3.lua") : "", has(tools, "locator_by_rssi") ? text("SCRIPTS/TOOLS/locator_by_rssi/app.lua") : ""]);
  const elrsVersion = has(tools, "ExpressLRS") ? (await text("SCRIPTS/ELRS/version.lua"))?.match(/"([\d.]+)"/)?.[1] : null;
  const dirs = sounds.filter((x) => x.dir), ids = [...Object.keys(known.voices), ...known.official.map((v) => v.id)];
  const id = (name) => ids.find((i) => i.toLowerCase() === name.toLowerCase()) ?? name;
  // 조종기가 쓰는 음성: KHARMA는 voice.txt, 공식 EdgeTX는 radio.yml의 언어(기본 en). 폴더가 있을 때만
  const active = [voiceTxt?.trim(), radio?.match(/^ttsLanguage:\s*"?(\w+)/m)?.[1], "en"].filter(Boolean).find((n) => has(dirs, n));
  const ourImages = new Set(known.images.flatMap((g) => g.files.map((f) => f.path.slice(7).toLowerCase())));
  const onCard = (g) => g.files.filter((f) => f.path.split("/").length === 2 ? has(images, f.path.slice(7)) : has(images, f.path.split("/")[1])).length;
  const usual = new Set([...Object.values(known.base).flat(), ...known.elrs.official, ...known.elrs.legacy, ...known.elrs.kharma, ...known.betaflight.kharma, ...known.locator].flatMap((f) => tops([f.path.replace(/^(c\d+x\d+|v[\d.]+|legacy|kharma)\//, "")])).map((p) => p.toLowerCase()));
  const own = (list, dir, on = (x) => x.dir) => list.filter((x) => on(x) && !usual.has(`${dir}/${x.name}`.toLowerCase())).map((x) => x.name);
  return {
    kharma: /^kharma=/m.test(versions ?? ""), versions,
    voices: dirs.map((x) => id(x.name)).filter((n) => ids.includes(n)),
    otherVoices: dirs.map((x) => id(x.name)).filter((n) => !ids.includes(n)),
    active: active ? id(active) : null,
    elrs: has(tools, "ExpressLRS") ? "official" : /KHARMA/.test(elrsText ?? "") ? "kharma" : has(tools, "elrs.lua") ? "legacy" : "none",
    elrsVersion, bfVersion: versions?.match(/^betaflight-script=([\d.]+) Betaflight official/m)?.[1], // 공식 화면의 판. 모르면 없음
    bf: !has(tools, "bf.lua") ? "none" : has(bf, "ui_kharma.lua") ? "kharma" : "official",
    groups: known.images.filter((g) => onCard(g) * 2 > g.files.length).map((g) => g.name), // 절반 넘게 있으면 넣은 묶음으로 봄
    locator: /KHARMA/.test(locatorText ?? ""),
    models: BOARDS[radio?.match(/^board:\s*"?([\w-]+)/m)?.[1]] ?? [],
    others: {
      widgets: own(widgets, "WIDGETS"), themes: own(themes, "THEMES"),
      tools: own(tools, "SCRIPTS/TOOLS", (x) => x.dir || /\.lua$/i.test(x.name)).concat(elrsText && !/KHARMA/.test(elrsText) ? ["elrsV3.lua"] : []),
      images: images.filter((x) => !x.dir && /\.(png|bmp|jpe?g)$/i.test(x.name) && !ourImages.has(x.name.toLowerCase()) && !logos.includes(`IMAGES/${x.name.toLowerCase()}`)).map((x) => x.name),
    },
  };
}
