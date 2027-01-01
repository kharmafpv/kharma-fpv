// 진행 중 팝업: 1단계 쓰기와 2단계 백업, 지우기, 넣기, 확인이 모두 여기에 나옴
import { onLang, t } from "./i18n.js";
const $ = (id) => document.getElementById(id), box = $("work");
const make = (x) => (typeof x === "function" ? x() : x ?? "");
const SHOWN = 100; // 못 한 파일 목록에 이름을 보일 최대 개수
let w = null;

// 멈춰서 다시 연결을 기다리는 것(pause)도 하는 중으로 봄: 닫히지 않음
export const running = () => w?.state === "run" || w?.state === "pause";
export function open(s, keys) {
  w = { s, state: "run", buttons: [], steps: keys.map((key) => ({ key, state: "wait", note: "", text: "", part: null, file: "", lane: "" })), text: "", skipping: null };
  $("work-log").open = false;
  draw();
  if (!box.open) box.showModal();
  box.focus();
}
const step = (key) => w.steps.find((x) => x.key === key), nows = () => w.steps.filter((x) => x.state === "now"), now = () => nows()[0];
// 앞 단계를 끝내고 다음 단계로
export function go(key, text) {
  for (const x of nows()) x.state = "done";
  w.skipping = null;
  start(key, text);
}
// 하던 단계를 끝내지 않고 함께 시작(백업과 받기). 이때는 tick과 note에 key를 줌
export function start(key, text) { Object.assign(step(key), { state: "now", text, part: null, file: "", lane: "" }); draw(); }
export function finish(key) { step(key).state = "done"; draw(); }
export function skip(key, note) { Object.assign(w.steps.find((x) => x.key === key), { state: "skip", note }); draw(); }
export function note(text, key) { (key ? step(key) : now()).note = text; draw(); }
// part: 이 단계에서 끝난 비율(0~1). 모르면 null
// lane: 동시 개수와 속도
export function tick(text, part = null, file = "", lane = "", key = null) { Object.assign(key ? step(key) : now(), { text, part: part === null ? null : Math.min(part, 1), file, lane }); bars(); }
// 이 단계를 도중에 건너뛰는 단추. 다음 단계로 가거나 끝나면 사라짐
export function skippable(act) { w.skipping = act; draw(); }
// 서버가 끊겨 멈춤. 함께 하던 단계는 계속 나아감. 「다시 연결」은 true, 「그만두기」는 false
let answer = null;
export function pause(text, next, key) {
  Object.assign(step(key), { text: () => t("work.halt", make(text)), file: "", lane: "" });
  Object.assign(w, { state: "pause", next, buttons: ["resume", "stop"] });
  draw();
  $("work-resume").focus();
  return new Promise((r) => { answer = (yes) => { answer = null; Object.assign(w, { state: "run", next: "", buttons: [] }); step(key).text = () => t("work.reconnect"); draw(); box.focus(); r(yes); }; });
}
// 함께 하던 일이 실패해 더 기다릴 까닭이 없음
export const unpause = () => answer?.(false);
// 끝난 뒤 뒤에서 한 확인의 결과로 안내를 바꿈. 그사이 다른 작업을 열었으면 건드리지 않음
export const opened = () => w;
// at: 실패한 단계(둘을 함께 하던 중일 때)
// state: done, warn(끝났지만 못 한 것이 있음), fail, unsure(보낸 뒤의 오류라 들어갔을 수도 있음), cancel
export function end(state, text, { next = "", bad = null, buttons = ["close"], at = null } = {}) {
  const all = nows(), last = all.find((x) => x.key === at) ?? all.at(-1);
  for (const x of all) if (x !== last) x.state = "wait";
  if (last) last.state = state === "fail" || state === "unsure" ? "fail" : state === "cancel" ? "wait" : "done";
  Object.assign(w, { state, text, next, skipping: null, bad: bad?.paths.length ? bad : null, buttons });
  draw();
  $(`work-${buttons[0]}`).focus();
}

