#pragma once
#include <WebServer.h>
#include "assets.h"

namespace Web {
  inline WebServer server(80);

  inline const char PAGE[] = R"HTML(<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name="theme-color" content="#f3f4f6">
<title>PU</title><style>
@font-face{font-family:T;src:url(/text.woff2?v=2) format("woff2");font-weight:400 800;font-display:swap}
@font-face{font-family:N;src:url(/num.woff2?v=2) format("woff2");font-weight:400 600;font-display:swap}
:root{--bg:#f1f2f4;--card:#fff;--ink:#0c0d10;--ink2:#62676f;--ink3:#757b84;--hair:#e7e9ec;--fill:#f3f4f6;--green:#2fb457;--red:#d92d20;--ease:cubic-bezier(.2,.8,.2,1)}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html{background:var(--bg);color-scheme:light}
body{margin:0;color:var(--ink);font:400 16px/1.45 T,system-ui,sans-serif;-webkit-font-smoothing:antialiased;background:linear-gradient(#f8f9fa,#e9ebee 420px,var(--bg) 640px);min-height:100vh;overflow-x:hidden}
svg{display:block;flex:none;width:1em;height:1em}
input,select{caret-color:var(--ink)}
main{max-width:540px;margin:0 auto;padding:calc(12px + env(safe-area-inset-top)) 16px calc(124px + env(safe-area-inset-bottom))}
.top{display:flex;align-items:center;justify-content:space-between;margin:0 6px;font-size:15px;color:var(--ink2)}
.net{display:flex;align-items:center;gap:8px;color:var(--ink)}
.net i{width:7px;height:7px;border-radius:50%;background:var(--green)}
body.warn .net i{background:#f08c00}
body.off .net i{background:var(--red)}
.pu{position:relative;width:236px;margin:14px auto 12px}
.pu img{display:block;width:100%;height:auto}
.pu .shut{position:absolute;inset:0;opacity:0;animation:blink 5.6s infinite}
.pu.asleep .shut{opacity:1;animation:none}
@keyframes blink{0%,95.4%,98.6%,100%{opacity:0}96.2%,97.8%{opacity:1}}
.screen{display:flex;align-items:center;justify-content:space-between;gap:16px;padding:18px 26px;border-radius:26px;background:var(--ink);color:#fff}
h1{margin:0;font-size:25px;font-weight:600;line-height:1.2;letter-spacing:-.02em;text-transform:capitalize}
.screen span{font-size:15px;color:#a9aeb8}
.screen b{font:400 60px/1 N,T,sans-serif;letter-spacing:-.01em}
.said{margin:12px 0 0;padding:18px 22px;border-radius:26px;background:var(--card);font-size:17px;line-height:1.45}
.said[hidden]{display:none}
.card{background:var(--card);border-radius:26px}
.vitals{display:grid;grid-template-columns:repeat(3,1fr);margin-top:12px;padding:20px 6px}
.vital{padding:0 16px}
.vital+.vital{border-left:1px solid var(--hair)}
.vital svg{font-size:26px}
.num{display:block;font:500 33px/1 N,T,sans-serif;white-space:nowrap}
.num i{margin-left:3px;font-size:16px;font-weight:400;font-style:normal;color:var(--ink2)}
.vital .num{margin-top:14px}
small{display:block;font-size:14px;color:var(--ink2)}
.vital small{margin-top:5px}
.meter{height:2px;margin-top:14px;background:var(--hair)}
.meter span{display:block;width:0;height:100%;background:var(--ink);transition:width .9s var(--ease)}
section{margin-top:34px}
.first{margin-top:12px}
h2{margin:0 6px 14px;font-size:23px;font-weight:600;line-height:1.2;letter-spacing:-.02em}
button{font:inherit;color:inherit;border:0;background:none;cursor:pointer;touch-action:manipulation;-webkit-user-select:none;user-select:none}
:focus-visible{outline:2px solid #2b45f0;outline-offset:3px}
.acts{display:grid;grid-template-columns:repeat(4,1fr);gap:18px 4px;padding:22px 10px}
.act{display:grid;justify-items:center;gap:9px;padding:0;font-size:14px;color:var(--ink2);transition:transform .2s var(--ease)}
.act:active,.pill:active,.go:active,.pet:active{transform:scale(.96)}
.tile{display:grid;place-items:center;width:58px;height:58px;border-radius:50%;background:var(--fill);color:var(--ink);font-size:29px;transition:background .2s,color .2s}
.act.sent .tile{background:var(--ink);color:#fff}
.act em{font-style:normal}
.talk,.add{display:flex;align-items:center;gap:4px;margin-top:12px;padding:6px 6px 6px 22px;border-radius:29px;background:var(--card)}
.talk input,.add input{flex:1;min-width:0;height:46px;padding:0;border:0;background:none;color:var(--ink);font:400 17px T,system-ui,sans-serif;outline:0}
.talk:focus-within,.add:focus-within{box-shadow:inset 0 0 0 1px var(--ink)}
::placeholder{color:var(--ink3);opacity:1}
.pill{height:46px;padding:0 18px;border-radius:23px;font-size:16px;font-weight:600;transition:transform .2s var(--ease)}
.pill.dark{background:var(--ink);color:#fff}
.round{display:grid;place-items:center;width:46px;padding:0;font-size:22px}
.row{display:flex;align-items:center;gap:16px;margin-top:12px;padding:17px 22px}
.row>svg,summary>svg:first-child{font-size:28px}
.row>span:nth-child(2){flex:1}
.row b{display:block;font-size:17px;font-weight:600}
.sw{position:relative;flex:none;width:52px;height:32px}
.sw input{position:absolute;inset:0;z-index:1;width:100%;height:100%;margin:0;opacity:0;cursor:pointer}
.sw span{position:absolute;inset:0;border-radius:16px;background:#dcdfe3;transition:background .25s}
.sw span:after{content:"";position:absolute;top:2px;left:2px;width:28px;height:28px;border-radius:50%;background:#fff;box-shadow:0 1px 3px rgba(12,13,16,.18);transition:transform .25s var(--ease)}
.sw input:checked+span{background:var(--ink)}
.sw input:checked+span:after{transform:translateX(20px)}
.sw input:focus-visible+span{outline:2px solid #2b45f0;outline-offset:3px}
.stats{display:grid;grid-template-columns:1fr 1fr;padding:8px}
.stat{position:relative;padding:16px 14px}
.stat>svg{font-size:28px;margin-bottom:16px}
.stat .num{font-size:44px;font-weight:400}
.stat .num i{font-size:19px}
.stat small{margin-top:6px}
.pips{display:flex;gap:4px;margin-top:14px}
.pips i{flex:1;height:2px;background:var(--hair)}
.pips i.on{background:var(--ink)}
.plus{position:absolute;top:13px;right:12px;display:grid;place-items:center;width:46px;height:34px;border:1px solid #cfd3d8;border-radius:17px;font:500 16px/1 N,T,sans-serif;transition:background .2s,color .2s}
.plus.sent{background:var(--ink);color:#fff}
.bond{grid-column:1/-1;margin:4px 14px 14px;padding-top:18px;border-top:1px solid var(--hair)}
.lv{display:flex;justify-content:space-between;align-items:baseline;font-weight:600}
.lv b{font:500 17px N,T,sans-serif}
.segs{display:grid;grid-template-columns:repeat(10,1fr);gap:4px;margin-top:14px}
.segs i{height:4px;border-radius:2px;background:var(--hair)}
.segs i.on{background:var(--ink)}
.seg{position:relative;display:grid;grid-template-columns:repeat(3,1fr);padding:3px;border-radius:23px;background:#e3e5e8}
.thumb{position:absolute;top:3px;bottom:3px;left:3px;width:calc((100% - 6px)/3);border-radius:20px;background:#fff;box-shadow:0 1px 3px rgba(12,13,16,.1);transition:transform .3s var(--ease)}
.seg button{position:relative;height:40px;font-size:15px;color:var(--ink2)}
.seg button[aria-selected=true]{color:var(--ink);font-weight:600}
.seg em{margin-left:5px;font:400 15px N,T,sans-serif;color:var(--ink3)}
.list{list-style:none;margin:12px 0 0;padding:4px 0}
.list li{display:flex;align-items:center;gap:12px;margin:0 22px;padding:14px 0;animation:in .35s var(--ease) both}
.list li+li{border-top:1px solid var(--hair)}
.list p{flex:1;margin:0;font-size:17px;overflow-wrap:anywhere}
.list li button{flex:none;display:grid;place-items:center;width:34px;height:34px;border:1px solid #cfd3d8;border-radius:50%;font-size:18px;transition:background .15s,color .15s}
.list li button:active{background:var(--ink);color:#fff}
.list .empty{padding:18px 0;color:var(--ink2)}
@keyframes in{from{opacity:0}}
.add input[type=date]{flex:0 0 126px;font-size:15px;color:var(--ink2)}
.add[hidden]{display:none}
summary{list-style:none;display:flex;align-items:center;gap:16px;padding:19px 22px;font-size:17px;font-weight:600;cursor:pointer}
summary::-webkit-details-marker{display:none}
summary span{flex:1}
summary>svg:last-child{font-size:20px;transition:transform .25s var(--ease)}
details[open] summary>svg:last-child{transform:rotate(180deg)}
.form{padding:0 22px 22px}
.f{display:flex;align-items:center;justify-content:space-between;gap:12px;min-height:56px;border-top:1px solid var(--hair)}
.f label{flex:1;color:var(--ink2)}
.f input,.f select{width:46%;height:46px;padding:0;border:0;background:none;color:var(--ink);font:400 16px T,system-ui,sans-serif;text-align:right;outline:0;-webkit-appearance:none;appearance:none}
.f input:focus-visible,.f select:focus-visible{outline:2px solid #2b45f0;border-radius:6px}
.f input[type=range]{width:50%;-webkit-appearance:none;appearance:none}
.f input[type=range]::-webkit-slider-runnable-track{height:2px;background:#cfd3d8}
.f input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:26px;height:26px;margin-top:-12px;border-radius:50%;background:#fff;border:1px solid #cfd3d8;box-shadow:0 2px 5px rgba(12,13,16,.16)}
.form .pill{width:100%;height:56px;margin-top:16px;border-radius:28px;font-size:17px}
.note{margin:14px 0 0;text-align:center;font-size:14px;color:var(--ink2)}
.dock{position:fixed;z-index:20;left:0;right:0;bottom:0;padding:24px 16px calc(16px + env(safe-area-inset-bottom));background:linear-gradient(rgba(241,242,244,0),var(--bg) 40%)}
.dock>div{display:flex;gap:10px;max-width:508px;margin:0 auto}
.go{flex:1;display:flex;align-items:center;justify-content:center;gap:9px;height:58px;border-radius:29px;background:var(--ink);color:#fff;font-size:17px;font-weight:600;transition:transform .2s var(--ease)}
.go svg{font-size:23px}
.pet{display:grid;place-items:center;width:58px;height:58px;border-radius:50%;background:#fff;box-shadow:0 1px 4px rgba(12,13,16,.1);font-size:28px;transition:transform .2s var(--ease)}
.toast{position:fixed;z-index:30;left:50%;bottom:calc(98px + env(safe-area-inset-bottom));padding:12px 22px;border-radius:24px;background:#fff;color:var(--ink);box-shadow:0 6px 24px rgba(12,13,16,.16);white-space:nowrap;transform:translate(-50%,10px);opacity:0;transition:opacity .2s,transform .3s var(--ease);pointer-events:none}
.toast.show{opacity:1;transform:translate(-50%,0)}
.offline{display:none;margin:0 6px 14px;padding-left:14px;border-left:2px solid var(--red);color:#a3211a;font-size:15px}
body.off .offline{display:block}
body.off .ctl,body.off .dock{opacity:.45;pointer-events:none}
@media (max-width:360px){.vital{padding:0 10px}.num{font-size:28px}.stat .num{font-size:38px}.tile{width:52px;height:52px;font-size:26px}}
@media (prefers-reduced-motion:reduce){*,*:before,*:after{animation:none!important;transition-duration:.01s!important}}
</style></head><body>
<svg width="0" height="0" style="position:absolute" aria-hidden="true"><defs>
<symbol id="i-dance" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M211.69 19.27a6 6 0 0 0-5.15-1.09l-128 32A6 6 0 0 0 74 56v114.11A34 34 0 1 0 86 196v-87.32l116-29v58.43A34 34 0 1 0 214 164V24a6 6 0 0 0-2.31-4.73M52 218a22 22 0 1 1 22-22a22 22 0 0 1-22 22M86 96.32V60.68l116-29v35.64ZM180 186a22 22 0 1 1 22-22a22 22 0 0 1-22 22"/></symbol>
<symbol id="i-wave" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="m218.44 101l-17.31-30a26 26 0 0 0-45.58 1l-19.08-33a26 26 0 0 0-46.14 2.19A26 26 0 0 0 49.88 73l3.29 5.7a26 26 0 0 0-23.69 39L69.5 187a85.44 85.44 0 0 0 52.21 40.08a86.7 86.7 0 0 0 22.4 3a86 86 0 0 0 74.33-129Zm-3 62.16A74 74 0 0 1 79.89 181l-40-69.32a14 14 0 0 1 24.25-14L83.36 131a6 6 0 0 0 10.39-6L60.27 67a14 14 0 1 1 24.25-14l31.17 54a6 6 0 0 0 5.2 3a5.9 5.9 0 0 0 3-.81a6 6 0 0 0 2.2-8.2L101.83 59a14 14 0 0 1 24.25-14l34.2 59.23a46 46 0 0 0-6.4 59.13a6 6 0 0 0 9.94-6.73a34 34 0 0 1 7.76-46.26a6 6 0 0 0 1.6-7.8L166.49 91a14 14 0 1 1 24.25-14l17.31 30a73.53 73.53 0 0 1 7.39 56.14ZM186.18 32.22a6 6 0 0 1 7.34-4.22a57.6 57.6 0 0 1 35.32 27l.33.57a6 6 0 1 1-10.39 6l-.33-.57a45.7 45.7 0 0 0-28-21.43a6 6 0 0 1-4.27-7.35M79.32 235.71a6 6 0 0 1-8.42 1A117.8 117.8 0 0 1 41.79 203a6 6 0 0 1 10.4-6a105.5 105.5 0 0 0 26.14 30.29a6 6 0 0 1 .99 8.42"/></symbol>
<symbol id="i-nod" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M173.19 155c-9.92 17.16-26.39 27-45.19 27s-35.27-9.84-45.19-27a6 6 0 0 1 10.38-6c7.84 13.54 20.2 21 34.81 21s27-7.46 34.81-21a6 6 0 1 1 10.38 6M230 128A102 102 0 1 1 128 26a102.12 102.12 0 0 1 102 102m-12 0a90 90 0 1 0-90 90a90.1 90.1 0 0 0 90-90M92 118a10 10 0 1 0-10-10a10 10 0 0 0 10 10m72-20a10 10 0 1 0 10 10a10 10 0 0 0-10-10"/></symbol>
<symbol id="i-look" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M245.48 125.57c-.34-.78-8.66-19.23-27.24-37.81C201 70.54 171.38 50 128 50S55 70.54 37.76 87.76c-18.58 18.58-26.9 37-27.24 37.81a6 6 0 0 0 0 4.88c.34.77 8.66 19.22 27.24 37.8C55 185.47 84.62 206 128 206s73-20.53 90.24-37.75c18.58-18.58 26.9-37 27.24-37.8a6 6 0 0 0 0-4.88M128 194c-31.38 0-58.78-11.42-81.45-33.93A134.8 134.8 0 0 1 22.69 128a134.6 134.6 0 0 1 23.86-32.06C69.22 73.42 96.62 62 128 62s58.78 11.42 81.45 33.94A134.6 134.6 0 0 1 233.31 128C226.94 140.21 195 194 128 194m0-112a46 46 0 1 0 46 46a46.06 46.06 0 0 0-46-46m0 80a34 34 0 1 1 34-34a34 34 0 0 1-34 34"/></symbol>
<symbol id="i-kick" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M128 26a102 102 0 1 0 102 102A102.12 102.12 0 0 0 128 26m77.67 147.42h-35.78L159.41 159l13.29-38.72l17-5.51l27.94 21.43a89.4 89.4 0 0 1-11.97 37.22m-119.56 0H50.33a89.4 89.4 0 0 1-11.95-37.22l27.94-21.43l17 5.51L96.59 159ZM51 81.42l7.24 24.41l-20 15.34A89.5 89.5 0 0 1 51 81.42M107.56 154l-12.41-36.14L128 95.28l32.85 22.58L148.44 154Zm90.19-48.17L205 81.42a89.5 89.5 0 0 1 12.75 39.75Zm-1.66-36.62L186 103.35l-17 5.53l-35-24V67.16l30.9-21.24a90.3 90.3 0 0 1 31.19 23.29M150.92 41L128 56.72L105.08 41a90.2 90.2 0 0 1 45.84 0m-59.81 4.91L122 67.16v17.68l-35 24l-17-5.53l-10.09-34.1a90.4 90.4 0 0 1 31.2-23.3M58.75 185.42h26.18l9.19 26a90.4 90.4 0 0 1-35.37-26m49.68 30.43l-12.55-35.46L106.34 166h43.32l10.46 14.39l-12.55 35.46a90.1 90.1 0 0 1-39.14 0m53.45-4.48l9.19-26h26.18a90.4 90.4 0 0 1-35.37 26"/></symbol>
<symbol id="i-jump" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M204.24 139.76a6 6 0 1 1-8.48 8.48L134 86.49V224a6 6 0 0 1-12 0V86.49l-61.76 61.75a6 6 0 0 1-8.48-8.48l72-72a6 6 0 0 1 8.48 0ZM216 34H40a6 6 0 0 0 0 12h176a6 6 0 0 0 0-12"/></symbol>
<symbol id="i-sun" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M164 74a74.2 74.2 0 0 0-21.18 3.09a54.1 54.1 0 0 0-11.14-13.61l10.52-15a6 6 0 1 0-9.83-6.89l-10.52 15A53.9 53.9 0 0 0 96 50c-1.15 0-2.28 0-3.41.12L89.4 32.05a6 6 0 1 0-11.81 2.09l3.18 18.06a54 54 0 0 0-25.25 16.12L40.47 57.78a6 6 0 0 0-6.89 9.83l15 10.52A53.7 53.7 0 0 0 42 104c0 1.13 0 2.26.12 3.39l-18.07 3.18a6 6 0 0 0 1 11.91a6.4 6.4 0 0 0 1.05-.09l18.1-3.19a53.5 53.5 0 0 0 7.08 15A50 50 0 0 0 84 222h80a74 74 0 0 0 0-148M54 104a42 42 0 0 1 77.48-22.49A74.3 74.3 0 0 0 94.2 123a50.4 50.4 0 0 0-10.2-1a49.65 49.65 0 0 0-22.79 5.52A42 42 0 0 1 54 104m110 106H84a38 38 0 1 1 7.08-75.34a76 76 0 0 0-1.07 9a6 6 0 0 0 12 .7a61.5 61.5 0 0 1 2-12.24c0-.15.08-.29.11-.43A62.06 62.06 0 1 1 164 210"/></symbol>
<symbol id="i-moon" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M232.13 143.64a6 6 0 0 0-6-1.49a90.07 90.07 0 0 1-112.27-112.3a6 6 0 0 0-7.49-7.48a102.88 102.88 0 0 0-51.89 36.31a102 102 0 0 0 142.84 142.84a102.88 102.88 0 0 0 36.31-51.89a6 6 0 0 0-1.5-5.99m-42 48.29a90 90 0 0 1-126-126a90.9 90.9 0 0 1 35.52-28.27a102.06 102.06 0 0 0 118.69 118.69a90.9 90.9 0 0 1-28.24 35.58Z"/></symbol>
<symbol id="i-heart" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M178 42c-21 0-39.26 9.47-50 25.34C117.26 51.47 99 42 78 42a60.07 60.07 0 0 0-60 60c0 29.2 18.2 59.59 54.1 90.31a334.7 334.7 0 0 0 53.06 37a6 6 0 0 0 5.68 0a334.7 334.7 0 0 0 53.06-37C219.8 161.59 238 131.2 238 102a60.07 60.07 0 0 0-60-60m-50 175.11c-16.41-9.47-98-59.39-98-115.11a48.05 48.05 0 0 1 48-48c20.28 0 37.31 10.83 44.45 28.27a6 6 0 0 0 11.1 0C140.69 64.83 157.72 54 178 54a48.05 48.05 0 0 1 48 48c0 55.72-81.59 105.64-98 115.11"/></symbol>
<symbol id="i-play" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M231.36 116.19L87.28 28.06a14 14 0 0 0-14.18-.27A13.69 13.69 0 0 0 66 39.87v176.26a13.69 13.69 0 0 0 7.1 12.08a14 14 0 0 0 14.18-.27l144.08-88.13a13.82 13.82 0 0 0 0-23.62m-6.26 13.38L81 217.7a2 2 0 0 1-2.06 0a1.78 1.78 0 0 1-1-1.61V39.87a1.78 1.78 0 0 1 1-1.61A2.06 2.06 0 0 1 80 38a2 2 0 0 1 1 .31l144.1 88.12a1.82 1.82 0 0 1 0 3.14"/></symbol>
<symbol id="i-stop" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M200 42H56a14 14 0 0 0-14 14v144a14 14 0 0 0 14 14h144a14 14 0 0 0 14-14V56a14 14 0 0 0-14-14m2 158a2 2 0 0 1-2 2H56a2 2 0 0 1-2-2V56a2 2 0 0 1 2-2h144a2 2 0 0 1 2 2Z"/></symbol>
<symbol id="i-wake" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M122 40V16a6 6 0 0 1 12 0v24a6 6 0 0 1-12 0m68 88a62 62 0 1 1-62-62a62.07 62.07 0 0 1 62 62m-12 0a50 50 0 1 0-50 50a50.06 50.06 0 0 0 50-50M59.76 68.24a6 6 0 1 0 8.48-8.48l-16-16a6 6 0 0 0-8.48 8.48Zm0 119.52l-16 16a6 6 0 1 0 8.48 8.48l16-16a6 6 0 1 0-8.48-8.48M192 70a6 6 0 0 0 4.24-1.76l16-16a6 6 0 0 0-8.48-8.48l-16 16A6 6 0 0 0 192 70m4.24 117.76a6 6 0 0 0-8.48 8.48l16 16a6 6 0 0 0 8.48-8.48ZM46 128a6 6 0 0 0-6-6H16a6 6 0 0 0 0 12h24a6 6 0 0 0 6-6m82 82a6 6 0 0 0-6 6v24a6 6 0 0 0 12 0v-24a6 6 0 0 0-6-6m112-88h-24a6 6 0 0 0 0 12h24a6 6 0 0 0 0-12"/></symbol>
<symbol id="i-check" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="m228.24 76.24l-128 128a6 6 0 0 1-8.48 0l-56-56a6 6 0 0 1 8.48-8.48L96 191.51L219.76 67.76a6 6 0 0 1 8.48 8.48"/></symbol>
<symbol id="i-x" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M204.24 195.76a6 6 0 1 1-8.48 8.48L128 136.49l-67.76 67.75a6 6 0 0 1-8.48-8.48L119.51 128L51.76 60.24a6 6 0 0 1 8.48-8.48L128 119.51l67.76-67.75a6 6 0 0 1 8.48 8.48L136.49 128Z"/></symbol>
<symbol id="i-drop" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M172.53 49.06a253 253 0 0 0-41.09-38a6 6 0 0 0-6.88 0a253 253 0 0 0-41.09 38C56.34 80.26 42 113.09 42 144a86 86 0 0 0 172 0c0-30.91-14.34-63.74-41.47-94.94M128 218a74.09 74.09 0 0 1-74-74c0-59.62 59-108.93 74-120.51c15 11.58 74 60.89 74 120.51a74.09 74.09 0 0 1-74 74m53.92-65A55.58 55.58 0 0 1 137 197.92a7 7 0 0 1-1 .08a6 6 0 0 1-1-11.92c17.38-2.92 32.13-17.68 35.08-35.08a6 6 0 1 1 11.84 2"/></symbol>
<symbol id="i-down" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="m212.24 100.24l-80 80a6 6 0 0 1-8.48 0l-80-80a6 6 0 0 1 8.48-8.48L128 167.51l75.76-75.75a6 6 0 0 1 8.48 8.48"/></symbol>
<symbol id="i-up" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M204.24 116.24a6 6 0 0 1-8.48 0L134 54.49V216a6 6 0 0 1-12 0V54.49l-61.76 61.75a6 6 0 0 1-8.48-8.48l72-72a6 6 0 0 1 8.48 0l72 72a6 6 0 0 1 0 8.48"/></symbol>
<symbol id="i-flash" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M213.84 118.63a6 6 0 0 0-3.73-4.25l-59.23-22.21l15-75a6 6 0 0 0-10.27-5.27l-112 120a6 6 0 0 0 2.28 9.71l59.23 22.21l-15 75a6 6 0 0 0 3.14 6.52A6.1 6.1 0 0 0 96 246a6 6 0 0 0 4.39-1.91l112-120a6 6 0 0 0 1.45-5.46M106 220.46l11.85-59.28a6 6 0 0 0-3.77-6.8l-55.6-20.85l91.46-98l-11.82 59.29a6 6 0 0 0 3.77 6.8l55.6 20.85Z"/></symbol>
<symbol id="i-near" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M128 90a38 38 0 1 0 38 38a38 38 0 0 0-38-38m0 64a26 26 0 1 1 26-26a26 26 0 0 1-26 26m78-26a77.74 77.74 0 0 1-19.86 52a6 6 0 0 1-8.94-8a65.93 65.93 0 0 0 0-88a6 6 0 1 1 8.94-8A77.74 77.74 0 0 1 206 128M67.18 102.31A65.93 65.93 0 0 0 78.8 172a6 6 0 0 1-.47 8.47a6 6 0 0 1-8.47-.47a77.93 77.93 0 0 1 0-104a6 6 0 1 1 8.94 8a66.2 66.2 0 0 0-11.62 18.31M246 128a117.7 117.7 0 0 1-33.71 82.58a6 6 0 0 1-8.58-8.4a105.88 105.88 0 0 0 0-148.36a6 6 0 0 1 8.58-8.4A117.7 117.7 0 0 1 246 128M52.29 202.18a6 6 0 0 1-8.58 8.4a117.92 117.92 0 0 1 0-165.16a6 6 0 1 1 8.58 8.4a105.88 105.88 0 0 0 0 148.36"/></symbol>
<symbol id="i-bell" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M52.44 36a6 6 0 0 0-8.88 8l17.75 19.56A77.45 77.45 0 0 0 50 104c0 35.74-8.42 63.2-14.08 72.94A14 14 0 0 0 48 198h42.5a38 38 0 0 0 75 0h18l20 22a6 6 0 0 0 8.88-8.08ZM128 218a26 26 0 0 1-25.29-20h50.58A26 26 0 0 1 128 218m-80-32a1.9 1.9 0 0 1-1.7-1a2 2 0 0 1 0-2c7.56-13 15.7-43.31 15.7-79a65.6 65.6 0 0 1 7.78-31.12L172.62 186Zm165.29-8.62a5.9 5.9 0 0 1-2.2.42a6 6 0 0 1-5.58-3.81c-7.2-18.31-11.49-44.48-11.49-70a66 66 0 0 0-98.57-57.42a6 6 0 1 1-5.93-10.43A78 78 0 0 1 206 104c0 35.7 8.16 59.24 10.66 65.61a6 6 0 0 1-3.39 7.77Z"/></symbol>
<symbol id="i-target" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M220.06 84a102.06 102.06 0 1 1-24.31-32.27l24-24a6 6 0 0 1 8.48 8.49l-96 96a6 6 0 1 1-8.48-8.49l29.39-29.4a42 42 0 1 0 16.78 31.24a6 6 0 1 1 12-.68a54 54 0 1 1-20.22-39.06l25.54-25.55a89.91 89.91 0 1 0 22 28.93A6 6 0 1 1 220.06 84"/></symbol>
<symbol id="i-fire" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M181.92 153A55.58 55.58 0 0 1 137 197.92a7 7 0 0 1-1 .08a6 6 0 0 1-1-11.92c17.38-2.92 32.13-17.68 35.08-35.08a6 6 0 1 1 11.84 2m32.08-9a86 86 0 0 1-172 0c0-27.47 10.85-55.61 32.25-83.64a6 6 0 0 1 9-.67l26.34 25.56l23.09-63.31a6 6 0 0 1 9.47-2.56C163.72 37.33 214 85.4 214 144m-12 0c0-48.4-38.65-89.84-61.07-109.8l-23.29 63.86a6 6 0 0 1-9.82 2.25l-28-27.22C62.67 97.13 54 121 54 144a74 74 0 0 0 148 0"/></symbol>
<symbol id="i-cal" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M208 34h-26V24a6 6 0 0 0-12 0v10H86V24a6 6 0 0 0-12 0v10H48a14 14 0 0 0-14 14v160a14 14 0 0 0 14 14h160a14 14 0 0 0 14-14V48a14 14 0 0 0-14-14M48 46h26v10a6 6 0 0 0 12 0V46h84v10a6 6 0 0 0 12 0V46h26a2 2 0 0 1 2 2v34H46V48a2 2 0 0 1 2-2m160 164H48a2 2 0 0 1-2-2V94h164v114a2 2 0 0 1-2 2"/></symbol>
<symbol id="i-gear" viewBox="0 0 256 256" fill="currentColor"><path fill="currentColor" d="M128 82a46 46 0 1 0 46 46a46.06 46.06 0 0 0-46-46m0 80a34 34 0 1 1 34-34a34 34 0 0 1-34 34m108-54.4a6 6 0 0 0-2.92-4l-30.44-17.38l-.42-.71l-.12-34.31a6 6 0 0 0-2.1-4.56a110.1 110.1 0 0 0-36.07-20.31a6 6 0 0 0-4.84.45l-30.63 17.08h-1l-30.55-17.1a6 6 0 0 0-4.86-.44A109.9 109.9 0 0 0 56 46.68a6 6 0 0 0-2.12 4.55l-.16 34.34c-.14.23-.28.47-.41.71l-30.4 17.29a6 6 0 0 0-2.91 4.05a104.8 104.8 0 0 0 0 40.78a6 6 0 0 0 2.92 4l30.42 17.33l.42.71l.12 34.31a6 6 0 0 0 2.12 4.61a110.1 110.1 0 0 0 36.07 20.31a6 6 0 0 0 4.84-.45l30.61-17.08h1l30.56 17.1a6.1 6.1 0 0 0 2.92.76a5.8 5.8 0 0 0 1.93-.32a109.9 109.9 0 0 0 36-20.36a6 6 0 0 0 2.12-4.55l.16-34.34c.14-.23.28-.47.41-.71l30.42-17.29a6 6 0 0 0 2.92-4.05a104.8 104.8 0 0 0 .04-40.78m-11.25 35.79l-29.43 16.71a6.07 6.07 0 0 0-2.28 2.3c-.59 1-1.21 2.11-1.86 3.14a6 6 0 0 0-.91 3.16l-.16 33.21a98.2 98.2 0 0 1-27.52 15.53L133 200.88a6 6 0 0 0-2.93-.77h-3.88a6 6 0 0 0-3.07.76l-29.67 16.56a98 98 0 0 1-27.56-15.49l-.12-33.17a6 6 0 0 0-.91-3.16c-.64-1-1.27-2.08-1.86-3.14a6 6 0 0 0-2.27-2.3L31.3 143.4a93 93 0 0 1 0-30.79L60.68 95.9A6.07 6.07 0 0 0 63 93.6c.59-1 1.21-2.11 1.86-3.14a6 6 0 0 0 .91-3.16l.16-33.21a98.2 98.2 0 0 1 27.48-15.53L123 55.12a5.8 5.8 0 0 0 3.07.76h3.74a6 6 0 0 0 3.07-.76l29.65-16.56a98 98 0 0 1 27.56 15.49l.12 33.17a6 6 0 0 0 .91 3.16c.64 1 1.27 2.08 1.86 3.14a6 6 0 0 0 2.27 2.3l29.45 16.78a93 93 0 0 1 .03 30.79Z"/></symbol>
</defs></svg>
<main>
<div class="offline" role="status">Can't reach PU. Make sure your phone is on the same Wi-Fi. It will reconnect by itself.</div>
<div class="top"><span class="net"><i></i><span id="net">Connecting</span></span><span id="wx"></span></div>
<div class="pu" id="pu"><img src="/pu.webp?v=2" width="640" height="778" alt="PU"><img class="shut" src="/shut.webp?v=2" width="640" height="778" alt=""></div>
<div class="screen"><div><h1 id="mood">PU</h1><span id="mode">Connecting</span></div><b id="time">--:--</b></div>
<p class="said" id="saidBox" hidden></p>
<div class="card vitals">
<div class="vital"><svg><use href="#i-flash"/></svg><b class="num" id="enT">-</b><small>Energy</small><div class="meter"><span id="en"></span></div></div>
<div class="vital"><svg><use href="#i-heart"/></svg><b class="num" id="hpT">-</b><small>Happiness</small><div class="meter"><span id="hp"></span></div></div>
<div class="vital"><svg><use href="#i-near"/></svg><b class="num" id="near">-</b><small>Nearby</small><div class="meter"><span id="nr"></span></div></div>
</div>
<section class="ctl first" aria-label="Controls">
<div class="card acts">
<button class="act" onclick="go('dance','Dancing',this)"><span class="tile"><svg><use href="#i-dance"/></svg></span>Dance</button>
<button class="act" onclick="go('greet','Saying hello',this)"><span class="tile"><svg><use href="#i-wave"/></svg></span>Greet</button>
<button class="act" onclick="go('nod','Nodding',this)"><span class="tile"><svg><use href="#i-nod"/></svg></span>Nod</button>
<button class="act" onclick="go('look','Looking around',this)"><span class="tile"><svg><use href="#i-look"/></svg></span>Look</button>
<button class="act" onclick="go('kick','Kick',this)"><span class="tile"><svg><use href="#i-kick"/></svg></span>Kick</button>
<button class="act" onclick="go('jump','Jump',this)"><span class="tile"><svg><use href="#i-jump"/></svg></span>Jump</button>
<button class="act" onclick="go('timeweather','Telling the weather',this)"><span class="tile"><svg><use href="#i-sun"/></svg></span>Weather</button>
<button class="act" onclick="sleepWake(this)"><span class="tile"><svg><use href="#i-moon"/></svg></span><em id="sleepTxt">Sleep</em></button>
</div>
<div class="talk"><input id="ask" placeholder="Ask PU anything" enterkeyhint="send" onkeydown="if(event.key==='Enter')txt('ask')" aria-label="Message for PU"><button class="pill" onclick="txt('say')">Say</button><button class="pill dark round" onclick="txt('ask')" aria-label="Ask PU"><svg><use href="#i-up"/></svg></button></div>
<label class="card row"><svg><use href="#i-bell"/></svg><span><b>Quiet mode</b><small id="qtxt">No reminders for an hour</small></span><span class="sw"><input type="checkbox" id="quiet" onchange="quiet(this.checked)" aria-label="Quiet mode"><span></span></span></label>
</section>
<section class="ctl" aria-label="Today">
<h2>Today</h2>
<div class="card stats">
<div class="stat"><svg><use href="#i-target"/></svg><b class="num" id="lf">0<i>/4</i></b><small>Focus sessions</small><div class="pips" id="pf"></div></div>
<div class="stat"><svg><use href="#i-drop"/></svg><button class="plus" onclick="water(this)" aria-label="Log a glass of water">+1</button><b class="num" id="lw">0<i>/8</i></b><small>Glasses of water</small><div class="pips" id="pw"></div></div>
<div class="stat"><svg><use href="#i-fire"/></svg><b class="num" id="ls">0<i>days</i></b><small>Focus streak</small></div>
<div class="stat"><svg><use href="#i-cal"/></svg><b class="num" id="ld">1<i>day</i></b><small>Together</small></div>
<div class="bond"><div class="lv"><span id="bondName">Bond</span><b id="lvl">1 of 10</b></div><div class="segs" id="segs"></div></div>
</div></section>
<section class="ctl" aria-label="PU Life">
<h2>PU Life</h2>
<div class="seg" id="seg" role="tablist"><i class="thumb" id="thumb"></i>
<button role="tab" aria-selected="true" onclick="tab(0)">To-do<em id="c0"></em></button>
<button role="tab" aria-selected="false" onclick="tab(1)">Coming up<em id="c1"></em></button>
<button role="tab" aria-selected="false" onclick="tab(2)">Memories<em id="c2"></em></button></div>
<ul class="card list" id="list"></ul>
<div class="add" id="add0"><input id="todo" placeholder="Add a task" enterkeyhint="done" onkeydown="if(event.key==='Enter')addItem('todo_add','todo')"><button class="pill dark" onclick="addItem('todo_add','todo')">Add</button></div>
<div class="add" id="add1" hidden><input id="evt" placeholder="Exam, birthday"><input id="evd" type="date" aria-label="Date"><button class="pill dark" onclick="addEvent()">Add</button></div>
<div class="add" id="add2" hidden><input id="fact" placeholder="Teach PU about you" enterkeyhint="done" onkeydown="if(event.key==='Enter')addItem('remember','fact')"><button class="pill dark" onclick="addItem('remember','fact')">Save</button></div>
</section>
<section>
<details class="card"><summary><svg><use href="#i-gear"/></svg><span>Settings</span><svg><use href="#i-down"/></svg></summary>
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
<p class="note">Change Wi-Fi or the API key with the PU installer.</p>
</div></details></section>
</main>
<nav class="dock" aria-label="Main controls"><div>
<button class="go" id="main" onclick="mainAct()"><svg><use href="#i-play"/></svg><span id="mainTxt">Start focus</span></button>
<button class="pet" onclick="go('pet','PU loves that',this)" aria-label="Pet PU"><svg><use href="#i-heart"/></svg></button>
</div></nav>
<div class="toast" id="toast" role="status" aria-live="polite"><span id="toastT"></span></div>
<script>
const $=i=>document.getElementById(i);
let S=null,L={facts:[],todos:[],events:[]},cfgDone=false,tabI=0,endAt=0,now='--:--',tt;
function esc(t){const d=document.createElement('div');d.textContent=t;return d.innerHTML}
function setMood(md,mode){$('pu').classList.toggle('asleep',mode==='sleeping'||mode==='napping')}
function mmss(s){s=Math.max(0,Math.round(s));return Math.floor(s/60)+':'+String(s%60).padStart(2,'0')}
const cap=t=>t.charAt(0).toUpperCase()+t.slice(1);
function tick(){if(!S)return;const left=endAt?(endAt-Date.now())/1000:0,m=S.mode;
const on=(m==='focus'||m==='break')&&endAt;$('mode').textContent=on?cap(m)+' time left':cap(m);$('time').textContent=on?mmss(left):now;
const b=$('main'),mt=$('mainTxt'),mi=b.querySelector('use');b.className='go';
if(m==='focus'){mt.textContent='Stop focus';mi.setAttribute('href','#i-stop');b.classList.add('focus')}
else if(m==='break'){mt.textContent='End break';mi.setAttribute('href','#i-stop')}
else if(m==='sleeping'||m==='napping'){mt.textContent='Wake PU';mi.setAttribute('href','#i-wake');b.classList.add('wake')}
else{mt.textContent='Start focus · '+(S.cfg?S.cfg.focus:25)+' min';mi.setAttribute('href','#i-play')}}
function render(){
const s=S;setMood(s.mood,s.mode);
$('mood').textContent=s.mood;$('en').style.width=s.energy+'%';$('hp').style.width=s.happy+'%';$('enT').innerHTML=s.energy+'<i>%</i>';$('hpT').innerHTML=s.happy+'<i>%</i>';
$('near').innerHTML=s.present?s.dist+'<i>cm</i>':'-';$('nr').style.width=s.present?Math.max(8,100-Math.min(100,s.dist))+'%':'0%';
const tm=(s.time||'').split(' ');now=tm[0]||'--:--';
const w=(s.weather||'').match(/(-?\d+) degrees and ([a-z ]+)/);$('wx').textContent=w?w[1]+'° '+cap(w[2]):'';
document.body.classList.toggle('warn',!s.body||!s.ai);$('net').textContent=s.body&&s.ai?'Online':!s.body?'Body offline':'AI offline';
$('saidBox').textContent=s.said?'“'+s.said+'”':'';$('saidBox').hidden=!s.said;
const sec=s.mode==='focus'?s.focusSec:s.mode==='break'?s.breakSec:0;endAt=sec?Date.now()+sec*1000:0;
$('sleepTxt').textContent=(s.mode==='sleeping'||s.mode==='napping')?'Wake':'Sleep';
$('quiet').checked=!!s.quiet;
if(!cfgDone&&s.cfg){cfgDone=true;const c=s.cfg;for(const k of['name','wake','sleep','water','stretch','eyes','nap','focus','brk','vol','voice','city','chatty','walk'])$(k).value=c[k]}
tick()}
async function poll(){try{const r=await fetch('/api/state',{cache:'no-store'});if(!r.ok)throw 0;S=await r.json();document.body.classList.remove('off');render()}catch(e){document.body.classList.add('off');$('net').textContent='Offline'}}
function pips(id,n,g){let h='';for(let i=0;i<Math.max(g,n);i++)h+=`<i class="${i<n?'on':''}"></i>`;$(id).innerHTML=h}
function renderLife(){const l=L;
$('lf').innerHTML=l.focus+'<i>/'+l.fgoal+'</i>';$('lw').innerHTML=l.water+'<i>/'+l.wgoal+'</i>';pips('pf',l.focus,l.fgoal);pips('pw',l.water,l.wgoal);
$('ls').innerHTML=l.streak+'<i>'+(l.streak===1?'day':'days')+'</i>';$('ld').innerHTML=l.days+'<i>'+(l.days===1?'day':'days')+'</i>';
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
function quiet(on){$('qtxt').textContent=on?'Quiet for the next hour':'No reminders for an hour';fetch('/api/life/do?op=quiet&i='+(on?60:0)).then(()=>toast(on?'Quiet mode on':'Quiet mode off'))}
function save(el){flash(el);const q=['name','wake','sleep','water','stretch','eyes','nap','focus','brk','vol','voice','city','chatty','walk'].map(k=>k+'='+encodeURIComponent($(k).value)).join('&');fetch('/api/set?'+q).then(()=>{toast('Settings saved');cfgDone=false;poll()}).catch(()=>toast('PU is offline'))}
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

  inline void asset(const char* type, const uint8_t* data, size_t size) {
    server.sendHeader("Cache-Control", "public, max-age=604800");
    server.send_P(200, type, (const char*)data, size);
  }

  inline void begin() {
    server.on("/", []() { server.send(200, "text/html", PAGE); });
    server.on("/text.woff2", []() { asset("font/woff2", FONT_TEXT, sizeof(FONT_TEXT)); });
    server.on("/num.woff2", []() { asset("font/woff2", FONT_NUM, sizeof(FONT_NUM)); });
    server.on("/pu.webp", []() { asset("image/webp", PHOTO_PU, sizeof(PHOTO_PU)); });
    server.on("/shut.webp", []() { asset("image/webp", PHOTO_SHUT, sizeof(PHOTO_SHUT)); });
    server.on("/api/state", state);
    server.on("/api/do", act);
    server.on("/api/set", set);
    server.on("/api/life", life);
    server.on("/api/life/do", lifeDo);
    server.begin();
  }

  inline void loop() { server.handleClient(); }
}
