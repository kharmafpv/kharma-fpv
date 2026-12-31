// 「조종기 업데이트」 페이지를 GitHub Pages에 올릴 폴더로 만듦. 릴리스 파일은 브라우저가 직접 읽을 수 없어(CORS) 여기서 미리 받아 함께 올림.
// 쓰는 법: node web/radio-update/build.mjs <새 폴더>   (Node.js 22 이상, unzip 필요)
import { createHash } from "node:crypto";
import { execFileSync } from "node:child_process";
import { cp, mkdir, mkdtemp, readFile, readdir, rm, stat, writeFile } from "node:fs/promises";
import { existsSync } from "node:fs";
import { tmpdir } from "node:os";
import path from "node:path";

const here = import.meta.dirname, sdcard = path.join(here, "../../sdcard"), parts = path.join(here, "parts");
const REPO = process.env.GITHUB_REPOSITORY || "kharmafpv/kharma-fpv";
if (!process.argv[2] || existsSync(process.argv[2])) { console.error("새 폴더 이름을 주세요: node build.mjs <새 폴더>"); process.exit(1); }
const out = path.resolve(process.argv[2]), to = (...p) => path.join(out, ...p);
const json = async (f) => JSON.parse(await readFile(f, "utf8")), sha = (data) => createHash("sha256").update(data).digest("hex");
const skip = (src) => !/(^|\/)(\.DS_Store|\._[^/]*)$/.test(src);
const downloads = await json(path.join(here, "downloads.json"));

async function get(url, want) {
  const r = await fetch(url);
  if (!r.ok) throw new Error(`${r.status} ${url}`);
  const data = Buffer.from(await r.arrayBuffer());
  if (want && sha(data) !== want) throw new Error(`SHA-256이 다릅니다: ${url}`);
  return data;
}
// zip을 받아 확인하고, 안의 from 폴더(없으면 전체)를 dir에 풂
async function unpack({ zip, sha256, from = "" }, dir) {
  const tmp = await mkdtemp(path.join(tmpdir(), "radio-update-"));
  await writeFile(path.join(tmp, "a.zip"), await get(zip, sha256));
  execFileSync("unzip", ["-q", path.join(tmp, "a.zip"), "-d", path.join(tmp, "x")]);
  await cp(path.join(tmp, "x", from), dir, { recursive: true, filter: skip });
  await rm(tmp, { recursive: true });
}
// 폴더의 파일 목록. time은 내용의 해시로, 페이지가 받은 파일이 이 목록과 같은 판인지 확인하는 데 씀
async function list(root, dir = "") {
  const found = [];
  for (const e of (await readdir(path.join(root, dir), { withFileTypes: true })).sort((a, b) => (a.name < b.name ? -1 : 1))) {
    if (e.name.startsWith(".")) continue;
    const rel = dir ? `${dir}/${e.name}` : e.name;
    if (e.isDirectory()) found.push(...(await list(root, rel)));
    else { const data = await readFile(path.join(root, rel)); found.push({ path: rel, size: data.length, time: sha(data).slice(0, 16) }); }
  }
  return found;
}

const versions = await readFile(path.join(sdcard, "kharma-versions.txt"), "utf8"), version = versions.match(/^kharma=(\S+)/m)[1];
await cp(path.join(here, "public"), out, { recursive: true, filter: skip });
await cp(parts, out, { recursive: true, filter: (s) => skip(s) && !s.endsWith("image-groups.json") });
// en은 english-nana와 내용이 같아 뺌
await cp(sdcard, to("sdcard"), { recursive: true, filter: (s) => skip(s) && s !== path.join(sdcard, "SOUNDS/en") });

