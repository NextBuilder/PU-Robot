#pragma once
#include <WebServer.h>

namespace Web {
  inline WebServer server(80);

  inline const char PAGE[] = R"HTML(<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name="theme-color" content="#f3f4f8">
<title>PU</title><style>
:root{--bg:#f3f4f8;--card:#fff;--ink:#0d0f14;--ink2:#5d6270;--ink3:#6b7080;--hair:#e7e9ef;--fill:#f1f2f6;--blue:#0a6cff;--green:#30c75e;--red:#ff3b30;--mood:#f5a300;--glass:color-mix(in oklab,#fbfbfd 62%,transparent);--glass-solid:#f9f9fb;--edge:color-mix(in oklab,#fff 70%,transparent);--hi:color-mix(in oklab,#fff 90%,transparent);--lift:0 1px 2px rgba(15,20,40,.04),0 10px 30px -12px rgba(15,20,40,.12);--float:0 12px 40px -10px rgba(15,20,40,.22),0 2px 6px rgba(15,20,40,.06);--spring:cubic-bezier(.34,1.56,.64,1);--ease:cubic-bezier(.2,.8,.2,1)}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html{background:var(--bg);color-scheme:light}
body{margin:0;color:var(--ink);font:16px/1.45 -apple-system,BlinkMacSystemFont,"SF Pro Text","Segoe UI Variable Text","Segoe UI",Roboto,system-ui,sans-serif;font-variant-numeric:tabular-nums;-webkit-font-smoothing:antialiased;letter-spacing:-.011em;background:var(--bg);min-height:100vh;overflow-x:hidden}
::selection{background:color-mix(in oklab,var(--blue) 22%,transparent)}
input,select{caret-color:var(--blue)}
.aura{position:fixed;inset:-20vh -30vw auto;height:78vh;z-index:0;pointer-events:none;filter:blur(48px);opacity:.85}
.aura i{position:absolute;border-radius:42% 58% 63% 37%/45% 41% 59% 55%;background:var(--mood);transition:background 1.2s var(--ease);animation:blob 18s ease-in-out infinite alternate}
.aura i:nth-child(1){width:62vw;height:42vh;left:30vw;top:14vh;opacity:.42}
.aura i:nth-child(2){width:46vw;height:34vh;left:62vw;top:26vh;opacity:.22;background:#7aa7ff;animation-duration:23s}
.aura i:nth-child(3){width:40vw;height:30vh;left:16vw;top:34vh;opacity:.2;background:#ff8fb7;animation-duration:27s}
@keyframes blob{50%{border-radius:58% 42% 38% 62%/52% 60% 40% 48%;transform:translate(4vw,3vh) rotate(18deg) scale(1.08)}100%{transform:translate(-3vw,-2vh) rotate(-10deg)}}
main{position:relative;z-index:1;max-width:540px;margin:0 auto;padding:calc(84px + env(safe-area-inset-top)) 16px calc(124px + env(safe-area-inset-bottom))}
.lg{background:var(--glass-solid);box-shadow:inset 0 1px 0 var(--hi),inset 0 0 0 1px var(--edge),var(--float)}
@supports ((backdrop-filter:blur(1px)) or (-webkit-backdrop-filter:blur(1px))){.lg{background:var(--glass);-webkit-backdrop-filter:blur(24px) saturate(160%);backdrop-filter:blur(24px) saturate(160%)}}
.lg:before{content:"";position:absolute;inset:0;border-radius:inherit;pointer-events:none;background:radial-gradient(140px circle at var(--x,50%) var(--y,0%),rgba(255,255,255,.75),transparent 70%);opacity:0;transition:opacity .4s}
.lg.touch:before{opacity:1}
.bar{position:fixed;z-index:20;top:calc(10px + env(safe-area-inset-top));left:12px;right:12px;max-width:516px;margin:0 auto;height:56px;border-radius:999px;display:flex;align-items:center;justify-content:space-between;padding:0 8px 0 18px;overflow:hidden}
.mark{display:flex;align-items:center;gap:12px}
.mark svg{height:22px;width:auto}
.net{display:flex;align-items:center;gap:6px;font-size:13px;font-weight:500;color:var(--ink2)}
.net i{width:7px;height:7px;border-radius:50%;background:var(--green);box-shadow:0 0 0 3px color-mix(in oklab,var(--green) 18%,transparent)}
body.off .net i{background:var(--red);box-shadow:0 0 0 3px color-mix(in oklab,var(--red) 18%,transparent)}
.clock{display:flex;align-items:center;gap:8px;padding:9px 14px;border-radius:999px;background:color-mix(in oklab,#fff 70%,transparent)}
.clock b{font-size:15px;font-weight:650;letter-spacing:-.01em}
.clock span{font-size:13px;color:var(--ink2)}
.hero{text-align:center;padding-top:8px}
.facewrap{position:relative;width:212px;margin:0 auto}
.face{width:100%;height:auto;display:block;overflow:visible;filter:drop-shadow(0 18px 28px rgba(20,25,45,.14)) drop-shadow(0 2px 4px rgba(20,25,45,.06))}
.face .eyes{transform-box:fill-box;transform-origin:center;animation:blink 5.4s infinite}
.face.still .eyes{animation:none}
@keyframes blink{0%,94%,100%{transform:scaleY(1)}97%{transform:scaleY(.1)}}
.face .float{animation:float 2.8s ease-in-out infinite}
@keyframes float{50%{transform:translateY(-5px)}}
.face g.all{transition:opacity .35s var(--ease)}
h1{margin:14px 0 2px;font:700 34px/1.1 -apple-system,BlinkMacSystemFont,"SF Pro Display","Segoe UI Variable Display","Segoe UI",Roboto,system-ui,sans-serif;letter-spacing:-.03em;text-transform:capitalize}
.modeln{font-size:16px;color:var(--ink2);font-weight:500;display:inline-flex;align-items:center;gap:8px}
.modeln i{width:8px;height:8px;border-radius:50%;background:var(--mood);transition:background .8s}
.said{position:relative;margin:18px auto 0;max-width:420px;padding:14px 18px;background:var(--card);border-radius:22px;box-shadow:var(--lift);font-size:16px;line-height:1.42;color:var(--ink);text-align:left}
.said:before{content:"";position:absolute;top:-6px;left:50%;width:14px;height:14px;margin-left:-7px;background:var(--card);transform:rotate(45deg);border-radius:3px}
.said[hidden]{display:none}
.vitals{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin-top:18px}
.vital{background:var(--card);border-radius:20px;padding:12px 14px;box-shadow:var(--lift);text-align:left}
.vital small{display:block;font-size:12px;color:var(--ink2);font-weight:500}
.vital b{display:block;font-size:17px;font-weight:650;margin-top:2px;letter-spacing:-.02em;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.meter{height:5px;border-radius:5px;background:var(--fill);margin-top:8px;overflow:hidden}
.meter span{display:block;height:100%;width:0;border-radius:5px;background:var(--ink);transition:width .9s var(--ease)}
section{margin-top:30px}
h2{margin:0 4px 12px;font:700 22px/1.2 -apple-system,BlinkMacSystemFont,"SF Pro Display","Segoe UI Variable Display","Segoe UI",Roboto,system-ui,sans-serif;letter-spacing:-.025em;display:flex;align-items:baseline;justify-content:space-between}
h2 span{font-size:14px;font-weight:500;color:var(--ink2);letter-spacing:-.01em}
.card{background:var(--card);border-radius:26px;box-shadow:var(--lift)}
button{font:inherit;color:inherit;border:0;background:none;cursor:pointer;touch-action:manipulation;-webkit-user-select:none;user-select:none}
:focus-visible{outline:2.5px solid var(--blue);outline-offset:3px}
.acts{display:grid;grid-template-columns:repeat(4,1fr);gap:4px;padding:10px}
.act{display:flex;flex-direction:column;align-items:center;gap:7px;padding:10px 2px 8px;border-radius:18px;font-size:12.5px;font-weight:500;color:var(--ink2);transition:transform .45s var(--spring),background .2s}
.act span{width:50px;height:50px;border-radius:16px;display:grid;place-items:center;background:var(--fill);color:var(--ink);transition:background .25s,color .25s,transform .45s var(--spring)}
.act svg{width:24px;height:24px}
.act:active{transform:scale(.94);transition-duration:.12s}
.act.sent span{background:var(--ink);color:#fff;transform:scale(1.06)}
.talk{display:flex;align-items:center;gap:6px;margin-top:12px;padding:6px 6px 6px 18px;border-radius:999px;background:var(--card);box-shadow:var(--lift)}
.talk input{flex:1;min-width:0;border:0;background:none;padding:0;height:44px;font:inherit;font-size:16px;color:var(--ink);outline:none}
.talk input::placeholder,.add input::placeholder{color:var(--ink3)}
.pill{height:44px;padding:0 18px;border-radius:999px;font-weight:600;font-size:15px;background:var(--fill);transition:transform .45s var(--spring),background .2s}
.pill:active{transform:scale(.94);transition-duration:.12s}
.pill.dark{background:var(--ink);color:#fff}
.row{display:flex;align-items:center;justify-content:space-between;gap:14px;padding:16px 18px}
.row b{display:block;font-weight:600;font-size:16px}
.row small{display:block;color:var(--ink2);font-size:14px;margin-top:1px}
.sw{position:relative;width:52px;height:32px;flex:none}
.sw input{position:absolute;inset:0;opacity:0;margin:0;cursor:pointer;z-index:1}
.sw span{position:absolute;inset:0;border-radius:99px;background:#e3e5ec;transition:background .3s var(--ease)}
.sw span:after{content:"";position:absolute;top:2px;left:2px;width:28px;height:28px;border-radius:99px;background:#fff;box-shadow:0 3px 8px rgba(0,0,0,.15),0 1px 1px rgba(0,0,0,.06);transition:transform .5s var(--spring),width .25s var(--ease)}
.sw input:active+span:after{width:34px}
.sw input:checked+span{background:var(--green)}
.sw input:checked+span:after{transform:translateX(20px)}
.sw input:checked:active+span:after{transform:translateX(14px)}
.sw input:focus-visible+span{outline:2.5px solid var(--blue);outline-offset:3px}
.stats{display:grid;grid-template-columns:1fr 1fr;padding:6px}
.stat{padding:14px 14px 12px}
.stat small{display:block;font-size:13px;color:var(--ink2);font-weight:500}
.stat b{display:block;font:700 34px/1.1 -apple-system,BlinkMacSystemFont,"SF Pro Display","Segoe UI Variable Display","Segoe UI",Roboto,system-ui,sans-serif;letter-spacing:-.035em;margin-top:4px}
.stat b span{font-size:17px;font-weight:600;color:var(--ink3);letter-spacing:-.01em;margin-left:2px}
.pips{display:flex;gap:4px;margin-top:10px}
.pips i{flex:1;max-width:22px;height:6px;border-radius:6px;background:var(--fill);transition:background .4s}
.pips i.on{background:var(--blue)}
.pips.w i.on{background:#2fb8ff}
.wtop{display:flex;align-items:flex-start;justify-content:space-between}
.plus{width:36px;height:36px;border-radius:50%;display:grid;place-items:center;background:var(--fill);transition:transform .45s var(--spring),background .2s,color .2s}
.plus svg{width:18px;height:18px}
.plus:active{transform:scale(.9)}
.plus.sent{background:#2fb8ff;color:#fff}
.bond{grid-column:1/-1;margin:4px 8px 6px;padding:14px 6px 8px;border-top:1px solid var(--hair)}
.bond .lv{display:flex;justify-content:space-between;align-items:baseline;font-size:14px;color:var(--ink2);font-weight:500}
.bond .lv b{color:var(--ink);font-size:15px;font-weight:650}
.segs{display:grid;grid-template-columns:repeat(10,1fr);gap:4px;margin-top:10px}
.segs i{height:8px;border-radius:8px;background:var(--fill)}
.segs i.on{background:linear-gradient(90deg,#ff5f8f,#ff9f43)}
.seg{position:relative;display:grid;grid-template-columns:repeat(3,1fr);padding:3px;border-radius:14px;background:#e6e8ee}
.seg .thumb{position:absolute;top:3px;bottom:3px;left:3px;width:calc((100% - 6px)/3);border-radius:11px;background:#fff;box-shadow:0 3px 10px rgba(15,20,40,.12),0 1px 2px rgba(15,20,40,.06);transition:transform .55s var(--spring),scale .3s var(--ease)}
.seg.moving .thumb{scale:1.08 .94}
.seg button{position:relative;z-index:1;height:36px;font-size:14px;font-weight:600;color:var(--ink2);transition:color .25s}
.seg button[aria-selected=true]{color:var(--ink)}
.seg button em{font-style:normal;color:var(--ink3);margin-left:4px;font-weight:500}
.list{list-style:none;margin:12px 0 0;padding:4px 0}
.list li{display:flex;align-items:center;gap:12px;padding:12px 16px 12px 18px;animation:in .45s var(--ease) both}
.list li+li{border-top:1px solid var(--hair)}
.list li p{margin:0;flex:1;overflow-wrap:anywhere;font-size:16px}
.list li small{display:block;color:var(--ink2);font-size:14px;margin-top:1px}
.list li button{width:34px;height:34px;border-radius:50%;display:grid;place-items:center;flex:none;color:var(--ink3);background:var(--fill);transition:transform .45s var(--spring),background .2s,color .2s}
.list li button svg{width:16px;height:16px}
.list li button:active{transform:scale(.88)}
.list li button.ok:active{background:var(--green);color:#fff}
.list .empty{color:var(--ink2);font-size:15px;padding:18px}
@keyframes in{from{opacity:0;transform:translateY(6px)}}
.add{display:flex;gap:8px;margin-top:10px;padding:6px 6px 6px 18px;border-radius:999px;background:var(--card);box-shadow:var(--lift)}
.add input{flex:1;min-width:0;border:0;background:none;height:44px;font:inherit;font-size:16px;color:var(--ink);outline:none;padding:0}
.add input[type=date]{flex:0 0 132px;font-size:15px;color:var(--ink2)}
.add[hidden]{display:none}
details{background:var(--card);border-radius:26px;box-shadow:var(--lift);overflow:hidden}
summary{list-style:none;display:flex;align-items:center;justify-content:space-between;padding:18px;font-weight:600;font-size:17px;cursor:pointer}
summary::-webkit-details-marker{display:none}
summary svg{width:18px;height:18px;color:var(--ink3);transition:transform .45s var(--spring)}
details[open] summary svg{transform:rotate(180deg)}
.form{padding:0 18px 18px}
.f{display:flex;align-items:center;justify-content:space-between;gap:12px;min-height:52px;padding:4px 0;border-top:1px solid var(--hair)}
.f label{font-size:16px;color:var(--ink);flex:1}
.f input,.f select{width:46%;text-align:right;border:0;background:none;font:inherit;font-size:16px;color:var(--ink2);height:44px;outline:none;padding:0;-webkit-appearance:none;appearance:none}
.f input:focus,.f select:focus{color:var(--blue)}
.f input[type=range]{width:55%;accent-color:var(--ink)}
.form .pill{width:100%;margin-top:14px;height:50px;font-size:16px}
.note{text-align:center;font-size:13px;color:var(--ink3);margin:10px 0 0}
.dock{position:fixed;z-index:20;left:12px;right:12px;bottom:calc(14px + env(safe-area-inset-bottom));max-width:516px;margin:0 auto;padding:8px;border-radius:999px;display:flex;gap:8px;overflow:hidden}
.go{flex:1;display:flex;align-items:center;justify-content:center;gap:10px;height:56px;border-radius:999px;background:var(--ink);color:#fff;font-size:17px;font-weight:600;letter-spacing:-.015em;box-shadow:inset 0 1px 0 rgba(255,255,255,.18),0 6px 16px -6px rgba(13,15,20,.45);transition:transform .5s var(--spring),background .4s}
.go svg{width:18px;height:18px}
.go.focus{background:#1d4ed8}.go.wake{background:#f59e0b;color:#1a1200}
.dockbtn{width:56px;height:56px;border-radius:50%;display:grid;place-items:center;background:color-mix(in oklab,#fff 72%,transparent);box-shadow:inset 0 0 0 1px var(--edge);transition:transform .5s var(--spring),color .2s}
.dockbtn svg{width:24px;height:24px}
.dockbtn.heart{color:#ff2d6f}
.go:active,.dockbtn:active{transform:scale(.93);transition-duration:.12s}
.dockbtn.sent{transform:scale(1.12)}
.toast{position:fixed;z-index:30;left:50%;bottom:calc(92px + env(safe-area-inset-bottom));display:flex;align-items:center;gap:8px;padding:11px 18px;border-radius:999px;font-size:15px;font-weight:600;transform:translate(-50%,16px) scale(.9);opacity:0;transition:opacity .25s,transform .55s var(--spring);pointer-events:none;white-space:nowrap;background:rgba(255,255,255,.94);box-shadow:var(--float)}
.toast.show{opacity:1;transform:translate(-50%,0) scale(1)}
.toast i{width:8px;height:8px;border-radius:50%;background:var(--green)}
.offline{display:none;margin-top:16px;padding:14px 18px;border-radius:20px;background:#fff1f0;color:#a1170e;font-size:15px;font-weight:500}
body.off .offline{display:block}
body.off .ctl,body.off .dock{opacity:.5;pointer-events:none;filter:grayscale(.6)}
.rise{animation:rise .8s var(--ease) both}
@keyframes rise{from{opacity:0;transform:translateY(14px) scale(.985)}}
@media (max-width:360px){.vital{padding:10px}.vital b{font-size:15px}.act span{width:44px;height:44px}.stat b{font-size:30px}.go{font-size:16px}}
@media (prefers-reduced-transparency:reduce){.lg{background:var(--glass-solid);backdrop-filter:none;-webkit-backdrop-filter:none}}
@media (prefers-contrast:more){.lg{background:#fff;backdrop-filter:none;-webkit-backdrop-filter:none;box-shadow:inset 0 0 0 1px var(--ink)}}
@media (prefers-reduced-motion:reduce){*,*:before,*:after{animation:none!important;transition-duration:.01s!important}}
</style></head><body>
<svg width="0" height="0" style="position:absolute" aria-hidden="true"><defs>
<symbol id="i-dance" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M9 17.5V6.2a1 1 0 0 1 .8-1l8-1.6a1 1 0 0 1 1.2 1v10.9"/><circle cx="6.5" cy="17.5" r="2.5"/><circle cx="16.5" cy="15.5" r="2.5"/><path d="M9 9.5l10-2"/></symbol>
<symbol id="i-wave" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M18 11V6a2 2 0 0 0-4 0v0M14 10V4a2 2 0 0 0-4 0v2M10 10.5V6a2 2 0 0 0-4 0v8"/><path d="M18 8a2 2 0 1 1 4 0v6a8 8 0 0 1-8 8h-2c-2.8 0-4.5-.86-5.99-2.34l-3.6-3.6a2 2 0 0 1 2.83-2.82L7 15"/></symbol>
<symbol id="i-nod" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><rect x="3.5" y="4.5" width="17" height="15" rx="5"/><path d="M9 10v1.2M15 10v1.2M9.5 15c1.4 1 3.6 1 5 0"/></symbol>
<symbol id="i-look" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M2.1 12.3a1 1 0 0 1 0-.6C3.5 7.9 7.4 5 12 5s8.5 2.9 9.9 6.7a1 1 0 0 1 0 .6C20.5 16.1 16.6 19 12 19s-8.5-2.9-9.9-6.7Z"/><circle cx="12" cy="12" r="3"/></symbol>
<symbol id="i-kick" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="9"/><path d="M12 7.5l3.8 2.8-1.5 4.4H9.7l-1.5-4.4Z"/><path d="M12 3v4.5M20.6 9.3l-4.8 1M18 19l-3.7-4.3M6 19l3.7-4.3M3.4 9.3l4.8 1"/></symbol>
<symbol id="i-jump" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M12 17V4M6.5 9.5 12 4l5.5 5.5"/><path d="M5 20.5h14"/></symbol>
<symbol id="i-sun" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M12 2v2M4.9 4.9l1.4 1.4M20 12h2M19.1 4.9l-1.4 1.4M15.9 12.7a4 4 0 1 0-6.4 2.9"/><path d="M13 22H7a5 5 0 1 1 4.9-6H13a3 3 0 0 1 0 6Z"/></symbol>
<symbol id="i-moon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3a6 6 0 0 0 9 9 9 9 0 1 1-9-9Z"/><path d="M19 3v4M21 5h-4"/></symbol>
<symbol id="i-heart" viewBox="0 0 24 24" fill="currentColor"><path d="M12 20.7c-.3 0-.6-.1-.8-.3C6.8 16.8 2.5 13.2 2.5 8.9 2.5 6 4.7 3.8 7.4 3.8c1.8 0 3.4.9 4.6 2.4 1.2-1.5 2.8-2.4 4.6-2.4 2.7 0 4.9 2.2 4.9 5.1 0 4.3-4.3 7.9-8.7 11.5-.2.2-.5.3-.8.3Z"/></symbol>
<symbol id="i-play" viewBox="0 0 24 24" fill="currentColor"><path d="M7 4.9v14.2a1.2 1.2 0 0 0 1.8 1l11.6-7.1a1.2 1.2 0 0 0 0-2L8.8 3.9A1.2 1.2 0 0 0 7 4.9Z"/></symbol>
<symbol id="i-stop" viewBox="0 0 24 24" fill="currentColor"><rect x="5.5" y="5.5" width="13" height="13" rx="3"/></symbol>
<symbol id="i-wake" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><circle cx="12" cy="12" r="4.2"/><path d="M12 2.5v2M12 19.5v2M2.5 12h2M19.5 12h2M5.3 5.3l1.4 1.4M17.3 17.3l1.4 1.4M5.3 18.7l1.4-1.4M17.3 6.7l1.4-1.4"/></symbol>
<symbol id="i-check" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="m5 12.5 4.5 4.5L19 7.5"/></symbol>
<symbol id="i-x" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M7 7l10 10M17 7 7 17"/></symbol>
<symbol id="i-plus" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><path d="M12 5v14M5 12h14"/></symbol>
<symbol id="i-drop" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linejoin="round"><path d="M12 3.2s6 6.3 6 10.8a6 6 0 0 1-12 0c0-4.5 6-10.8 6-10.8Z"/></symbol>
<symbol id="i-down" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m6 9 6 6 6-6"/></symbol>
<symbol id="i-up" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 19V5M6 11l6-6 6 6"/></symbol>
</defs></svg>
<div class="aura" aria-hidden="true"><i></i><i></i><i></i></div>
<header class="bar lg" id="bar">
<div class="mark"><svg viewBox="0 0 52 26" aria-label="PU" role="img"><path d="M5 23.5V3h7.2a6.4 6.4 0 0 1 0 12.8H5" fill="none" stroke="#0d0f14" stroke-width="5" stroke-linecap="round" stroke-linejoin="round"/><path d="M29 3v11.2a8 8 0 0 0 16 0V3" fill="none" stroke="var(--mood)" stroke-width="5" stroke-linecap="round" style="transition:stroke .8s"/></svg><span class="net"><i></i><span id="net">Connecting</span></span></div>
<div class="clock"><b id="time">--:--</b><span id="wx"></span></div>
</header>
<main>
<div class="offline" role="status">Can't reach PU. Make sure your phone is on the same Wi-Fi. It will reconnect by itself.</div>
<div class="hero rise">
<div class="facewrap"><svg class="face" id="face" viewBox="0 0 240 210" role="img" aria-label="PU's face"></svg></div>
<h1 id="mood">PU</h1>
<div class="modeln"><i></i><span id="mode">Connecting</span></div>
<p class="said" id="saidBox" hidden></p>
<div class="vitals">
<div class="vital"><small>Energy</small><b id="enT">-</b><div class="meter"><span id="en"></span></div></div>
<div class="vital"><small>Happiness</small><b id="hpT">-</b><div class="meter"><span id="hp"></span></div></div>
<div class="vital"><small>Nearby</small><b id="near">-</b><div class="meter"><span id="nr"></span></div></div>
</div></div>
<section class="ctl rise" style="animation-delay:.08s" aria-label="Controls">
<div class="card acts">
<button class="act" onclick="go('dance','Dancing',this)"><span><svg><use href="#i-dance"/></svg></span>Dance</button>
<button class="act" onclick="go('greet','Saying hello',this)"><span><svg><use href="#i-wave"/></svg></span>Greet</button>
<button class="act" onclick="go('nod','Nodding',this)"><span><svg><use href="#i-nod"/></svg></span>Nod</button>
<button class="act" onclick="go('look','Looking around',this)"><span><svg><use href="#i-look"/></svg></span>Look</button>
<button class="act" onclick="go('kick','Kick',this)"><span><svg><use href="#i-kick"/></svg></span>Kick</button>
<button class="act" onclick="go('jump','Jump',this)"><span><svg><use href="#i-jump"/></svg></span>Jump</button>
<button class="act" onclick="go('timeweather','Telling the weather',this)"><span><svg><use href="#i-sun"/></svg></span>Weather</button>
<button class="act" onclick="sleepWake(this)"><span><svg><use href="#i-moon"/></svg></span><em id="sleepTxt" style="font-style:normal">Sleep</em></button>
</div>
<div class="talk"><input id="ask" placeholder="Ask PU anything" enterkeyhint="send" onkeydown="if(event.key==='Enter')txt('ask')" aria-label="Message for PU"><button class="pill" onclick="txt('say')">Say</button><button class="pill dark" onclick="txt('ask')" aria-label="Ask PU" style="width:44px;padding:0;display:grid;place-items:center"><svg style="width:20px;height:20px"><use href="#i-up"/></svg></button></div>
<div class="card" style="margin-top:12px"><label class="row"><span><b>Quiet mode</b><small id="qtxt">Pauses reminders for an hour</small></span><span class="sw"><input type="checkbox" id="quiet" onchange="quiet(this.checked)" aria-label="Quiet mode"><span></span></span></label></div>
</section>
<section class="ctl rise" style="animation-delay:.14s" aria-label="Today">
<h2>Today</h2>
<div class="card stats">
<div class="stat"><small>Focus sessions</small><b id="lf">0<span>/4</span></b><div class="pips" id="pf"></div></div>
<div class="stat"><div class="wtop"><small>Water</small><button class="plus" onclick="water(this)" aria-label="Log a glass of water"><svg><use href="#i-drop"/></svg></button></div><b id="lw" style="margin-top:-8px">0<span>/8</span></b><div class="pips w" id="pw"></div></div>
<div class="stat"><small>Focus streak</small><b id="ls">0<span>days</span></b></div>
<div class="stat"><small>Together</small><b id="ld">1<span>day</span></b></div>
<div class="bond"><div class="lv"><span>Bond level · <span id="bondName"></span></span><b id="lvl">1 of 10</b></div><div class="segs" id="segs"></div></div>
</div></section>
<section class="ctl rise" style="animation-delay:.2s" aria-label="PU Life">
<h2>PU Life</h2>
<div class="seg" id="seg" role="tablist"><i class="thumb" id="thumb"></i>
<button role="tab" aria-selected="true" onclick="tab(0)">To-do<em id="c0"></em></button>
<button role="tab" aria-selected="false" onclick="tab(1)">Coming up<em id="c1"></em></button>
<button role="tab" aria-selected="false" onclick="tab(2)">Memories<em id="c2"></em></button></div>
<ul class="card list" id="list"></ul>
<div class="add" id="add0"><input id="todo" placeholder="Add a task" enterkeyhint="done" onkeydown="if(event.key==='Enter')addItem('todo_add','todo')"><button class="pill dark" onclick="addItem('todo_add','todo')">Add</button></div>
<div class="add" id="add1" hidden><input id="evt" placeholder="Exam, birthday, launch"><input id="evd" type="date" aria-label="Date"><button class="pill dark" onclick="addEvent()">Add</button></div>
<div class="add" id="add2" hidden><input id="fact" placeholder="Teach PU about you" enterkeyhint="done" onkeydown="if(event.key==='Enter')addItem('remember','fact')"><button class="pill dark" onclick="addItem('remember','fact')">Save</button></div>
</section>
<section class="rise" style="animation-delay:.26s">
<details><summary>Settings<svg><use href="#i-down"/></svg></summary>
<div class="form">
<div class="f"><label for="name">Your name</label><input id="name"></div>
<div class="f"><label for="city">City</label><input id="city" placeholder="Lucknow, India"></div>
<div class="f"><label for="wake">Wake up</label><input id="wake" type="time"></div>
<div class="f"><label for="sleep">Bedtime</label><input id="sleep" type="time"></div>
<div class="f"><label for="focus">Focus minutes</label><input id="focus" type="number" inputmode="numeric"></div>
<div class="f"><label for="brk">Break minutes</label><input id="brk" type="number" inputmode="numeric"></div>
<div class="f"><label for="water">Water reminder, min</label><input id="water" type="number" inputmode="numeric"></div>
<div class="f"><label for="stretch">Stretch reminder, min</label><input id="stretch" type="number" inputmode="numeric"></div>
<div class="f"><label for="eyes">Eye break, min</label><input id="eyes" type="number" inputmode="numeric"></div>
<div class="f"><label for="nap">Nap when alone, min</label><input id="nap" type="number" inputmode="numeric"></div>
<div class="f"><label for="vol">Volume</label><input id="vol" type="range" min="0" max="100"></div>
<div class="f"><label for="voice">Voice</label><select id="voice"><option>Puck</option><option>Zephyr</option><option>Kore</option><option>Leda</option><option>Aoede</option><option>Fenrir</option><option>Charon</option><option>Orus</option></select></div>
<div class="f"><label for="chatty">Chatty</label><select id="chatty"><option value="1">On</option><option value="0">Off</option></select></div>
<div class="f"><label for="walk">Walking</label><select id="walk"><option value="0">Off, desk safe</option><option value="1">On</option></select></div>
<button class="pill dark" onclick="save(this)">Save settings</button>
<p class="note">Wi-Fi and API key are set in config.h</p>
</div></details></section>
</main>
<nav class="dock lg" id="dock" aria-label="Main controls">
<button class="go" id="main" onclick="mainAct()"><svg><use href="#i-play"/></svg><span id="mainTxt">Start focus</span></button>
<button class="dockbtn heart" onclick="go('pet','PU loves that',this)" aria-label="Pet PU"><svg><use href="#i-heart"/></svg></button>
</nav>
<div class="toast" id="toast" role="status" aria-live="polite"><i></i><span id="toastT"></span></div>
<script>
const $=i=>document.getElementById(i);
const C={neutral:'#ff7a1a',happy:'#f5a300',excited:'#ea3bbd',love:'#ff2d6f',curious:'#00a3e8',sad:'#4c6fff',sleepy:'#c9782f',surprised:'#14b8a6',bored:'#8b5cf6'};
let S=null,L={facts:[],todos:[],events:[]},cfgDone=false,faceKey='',tabI=0,endAt=0,tt;
function esc(t){const d=document.createElement('div');d.textContent=t;return d.innerHTML}
const LENS='#151823',SKIN='#ffffff';
function eye(x,m,col){
const y=96;let s=`<circle cx="${x}" cy="${y}" r="30" fill="${LENS}"/><circle cx="${x}" cy="${y}" r="30" fill="none" stroke="#e4e7ef" stroke-width="5"/>`;
if(m.e==='arc')return s+`<path d="M${x-14} ${y+6}Q${x} ${y-13} ${x+14} ${y+6}" fill="none" stroke="${col}" stroke-width="6" stroke-linecap="round"/>`;
if(m.e==='line')return s+`<path d="M${x-14} ${y}Q${x} ${y+9} ${x+14} ${y}" fill="none" stroke="${col}" stroke-width="5" stroke-linecap="round"/>`;
if(m.e==='heart')return s+`<path transform="translate(${x-13} ${y-12}) scale(1.08)" d="M12 22s-11-6.4-11-13.6A6 6 0 0 1 12 5a6 6 0 0 1 11 3.4C23 15.6 12 22 12 22Z" fill="${col}"/>`;
const px=x+(m.px||0),py=y+(m.py||0);
s+=`<circle cx="${px}" cy="${py}" r="${m.i||18}" fill="${col}" opacity=".22"/><circle cx="${px}" cy="${py}" r="${m.p||11}" fill="${col}"/><circle cx="${px-4}" cy="${py-5}" r="3.4" fill="#fff"/>`;
if(m.lid==='half')s+=`<path d="M${x-31} ${y-1}H${x+31}A31 31 0 0 0 ${x-31} ${y-1}Z" fill="${SKIN}"/>`;
if(m.lid==='sad')s+=`<path d="M${x-31} ${y-3}L${x+31} ${y-18}A31 31 0 0 0 ${x-31} ${y-3}Z" fill="${SKIN}" transform="${x<120?'':`scale(-1 1) translate(-${2*x} 0)`}"/>`;
return s}
const F={
neutral:{p:11,m:'M102 158Q120 165 138 158'},
happy:{e:'arc',m:'M98 152Q120 175 142 152',b:1},
excited:{p:14,i:21,m:'M98 150Q120 182 142 150Z',f:1,b:1,x:'<path class="float" d="M206 38l4 9 9 4-9 4-4 9-4-9-9-4 9-4z" fill="C"/>'},
love:{e:'heart',m:'M102 154Q120 168 138 154',b:1},
curious:{p:10,px:7,py:-7,m:'M108 160Q120 155 132 160',x:'<text class="float" x="200" y="54" font-size="34" font-weight="700" font-family="-apple-system,system-ui,sans-serif" fill="C">?</text>'},
sad:{p:9,py:7,lid:'sad',m:'M103 165Q120 151 137 165'},
sleepy:{e:'line',m:'M111 160Q120 164 129 160',x:'<g class="float" fill="C" font-weight="700" font-family="-apple-system,system-ui,sans-serif"><text x="192" y="56" font-size="22">z</text><text x="208" y="36" font-size="15">z</text></g>'},
surprised:{p:7,i:22,m:'M120 148m-8 0a8 11 0 1 0 16 0a8 11 0 1 0-16 0',f:1,x:'<text class="float" x="204" y="54" font-size="34" font-weight="800" font-family="-apple-system,system-ui,sans-serif" fill="C">!</text>'},
bored:{p:9,lid:'half',m:'M105 160L135 160'}};
function face(md,sleeping,col){
const m=sleeping?F.sleepy:(F[md]||F.neutral);
let s=`<g class="all"><rect x="46" y="18" width="10" height="18" rx="5" fill="#d9dce6"/><rect x="184" y="18" width="10" height="18" rx="5" fill="#d9dce6"/>`;
s+=`<rect x="22" y="30" width="196" height="168" rx="50" fill="${SKIN}"/><rect x="22.5" y="30.5" width="195" height="167" rx="49.5" fill="none" stroke="#e6e8ef"/>`;
s+=`<rect x="30" y="38" width="180" height="40" rx="20" fill="url(#gl)" opacity=".7"/>`;
s+=`<defs><linearGradient id="gl" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#f4f6fb"/><stop offset="1" stop-color="#fff" stop-opacity="0"/></linearGradient></defs>`;
s+=`<g class="eyes">${eye(85,m,col)}${eye(155,m,col)}</g>`;
if(m.b)s+=`<ellipse cx="60" cy="140" rx="13" ry="6.5" fill="${col}" opacity=".28"/><ellipse cx="180" cy="140" rx="13" ry="6.5" fill="${col}" opacity=".28"/>`;
s+=`<path d="${m.m}" ${m.f?'fill="#151823"':'fill="none"'} stroke="#151823" stroke-width="5" stroke-linecap="round" stroke-linejoin="round"/>`;
if(m.x)s+=m.x.replace(/"C"/g,`"${col}"`);
return s+'</g>'}
function setMood(md,mode){
const sleeping=mode==='sleeping'||mode==='napping',col=C[md]||C.neutral,k=md+(sleeping?'z':'');
document.documentElement.style.setProperty('--mood',col);
if(k===faceKey)return;faceKey=k;const f=$('face'),g=f.querySelector('g.all');
const put=()=>{f.innerHTML=face(md,sleeping,col);f.classList.toggle('still',sleeping||md==='happy'||md==='love');const n=f.querySelector('g.all');n.style.opacity=0;requestAnimationFrame(()=>requestAnimationFrame(()=>n.style.opacity=1))};
if(g){g.style.opacity=0;setTimeout(put,220)}else put()}
function mmss(s){s=Math.max(0,Math.round(s));return Math.floor(s/60)+':'+String(s%60).padStart(2,'0')}
const cap=t=>t.charAt(0).toUpperCase()+t.slice(1);
function tick(){if(!S)return;const left=endAt?(endAt-Date.now())/1000:0,m=S.mode;
let t=cap(m);if((m==='focus'||m==='break')&&endAt)t+=' · '+mmss(left)+' left';$('mode').textContent=t;
const b=$('main'),mt=$('mainTxt'),mi=b.querySelector('use');b.className='go';
if(m==='focus'){mt.textContent='Stop focus · '+mmss(left);mi.setAttribute('href','#i-stop');b.classList.add('focus')}
else if(m==='break'){mt.textContent='End break · '+mmss(left);mi.setAttribute('href','#i-stop')}
else if(m==='sleeping'||m==='napping'){mt.textContent='Wake PU';mi.setAttribute('href','#i-wake');b.classList.add('wake')}
else{mt.textContent='Start focus · '+(S.cfg?S.cfg.focus:25)+' min';mi.setAttribute('href','#i-play')}}
function render(){
const s=S;setMood(s.mood,s.mode);
$('mood').textContent=s.mood;$('en').style.width=s.energy+'%';$('hp').style.width=s.happy+'%';$('enT').textContent=s.energy+'%';$('hpT').textContent=s.happy+'%';
$('near').textContent=s.present?s.dist+' cm':'Nobody';$('nr').style.width=s.present?Math.max(8,100-Math.min(100,s.dist))+'%':'0%';
const tm=(s.time||'').split(' ');$('time').textContent=tm[0]||'--:--';
const w=(s.weather||'').match(/(-?\d+) degrees and ([a-z ]+)/);$('wx').textContent=w?w[1]+'° '+cap(w[2]):'';
$('net').textContent=s.body&&s.ai?'Online':!s.body?'Body offline':'AI offline';
$('saidBox').textContent=s.said?'“'+s.said+'”':'';$('saidBox').hidden=!s.said;
const sec=s.mode==='focus'?s.focusSec:s.mode==='break'?s.breakSec:0;endAt=sec?Date.now()+sec*1000:0;
$('sleepTxt').textContent=(s.mode==='sleeping'||s.mode==='napping')?'Wake':'Sleep';
$('quiet').checked=!!s.quiet;
if(!cfgDone&&s.cfg){cfgDone=true;const c=s.cfg;for(const k of['name','wake','sleep','water','stretch','eyes','nap','focus','brk','vol','voice','city','chatty','walk'])$(k).value=c[k]}
tick()}
async function poll(){try{const r=await fetch('/api/state',{cache:'no-store'});if(!r.ok)throw 0;S=await r.json();document.body.classList.remove('off');render()}catch(e){document.body.classList.add('off');$('net').textContent='Offline'}}
function pips(id,n,g){let h='';for(let i=0;i<Math.max(g,n);i++)h+=`<i class="${i<n?'on':''}"></i>`;$(id).innerHTML=h}
function renderLife(){const l=L;
$('lf').innerHTML=l.focus+'<span>/'+l.fgoal+'</span>';$('lw').innerHTML=l.water+'<span>/'+l.wgoal+'</span>';pips('pf',l.focus,l.fgoal);pips('pw',l.water,l.wgoal);
$('ls').innerHTML=l.streak+'<span>'+(l.streak===1?'day':'days')+'</span>';$('ld').innerHTML=l.days+'<span>'+(l.days===1?'day':'days')+'</span>';
$('lvl').textContent=l.level+' of 10';$('bondName').textContent=cap(l.levelName||'');let g='';for(let i=0;i<10;i++)g+=`<i class="${i<l.level?'on':''}"></i>`;$('segs').innerHTML=g;
$('c0').textContent=l.todos.length||'';$('c1').textContent=l.events.length||'';$('c2').textContent=l.facts.length||'';
if(typeof l.quiet==='boolean')$('quiet').checked=l.quiet;renderList()}
let lastList='';
function renderList(){const a=[L.todos,L.events,L.facts][tabI],op=['todo_done','event_remove','forget'][tabI];
const none=['All clear. Add a task, or just tell PU.','No dates yet. Tell PU about an exam, birthday or launch.','PU is still getting to know you. Tell it something.'][tabI];
const h=!a.length?`<li class="empty">${none}</li>`:a.map((t,i)=>{let main=t,sub='';if(tabI===1){const p=t.split(' · ');main=p[0];sub=p.slice(1).join(' · ')}
return `<li style="animation-delay:${i*40}ms"><p>${esc(main)}${sub?`<small>${esc(sub)}</small>`:''}</p><button class="${tabI===0?'ok':''}" onclick="lx('${op}',${i})" aria-label="${tabI===0?'Mark done':'Remove'}"><svg><use href="#i-${tabI===0?'check':'x'}"/></svg></button></li>`}).join('');
if(h!==lastList){lastList=h;$('list').innerHTML=h}}
async function life(){try{const r=await fetch('/api/life',{cache:'no-store'});if(r.ok){L=await r.json();renderLife()}}catch(e){}}
function tab(i){if(i!==tabI){const s=$('seg');s.classList.add('moving');setTimeout(()=>s.classList.remove('moving'),260)}tabI=i;$('thumb').style.transform='translateX('+(i*100)+'%)';
document.querySelectorAll('[role=tab]').forEach((b,k)=>b.setAttribute('aria-selected',k===i));for(let k=0;k<3;k++)$('add'+k).hidden=k!==i;lastList='';renderList()}
function toast(t){$('toastT').textContent=t;const e=$('toast');e.classList.add('show');clearTimeout(tt);tt=setTimeout(()=>e.classList.remove('show'),1700)}
function flash(el){if(!el)return;el.classList.add('sent');setTimeout(()=>el.classList.remove('sent'),650);if(navigator.vibrate)navigator.vibrate(8)}
function go(a,label,el){flash(el);fetch('/api/do?a='+a).then(()=>{toast(label);setTimeout(poll,400)}).catch(()=>toast('PU is offline'))}
function mainAct(){const m=S?S.mode:'awake';if(m==='focus'||m==='break')go('stopfocus','Focus stopped',$('main'));else if(m==='sleeping'||m==='napping')go('wake','Waking up',$('main'));else go('focus','Focus started',$('main'))}
function sleepWake(el){const z=S&&(S.mode==='sleeping'||S.mode==='napping');go(z?'wake':'sleep',z?'Waking up':'Good night, PU',el)}
function txt(a){const t=$('ask').value.trim();if(!t){$('ask').focus();return}fetch('/api/do?a='+a+'&t='+encodeURIComponent(t)).then(()=>toast(a==='ask'?'PU is thinking':'PU will say it')).catch(()=>toast('PU is offline'));$('ask').value=''}
function lx(op,i){fetch('/api/life/do?op='+op+'&i='+i).then(()=>{toast(op==='todo_done'?'Done':'Removed');life()})}
function addItem(op,id){const t=$(id).value.trim();if(!t){$(id).focus();return}fetch('/api/life/do?op='+op+'&t='+encodeURIComponent(t)).then(r=>{toast(r.ok?(op==='remember'?'PU will remember':'Added'):'List is full');life()});$(id).value=''}
function addEvent(){const t=$('evt').value.trim(),d=$('evd').value;if(!t||!d){toast('Add a name and a date');return}fetch('/api/life/do?op=event_add&t='+encodeURIComponent(t)+'&d='+d).then(r=>{toast(r.ok?'Added':'Pick today or a later date');life()});$('evt').value=''}
function water(el){flash(el);fetch('/api/do?a=water').then(()=>{toast('Glass of water logged');life()})}
function quiet(on){$('qtxt').textContent=on?'Quiet for the next hour':'Pauses reminders for an hour';fetch('/api/life/do?op=quiet&i='+(on?60:0)).then(()=>toast(on?'Quiet mode on':'Quiet mode off'))}
function save(el){flash(el);const q=['name','wake','sleep','water','stretch','eyes','nap','focus','brk','vol','voice','city','chatty','walk'].map(k=>k+'='+encodeURIComponent($(k).value)).join('&');fetch('/api/set?'+q).then(()=>{toast('Settings saved');cfgDone=false;poll()}).catch(()=>toast('PU is offline'))}
for(const id of['bar','dock']){const el=$(id);const mv=e=>{const r=el.getBoundingClientRect();el.style.setProperty('--x',(e.clientX-r.left)+'px');el.style.setProperty('--y',(e.clientY-r.top)+'px')};
el.addEventListener('pointerdown',e=>{mv(e);el.classList.add('touch')});el.addEventListener('pointermove',mv);for(const ev of['pointerup','pointerleave','pointercancel'])el.addEventListener(ev,()=>el.classList.remove('touch'))}
setMood('happy','awake');poll();life();setInterval(poll,2000);setInterval(life,5000);setInterval(tick,1000);
</script></body></html>)HTML";

  inline void state() {
    JsonDocument d;
    d["mood"] = Brain::MOOD_NAMES[Brain::mood()];
    d["mode"] = Brain::nap ? "napping" : Brain::MODE_NAMES[Brain::mode];
    d["energy"] = (int)Brain::energy;
    d["happy"] = (int)Brain::happy;
    d["bored"] = (int)Brain::bored;
    d["present"] = Brain::present;
    d["dist"] = Body::dist;
    d["body"] = Body::online();
    d["ai"] = Cloud::canTalk();
    d["time"] = Cloud::timeText();
    d["weather"] = Cloud::weatherText();
    d["said"] = Brain::lastSaid;
    d["mic"] = (int)Mic::level;
    if (HAS_BATTERY_SENSE) d["bat"] = String(Brain::batV, 2);
    if (Brain::mode == Brain::M_FOCUS) {
      d["focusLeft"] = (Brain::focusEnd - millis() + 59999) / 60000;
      d["focusSec"] = max(0, (int)((int32_t)(Brain::focusEnd - millis()) / 1000));
    }
    if (Brain::mode == Brain::M_BREAK) d["breakSec"] = max(0, (int)((int32_t)(Brain::breakEnd - millis()) / 1000));
    d["quiet"] = Brain::isQuiet();
    JsonObject c = d["cfg"].to<JsonObject>();
    PuSettings& s = Settings::s;
    c["name"] = s.name;
    c["wake"] = Settings::hm(s.wakeH, s.wakeM);
    c["sleep"] = Settings::hm(s.sleepH, s.sleepM);
    c["water"] = s.waterMin;
    c["stretch"] = s.stretchMin;
    c["eyes"] = s.eyesMin;
    c["nap"] = s.napMin;
    c["focus"] = s.focusMin;
    c["brk"] = s.breakMin;
    c["vol"] = s.volume;
    c["voice"] = s.voice;
    c["city"] = s.city;
    c["chatty"] = s.chatty;
    c["walk"] = s.allowWalk;
    String out;
    serializeJson(d, out);
    server.send(200, "application/json", out);
  }

  inline void act() {
    String a = server.arg("a");
    String t = server.arg("t");
    Brain::touched();
    if (a == "focus") Brain::startFocus();
    else if (a == "stopfocus") Brain::stopFocus();
    else if (a == "timeweather") Brain::tellTimeWeather();
    else if (a == "greet") { Brain::wakeUp(true); Brain::gGreet(); Audio::play(SND_HELLO); }
    else if (a == "dance") Brain::startDance(12);
    else if (a == "nod") Brain::gNod();
    else if (a == "look") Brain::gLookAround();
    else if (a == "kick") { Body::act(5); Brain::busyUntil = millis() + 3000; }
    else if (a == "jump") { Body::act(3); Brain::busyUntil = millis() + 3000; }
    else if (a == "sleep") Brain::goSleep(!Brain::isNight());
    else if (a == "wake") Brain::wakeUp();
    else if (a == "pet") Brain::petted();
    else if (a == "water") { Life::water(); Audio::play(SND_SUCCESS); }
    else if (a == "ask" && t.length()) Brain::askText(t);
    else if (a == "say" && t.length()) Brain::speak(t, Brain::MD_HAPPY, SND_BABBLE);
    else if (a == "sound") {
      for (int i = 0; i < SND_COUNT; i++) if (t == SOUND_NAMES[i]) Audio::play(i);
    }
    server.send(200, "text/plain", "ok");
  }

  inline void life() {
    JsonDocument d;
    JsonArray f = d["facts"].to<JsonArray>();
    for (int i = 0; i < Life::nFacts; i++) f.add(Life::facts[i]);
    JsonArray t = d["todos"].to<JsonArray>();
    for (int i = 0; i < Life::nTodos; i++) t.add(Life::todos[i]);
    JsonArray e = d["events"].to<JsonArray>();
    for (int i = 0; i < Life::nEvents; i++) e.add(Life::eventShort(i));
    d["focus"] = Life::today.focusN;
    d["fgoal"] = Life::focusGoal;
    d["water"] = Life::today.water;
    d["wgoal"] = Life::waterGoal;
    d["streak"] = Life::currentStreak();
    d["days"] = Life::daysTogether();
    d["level"] = Life::level();
    d["levelName"] = Life::levelName();
    d["quiet"] = Brain::isQuiet();
    String out;
    serializeJson(d, out);
    server.send(200, "application/json", out);
  }

  inline void lifeDo() {
    String op = server.arg("op"), t = server.arg("t");
    int i = server.hasArg("i") ? server.arg("i").toInt() : -1;
    bool ok = false;
    if (op == "todo_add") ok = Life::todoAdd(t);
    else if (op == "todo_done") ok = Life::todoDone("", i + 1).length() > 0;
    else if (op == "remember") ok = Life::remember(t);
    else if (op == "forget") ok = Life::forgetAt(i);
    else if (op == "event_add") ok = Life::eventAdd(t, server.arg("d"));
    else if (op == "event_remove") ok = Life::eventRemoveAt(i);
    else if (op == "quiet") { Brain::quietUntil = i > 0 ? millis() + (uint32_t)constrain(i, 5, 720) * 60000UL : 0; ok = true; }
    if (ok) Audio::play(SND_SUCCESS);
    server.send(ok ? 200 : 400, "text/plain", ok ? "ok" : "no");
  }

  inline void set() {
    PuSettings& s = Settings::s;
    if (server.hasArg("name") && server.arg("name").length()) s.name = server.arg("name");
    if (server.hasArg("wake")) Settings::parseHM(server.arg("wake"), s.wakeH, s.wakeM);
    if (server.hasArg("sleep")) Settings::parseHM(server.arg("sleep"), s.sleepH, s.sleepM);
    if (server.hasArg("water")) s.waterMin = constrain(server.arg("water").toInt(), 0, 600);
    if (server.hasArg("stretch")) s.stretchMin = constrain(server.arg("stretch").toInt(), 0, 600);
    if (server.hasArg("eyes")) s.eyesMin = constrain(server.arg("eyes").toInt(), 0, 600);
    if (server.hasArg("nap")) s.napMin = constrain(server.arg("nap").toInt(), 5, 600);
    if (server.hasArg("focus")) s.focusMin = constrain(server.arg("focus").toInt(), 1, 180);
    if (server.hasArg("brk")) s.breakMin = constrain(server.arg("brk").toInt(), 1, 60);
    if (server.hasArg("vol")) s.volume = constrain(server.arg("vol").toInt(), 0, 100);
    if (server.hasArg("voice") && server.arg("voice").length()) s.voice = server.arg("voice");
    if (server.hasArg("city") && server.arg("city").length() && server.arg("city") != s.city) {
      s.city = server.arg("city");
      Cloud::findCity(s.city, true);
    }
    if (server.hasArg("chatty")) s.chatty = server.arg("chatty").toInt() ? 1 : 0;
    if (server.hasArg("walk")) s.allowWalk = server.arg("walk").toInt() ? 1 : 0;
    Settings::changed();
    Audio::volume = s.volume;
    Audio::play(SND_SUCCESS);
    server.send(200, "text/plain", "saved");
  }

  inline void begin() {
    server.on("/", []() { server.send(200, "text/html", PAGE); });
    server.on("/api/state", state);
    server.on("/api/do", act);
    server.on("/api/set", set);
    server.on("/api/life", life);
    server.on("/api/life/do", lifeDo);
    server.begin();
  }

  inline void loop() { server.handleClient(); }
}
