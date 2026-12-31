// 음성 미리 듣기: 그 음성 폴더의 wav 몇 개를 이어서 재생. 한 번에 하나만
import { onLang, t } from "./i18n.js";
const CLIPS = ["hello", "telemko", "lowbatt", "timovr1"]; // 시작 인사, 텔레메트리 끊김, 배터리 낮음, 타이머
const player = new Audio(), buttons = new Map(); // 단추 → { key, name }
const ICON = { play: "M7 4.5v15l12-7.5z", stop: "M6.5 6.5h11v11h-11z" };
let now = null, turn = 0, release = null, note = null;

// 파일 경로들에서 대표 문장을 고름. 없는 것은 그 음성에 있는 다른 것으로 채움
export function pick(paths) {
  const wav = paths.filter((p) => /\.wav$/i.test(p)), system = wav.filter((p) => /(^|\/)SYSTEM\/[^/]+$/i.test(p));
  const found = CLIPS.map((n) => system.find((p) => p.toLowerCase().endsWith(`/${n}.wav`))).filter(Boolean);
  for (const p of [...system, ...wav]) { if (found.length >= CLIPS.length) break; if (!found.includes(p)) found.push(p); }
  return found;
}
function draw() {
  for (const [b, { key, name }] of buttons) {
    const on = key === now, text = t(on ? "listen.stop" : "listen", name());
    b.setAttribute("aria-label", text); b.title = text; b.classList.toggle("on", on);
    b.querySelector("path").setAttribute("d", on ? ICON.stop : ICON.play);
  }
}
onLang(draw);
export function stop() {
  turn++; now = null;
  player.pause(); release?.(); release = null;
  draw();
}
async function play(key, load, button) {
  stop();
  note?.remove(); note = null;
  const mine = turn;
  now = key; draw();
  try {
    const clips = await load();
    if (!clips.length) throw new Error("wav 없음");
    for (const clip of clips) {
      if (mine !== turn) return;
      const url = URL.createObjectURL(new Blob([clip], { type: "audio/wav" }));
      try {
        await new Promise((yes, no) => { release = yes; player.onended = yes; player.onerror = () => no(player.error); player.src = url; player.play().catch((e) => (mine === turn ? no(e) : yes())); });
      } finally { URL.revokeObjectURL(url); }
    }
  } catch (e) {
    if (mine !== turn) return;
    console.warn(e);
    note = Object.assign(document.createElement("p"), { className: "listen-note", textContent: t("listen.fail") });
    note.setAttribute("role", "alert");
    button.parentElement.after(note);
  }
  if (mine === turn) stop();
}
// key: 음성마다 하나. name: 화면에 보일 이름(함수). load: 재생할 Blob들을 돌려줌
export function button(key, name, load) {
  const b = Object.assign(document.createElement("button"), { type: "button", className: "listen", innerHTML: '<svg viewBox="0 0 24 24" aria-hidden="true"><path/></svg>' });
  b.onclick = () => (now === key ? stop() : play(key, load, b));
  buttons.set(b, { key, name }); draw();
  return b;
}
export function drop(b) { if (buttons.get(b)?.key === now) stop(); buttons.delete(b); b.remove(); }