function bars() {
  const on = nows(), run = running();
  const all = w.steps.reduce((n, x) => n + (x.state === "done" || x.state === "skip" ? 1 : x.state === "now" ? x.part ?? 0 : 0), 0) / w.steps.length;
  // 둘을 함께 할 때는 둘째 단계의 글과 막대를 아래에 하나 더
  for (const [i, s] of ["", "2"].entries()) {
    const x = on[i], bar = $(`work-bar${s}`);
    if (s) $("work-run2").hidden = !x;
    $(`work-status${s}`).textContent = make(run ? x?.text : s ? "" : w.text);
    $(`work-file${s}`).textContent = x?.file ?? "";
    if (x?.part == null) bar.removeAttribute("value"); else bar.value = x.part;
  }
  $("work-lane").textContent = make(on[0]?.lane);
  $("work-lane").hidden = on.length > 1;
  $("work-all").value = all;
  $("work-pct").textContent = `${Math.floor(all * 100)}%`;
}
function draw() {
  if (!w) return;
  const run = running(), halted = w.state === "pause", pause = halted && nows().length < 2; // 함께 하던 단계가 나아가고 있으면 멈춘 것으로 보이지 않게
  box.dataset.state = halted && !pause ? "run" : w.state;
  $("work-title").textContent = t(run && !pause ? `work.${w.s}` : `work.${w.state}`, t(`${w.s}.h`));
  $("work-warn").textContent = t(`work.warn.${w.s}`);
  $("work-warn").hidden = !run || pause;
  $("work-run").hidden = !run;
  $("work-steps").replaceChildren(...w.steps.map((x) => {
    const li = document.createElement("li"), name = document.createElement("span"), side = document.createElement("small");
    li.className = x.state;
    if (x.state === "now") li.setAttribute("aria-current", "step");
    name.textContent = t(`work.step.${x.key}`);
    side.textContent = make(x.note) || (x.state === "wait" ? "" : t(`work.is.${x.state}`));
    li.append(name, side);
    return li;
  }));
  bars();
  $("work-next").textContent = run && !halted ? "" : make(w.next);
  $("work-bad").hidden = run || !w.bad;
  if (!run && w.bad) {
    const { title, paths } = w.bad, li = (x) => Object.assign(document.createElement("li"), { textContent: x });
    $("work-bad-title").textContent = make(title);
    $("work-bad-list").replaceChildren(...paths.slice(0, SHOWN).map(li), ...(paths.length > SHOWN ? [li(t("work.more", paths.length - SHOWN))] : []));
  }
  for (const s of ["fw", "sd"]) $(`log-${s}`).hidden = s !== w.s;
  // 첫 단추가 주 단추
  $("work-buttons").hidden = run && !halted && !w.skipping;
  $("work-skip").hidden = !run || !w.skipping;
  for (const b of ["go", "retry", "close", "resume", "stop"]) { const on = (!run || halted) && w.buttons.includes(b); $(`work-${b}`).hidden = !on; $(`work-${b}`).classList.toggle("main", on && w.buttons[0] === b); }
  // 닫은 뒤에도 마지막 결과와 기록을 다시 볼 수 있게
  for (const s of ["fw", "sd"]) $(`last-${s}`).hidden = run || s !== w.s;
}
export function show() { if (!box.open) box.showModal(); box.focus(); }
onLang(draw);

export function init({ retry, go2 }) {
  const close = () => { if (!running()) box.close(); };
  $("work-close").onclick = close;
  $("work-skip").onclick = () => { const act = w.skipping; w.skipping = null; draw(); box.focus(); act?.(); };
  $("work-resume").onclick = () => answer?.(true);
  $("work-stop").onclick = () => answer?.(false);
  $("work-retry").onclick = () => { const s = w.s; close(); retry(s); };
  $("work-go").onclick = () => { close(); go2(); };
  for (const s of ["fw", "sd"]) $(`last-${s}`).onclick = () => { box.showModal(); box.focus(); };
  // 쓰는 중에는 Esc로도 닫히지 않게. closedby를 모르는 브라우저에서 닫히면 다시 엶
  box.addEventListener("cancel", (e) => { if (e.target === box && running()) e.preventDefault(); });
  box.addEventListener("close", (e) => { if (e.target === box && running()) box.showModal(); });
  $("work-log").ontoggle = () => { const pre = $(`log-${w?.s ?? "fw"}`); pre.scrollTop = pre.scrollHeight; };
}