// 최신 판과 이전 판을 모두 합쳐 5개까지(판이 늘어도 목록과 페이지 용량이 늘지 않게). 이전 판은 페이지에서 쓸 수 있는 uf2만
await mkdir(to("firmware"));
for (const v of [...new Set([version, ...downloads.olderFirmware])].slice(0, 5)) {
  const release = `https://github.com/${REPO}/releases/download/kharma-v${v}`, sums = (await get(`${release}/SHA256SUMS.txt`)).toString();
  for (const f of downloads.firmware) {
    if (v !== version && !f.endsWith(".uf2")) continue;
    const name = `kharma-${f.replace(".", `-${v}.`)}`, want = sums.split("\n").map((l) => l.trim().split(/\s+\*?/)).find(([, n]) => n === name)?.[0];
    if (!want) throw new Error(`SHA256SUMS.txt에 없습니다: ${name}`);
    await writeFile(to("firmware", name), await get(`${release}/${name}`, want));
  }
}
for (const v of downloads.voices) await unpack({ ...v, from: `SOUNDS/${v.from}` }, to("voices", v.id));
for (const p of downloads.parts) await unpack(p, to(p.to));
const officialOf = (kind) => downloads.parts.map((p) => p.to.split("/")).filter(([k, v]) => k === kind && /^v\d/.test(v)).map(([, v]) => v); // 공식 판의 폴더: v1.2.0, v1.1.0 ...
for (const v of officialOf("betaflight")) for (const f of ["LICENSE.txt", "SOURCE.txt"]) await cp(path.join(parts, "betaflight/kharma/SCRIPTS/BF", f), to("betaflight", v, "SCRIPTS/BF", f));

// 페이지가 읽는 목록
const all = await list(to("sdcard")), voices = {}, images = [], kharma = [], locator = [];
for (const f of all) {
  const v = f.path.match(/^SOUNDS\/([^/]+)\//)?.[1];
  if (v) (voices[v] ??= []).push(f);
  else if (f.path.startsWith("IMAGES/")) images.push(f);
  else if (f.path === "SCRIPTS/TOOLS/elrsV3.lua") kharma.push(f);
  else if (f.path.startsWith("SCRIPTS/")) locator.push(f);
}
// 이미지 묶음: image-groups.json, 그리고 IMAGES 아래 폴더. 어디에도 없으면 「기타」
const groups = (await json(path.join(parts, "image-groups.json"))).map((g) => ({ name: g.name, files: images.filter((f) => g.files.includes(f.path.slice(7))) }));
for (const f of images) {
  if (!/\.(png|bmp|jpe?g)$/i.test(f.path) || groups.some((g) => g.files.includes(f))) continue;
  const dir = f.path.split("/").length > 2 ? f.path.split("/")[1] : "기타";
  let g = groups.find((x) => x.name === dir);
  if (!g) groups.push((g = { name: dir, files: [] }));
  g.files.push(f);
}
// SOUNDS/en의 음성은 en 폴더에서만 쓰여 넣지 않음
const scripts = async (dir) => (await list(to("betaflight"), dir)).filter((f) => !f.path.startsWith(`${dir}/SOUNDS/`));
const base = {};
for (const e of (await readdir(to("base"))).sort()) if (/^c\d+x\d+$/.test(e)) base[e] = await list(to("base"), e);
const firmware = [];
for (const f of await list(to("firmware"))) firmware.push({ ...f, sha256: sha(await readFile(to("firmware", f.path))) });
const official = [];
for (const v of downloads.voices) official.push({ id: v.id, files: await list(to("voices"), v.id) });
const manifest = {
  voices, official, locator, versions, base, firmware,
  elrs: { kharma, official: (await Promise.all(officialOf("elrs").map((v) => list(to("elrs"), v)))).flat(), legacy: await list(to("elrs"), "legacy") },
  betaflight: { kharma: await scripts("kharma"), official: (await Promise.all(officialOf("betaflight").map(scripts))).flat() },
  credits: all.find((f) => f.path === "SOUNDS/CREDITS.md"),
  images: groups.filter((g) => g.files.length), imagesReadme: images.find((f) => f.path === "IMAGES/README.md"),
};
// 판: 부품 목록과 페이지 파일을 모두 합친 값. 하나라도 바뀌면 달라짐
const build = sha(JSON.stringify([manifest, await list(path.join(here, "public"))])).slice(0, 16);
await writeFile(to("manifest.json"), JSON.stringify({ ...manifest, build }));
await writeFile(to("version.json"), JSON.stringify({ build }));

let bytes = 0, files = 0;
for (const e of await readdir(out, { recursive: true, withFileTypes: true })) if (e.isFile()) { bytes += (await stat(path.join(e.parentPath, e.name))).size; files++; }
console.log(`KHARMA ${version}, 판 ${build}: 파일 ${files}개, ${(bytes / 1e6).toFixed(0)} MB (GitHub Pages 한도 1 GB)`);
if (bytes > 1e9) { console.error("GitHub Pages 한도를 넘었습니다."); process.exit(1); }
