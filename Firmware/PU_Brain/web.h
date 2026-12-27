#pragma once
#include <WebServer.h>
#include "assets.h"

namespace Web {
  inline WebServer server(80);

  inline const char PAGE[] = R"HTML(<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name="theme-color" content="#f3f4f6">
<title>PU</title><style>
@font-face{font-family:T;src:url(/text.woff2) format("woff2");font-weight:400 800;font-display:swap}
@font-face{font-family:N;src:url(/num.woff2) format("woff2");font-weight:700;font-display:swap}
:root{--bg:#f3f4f6;--card:#fff;--ink:#101216;--ink2:#5c626d;--ink3:#6f7580;--hair:#e9ebee;--fill:#f0f1f4;--blue:#2b45f0;--green:#30c75e;--red:#ff3b30;--dark:linear-gradient(#3a3d46,#14161b);--ease:cubic-bezier(.2,.8,.2,1)}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html{background:var(--bg);color-scheme:light}
body{margin:0;color:var(--ink);font:500 16px/1.45 T,system-ui,sans-serif;-webkit-font-smoothing:antialiased;background:var(--bg);min-height:100vh;overflow-x:hidden}
svg{display:block;width:1em;height:1em}
input,select{caret-color:var(--blue)}
main{max-width:540px;margin:0 auto;padding:calc(12px + env(safe-area-inset-top)) 16px calc(128px + env(safe-area-inset-bottom))}
.top{display:flex;align-items:center;justify-content:space-between;margin:0 6px;font-size:16px;font-weight:700}
.net{display:flex;align-items:center;gap:8px}
.net i{width:10px;height:10px;border-radius:50%;background:var(--green)}
body.warn .net i{background:#ff9f0a}
body.off .net i{background:var(--red)}
.pu{position:relative;width:204px;margin:8px auto 24px;filter:drop-shadow(0 20px 18px rgba(16,18,22,.2))}
.pu img{display:block;width:100%;height:auto}
.pu .shut{position:absolute;inset:0;opacity:0;animation:blink 5.6s infinite}
.pu.asleep .shut{opacity:1;animation:none}
@keyframes blink{0%,95.4%,98.6%,100%{opacity:0}96.2%,97.8%{opacity:1}}
.screen{display:flex;align-items:center;justify-content:space-between;gap:16px;padding:20px 26px;border-radius:32px;background:#0b0c10;color:#fff}
h1{margin:0;font-size:29px;font-weight:800;line-height:1.15;letter-spacing:-.025em;text-transform:capitalize}
.screen span{font-size:16px;font-weight:600;color:#a5abb8}
.screen b{font:700 62px/1 N,T,sans-serif}
.said{margin:12px 0 0;padding:18px 20px;border-radius:26px;background:var(--card);font-size:17px;font-weight:600;line-height:1.4}
.said[hidden]{display:none}
.card{background:var(--card);border-radius:28px}
.vitals{display:grid;grid-template-columns:repeat(3,1fr);margin-top:12px;padding:20px 8px}
.vital{padding:0 14px}
.vital+.vital{border-left:1px solid var(--hair)}
.vital svg{font-size:24px}
.num{display:block;font:700 34px/1 N,T,sans-serif;white-space:nowrap}
.num i{margin-left:3px;font-size:17px;font-style:normal;color:var(--ink2)}
.vital .num{margin-top:12px}
small{display:block;font-size:14px;font-weight:600;color:var(--ink2)}
.vital small{margin-top:4px}
.meter{height:5px;margin-top:12px;border-radius:5px;background:var(--fill);overflow:hidden}
.meter span{display:block;width:0;height:100%;border-radius:5px;background:var(--ink);transition:width .9s var(--ease)}
section{margin-top:32px}
.first{margin-top:12px}
h2{margin:0 6px 12px;font-size:25px;font-weight:800;line-height:1.2;letter-spacing:-.025em}
button{font:inherit;color:inherit;border:0;background:none;cursor:pointer;touch-action:manipulation;-webkit-user-select:none;user-select:none}
:focus-visible{outline:3px solid var(--blue);outline-offset:3px}
.tile{flex:none;display:grid;place-items:center;width:54px;height:54px;border-radius:16px;background:var(--dark);color:#fff;font-size:30px}
.acts{display:grid;grid-template-columns:repeat(4,1fr);gap:18px 4px;padding:20px 10px}
.act{display:grid;justify-items:center;gap:8px;padding:0;font-size:14px;font-weight:700;transition:transform .2s var(--ease)}
.act:active,.pill:active,.go:active,.pet:active{transform:scale(.95)}
.act.sent .tile{background:var(--blue)}
.act em{font-style:normal}
.talk,.add{display:flex;align-items:center;gap:6px;margin-top:12px;padding:7px 7px 7px 20px;border-radius:30px;background:var(--card)}
.talk input,.add input{flex:1;min-width:0;height:46px;padding:0;border:0;background:none;color:var(--ink);font:600 17px T,system-ui,sans-serif;outline:0}
.talk:focus-within,.add:focus-within{box-shadow:inset 0 0 0 2px var(--blue)}
::placeholder{color:var(--ink3);opacity:1}
.pill{height:46px;padding:0 20px;border-radius:23px;background:var(--fill);font-size:16px;font-weight:700;transition:transform .2s var(--ease)}
.pill.dark{background:var(--blue);color:#fff}
.round{display:grid;place-items:center;width:46px;padding:0;font-size:24px}
.row{display:flex;align-items:center;gap:16px;margin-top:12px;padding:16px 18px}
.row>span:nth-child(2){flex:1}
.row b{display:block;font-size:17px;font-weight:700}
.sw{position:relative;flex:none;width:54px;height:32px}
.sw input{position:absolute;inset:0;z-index:1;width:100%;height:100%;margin:0;opacity:0;cursor:pointer}
.sw span{position:absolute;inset:0;border-radius:16px;background:#d9dce2;transition:background .25s}
.sw span:after{content:"";position:absolute;top:3px;left:3px;width:26px;height:26px;border-radius:50%;background:#fff;transition:transform .25s var(--ease)}
.sw input:checked+span{background:var(--blue)}
.sw input:checked+span:after{transform:translateX(22px)}
.sw input:focus-visible+span{outline:3px solid var(--blue);outline-offset:3px}
.stats{display:grid;grid-template-columns:1fr 1fr;padding:8px}
.stat{position:relative;padding:16px 14px}
.stat>svg{font-size:26px;margin-bottom:14px}
.stat .num{font-size:46px}
.stat .num i{font-size:21px}
.stat small{margin-top:4px}
.pips{display:flex;gap:4px;margin-top:12px}
.pips i{flex:1;height:6px;border-radius:3px;background:var(--fill)}
.pips i.on{background:var(--blue)}
.plus{position:absolute;top:12px;right:12px;display:grid;place-items:center;width:44px;height:36px;border-radius:18px;background:var(--fill);font:700 17px/1 N,T,sans-serif}
.plus.sent{background:var(--blue);color:#fff}
.bond{grid-column:1/-1;margin:4px 14px 12px;padding-top:18px;border-top:1px solid var(--hair)}
.lv{display:flex;justify-content:space-between;align-items:baseline;font-weight:700}
.lv b{font:700 18px N,T,sans-serif}
.segs{display:grid;grid-template-columns:repeat(10,1fr);gap:4px;margin-top:12px}
.segs i{height:10px;border-radius:5px;background:var(--fill)}
.segs i.on{background:var(--ink)}
.seg{position:relative;display:grid;grid-template-columns:repeat(3,1fr);padding:4px;border-radius:24px;background:#e4e6ea}
.thumb{position:absolute;top:4px;bottom:4px;left:4px;width:calc((100% - 8px)/3);border-radius:20px;background:#fff;transition:transform .3s var(--ease)}
.seg button{position:relative;height:40px;font-size:15px;font-weight:700;color:var(--ink2)}
.seg button[aria-selected=true]{color:var(--ink)}
.seg em{margin-left:5px;font:700 15px N,T,sans-serif;color:var(--ink3)}
.list{list-style:none;margin:12px 0 0;padding:4px 0}
.list li{display:flex;align-items:center;gap:12px;padding:13px 16px 13px 20px;animation:in .35s var(--ease) both}
.list li+li{border-top:1px solid var(--hair)}
.list p{flex:1;margin:0;font-size:17px;font-weight:600;overflow-wrap:anywhere}
.list li button{flex:none;display:grid;place-items:center;width:38px;height:38px;border-radius:50%;background:var(--fill);font-size:20px}
.list li button:active{background:var(--blue);color:#fff}
.list .empty{padding:20px;color:var(--ink2);font-weight:600}
@keyframes in{from{opacity:0}}
.add input[type=date]{flex:0 0 128px;font-size:15px;color:var(--ink2)}
.add[hidden]{display:none}
summary{list-style:none;display:flex;align-items:center;gap:16px;padding:16px 18px;font-size:17px;font-weight:700;cursor:pointer}
summary::-webkit-details-marker{display:none}
summary>svg{margin-left:auto;font-size:24px;transition:transform .25s var(--ease)}
details[open] summary>svg{transform:rotate(180deg)}
.form{padding:0 20px 20px}
.f{display:flex;align-items:center;justify-content:space-between;gap:12px;min-height:56px;border-top:1px solid var(--hair)}
.f label{flex:1;font-weight:600}
.f input,.f select{width:46%;height:46px;padding:0;border:0;background:none;color:var(--ink);font:700 16px T,system-ui,sans-serif;text-align:right;outline:0;-webkit-appearance:none;appearance:none}
.f input:focus,.f select:focus{color:var(--blue)}
.f input[type=range]{width:50%;-webkit-appearance:auto;appearance:auto;accent-color:var(--blue)}
.form .pill{width:100%;height:56px;margin-top:16px;border-radius:28px;font-size:17px}
.note{margin:14px 0 0;text-align:center;font-size:14px;color:var(--ink2)}
.dock{position:fixed;z-index:20;left:0;right:0;bottom:0;padding:22px 16px calc(16px + env(safe-area-inset-bottom));background:linear-gradient(transparent,var(--bg) 38%)}
.dock>div{display:flex;gap:10px;max-width:508px;margin:0 auto}
.go{flex:1;display:flex;align-items:center;justify-content:center;gap:10px;height:62px;border-radius:31px;background:var(--blue);color:#fff;font-size:19px;font-weight:700;transition:transform .2s var(--ease),background .3s}
.go svg{font-size:24px}
.go.focus{background:var(--ink)}
.pet{display:grid;place-items:center;width:62px;height:62px;border-radius:50%;background:#fff;color:#ff2d55;font-size:30px;transition:transform .2s var(--ease)}
.toast{position:fixed;z-index:30;left:50%;bottom:calc(104px + env(safe-area-inset-bottom));padding:13px 22px;border-radius:24px;background:var(--ink);color:#fff;font-weight:700;white-space:nowrap;transform:translate(-50%,10px);opacity:0;transition:opacity .2s,transform .3s var(--ease);pointer-events:none}
.toast.show{opacity:1;transform:translate(-50%,0)}
.offline{display:none;margin-bottom:12px;padding:16px 20px;border-radius:24px;background:#fdeceb;color:#8c1d18;font-weight:600}
body.off .offline{display:block}
body.off .ctl,body.off .dock{opacity:.45;pointer-events:none}
@media (max-width:360px){.vital{padding:0 10px}.num{font-size:28px}.stat .num{font-size:40px}.tile{width:48px;height:48px;font-size:27px}}
@media (prefers-reduced-motion:reduce){*,*:before,*:after{animation:none!important;transition-duration:.01s!important}}
</style></head><body>
<svg width="0" height="0" style="position:absolute" aria-hidden="true"><defs>
<symbol id="i-dance" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M14 10.72v6.779c-.062 2.305-1.673 4.221-4.01 4.473a4.5 4.5 0 0 1-1.912-.203a4.53 4.53 0 0 1-2.21-1.613a4.53 4.53 0 0 1-.842-3.148c.269-2.483 2.545-4.275 5.021-3.976c.721.087 1.335.36 1.953.725V6.44c.043-1.341.793-2.381 2.051-2.846l3.975-1.324c.343-.098.685-.107 1.022.026c.588.232.925.78.952 1.397v3.585c-.035.883-.541 1.585-1.367 1.897Z"/></symbol>
<symbol id="i-wave" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M15.434 7.612c.019-.735.055-1.47.338-2.159c.472-1.15 2.016-2.347 3.123-1.206c.158.163.268.355.346.567l2.01 6.028c1.112 3.595-.134 6.832-2.98 9.182c-2.492 2.058-6.096 2.397-8.929.844c-.673-.37-1.259-.834-1.814-1.362l-4.596-4.597c-.568-.628-.599-1.497 0-2.121c.251-.262.617-.417.978-.436c.44-.024.821.148 1.143.437l1.796 1.797c.15.104.205.067.354 0c.068-.149.104-.204 0-.354l-3.919-3.919c-.473-.523-.594-1.277-.192-1.886c.543-.821 1.608-.869 2.314-.235l3.256 3.256c.15.104.205.068.354 0c.068-.149.104-.205 0-.354L4.522 6.601c-.683-.755-.713-1.932.133-2.595c.737-.578 1.663-.497 2.342.121l5.156 5.156c.15.104.205.067.354 0c.067-.149.104-.204 0-.354L8.588 5.011c-.569-.629-.598-1.497.001-2.123c.587-.613 1.523-.536 2.121 0ZM3.3 16.534c.716.191.63.71.86 1.25a2 2 0 0 0 1.057 1.057c.409.174.166.038.549.153c.485.146.805.622.72 1.13a1 1 0 0 1-.451.679c-.453.288-1.014.107-1.473-.07a4.03 4.03 0 0 1-2.442-2.758c-.054-.217-.1-.407-.067-.625a1.01 1.01 0 0 1 1.247-.816m9.866-15.479a3.8 3.8 0 0 1 1.34.484c.747.433 2.264 1.791 1.268 2.699a1 1 0 0 1-.647.262c-.559.015-.722-.295-1.014-.683a2.04 2.04 0 0 0-.69-.592c-.476-.247-.998-.163-1.295-.695c-.41-.733.232-1.588 1.038-1.475"/></symbol>
<symbol id="i-nod" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M12.746 2.027a10 10 0 0 1 4.699 1.584c5.563 3.618 6.124 11.579 1.116 15.936a10 10 0 0 1-2.998 1.8a10.1 10.1 0 0 1-4.309.626a10 10 0 0 1-4.699-1.584C.992 16.771.431 8.81 5.439 4.453a10 10 0 0 1 2.998-1.8a10.1 10.1 0 0 1 4.309-.626m2.51 11.574c-.33.083-.526.34-.782.542c-.825.651-1.89.95-2.935.831a4 4 0 0 1-1.659-.581c-.451-.283-.807-.828-1.39-.822a1.01 1.01 0 0 0-.955 1.262c.158.58 1.142 1.195 1.638 1.46a6.05 6.05 0 0 0 6.145-.294c.256-.17.671-.489.882-.715c.685-.733.058-1.936-.944-1.683m-.026-5.577a1.516 1.516 0 0 0-1.206 1.746a1.516 1.516 0 0 0 1.746 1.206a1.516 1.516 0 0 0 1.206-1.746a1.516 1.516 0 0 0-1.746-1.206m-7 0A1.516 1.516 0 0 0 7.024 9.77a1.516 1.516 0 0 0 1.746 1.206A1.516 1.516 0 0 0 9.976 9.23A1.516 1.516 0 0 0 8.23 8.024"/></symbol>
<symbol id="i-look" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M12.324 10.026c.411.067.796.266 1.09.56c1.364 1.364.162 3.696-1.738 3.388a2 2 0 0 1-1.09-.56c-1.364-1.364-.162-3.696 1.738-3.388m.333-5.001c1.398.103 2.773.51 4.037 1.11a12 12 0 0 1 2.991 2.003c.679.63 1.282 1.351 1.738 2.16c.244.432.485.913.555 1.413c.175 1.245-1.012 2.823-1.791 3.652c-2.333 2.486-6.103 4.028-9.513 3.539c-1.405-.202-2.771-.687-4.014-1.367c-1.645-.9-3.154-2.185-4.083-3.833C2.287 13.189 2 12.606 2 12c0-1.133 1.089-2.593 1.813-3.363c2.168-2.31 5.656-3.847 8.844-3.612m-1.123 3.002a4 4 0 0 0-3.127 2.214c-1.387 2.829.938 6.094 4.059 5.732a4 4 0 0 0 3.127-2.214c1.387-2.829-.938-6.094-4.059-5.732"/></symbol>
<symbol id="i-kick" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="m12.365 8.069l.223.122l2.853 2.073c.168.136.296.291.364.5c.067.208.055.409 0 .618l-1.09 3.354c-.162.42-.502.667-.951.691h-3.528a1 1 0 0 1-.409-.088c-.266-.119-.439-.336-.542-.603l-1.089-3.354a1.03 1.03 0 0 1 .363-1.118l2.853-2.073c.291-.184.623-.252.953-.122m.381-6.042a10 10 0 0 1 4.699 1.584c5.563 3.618 6.124 11.579 1.116 15.936a10 10 0 0 1-2.998 1.8a10.1 10.1 0 0 1-4.309.626a10 10 0 0 1-4.699-1.584C.992 16.771.431 8.81 5.439 4.453a10 10 0 0 1 2.998-1.8a10.1 10.1 0 0 1 4.309-.626M8.593 4.761c-.965.5-1.651 1-2.424 1.763l1.075 3.312c.114.431-.01.84-.363 1.118l-2.818 2.048a9.2 9.2 0 0 0 .925 2.852h3.485c.445.025.795.269.951.691l1.077 3.312c1.145.164 1.853.164 2.998 0l1.076-3.311c.161-.416.502-.673.951-.692h3.485a9.2 9.2 0 0 0 .925-2.853l-2.817-2.046c-.346-.282-.486-.685-.363-1.118l1.074-3.313a9.3 9.3 0 0 0-2.424-1.763l-2.818 2.048c-.375.241-.802.25-1.176 0Z"/></symbol>
<symbol id="i-jump" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="m10.5 7.965l-3.096 3.096c-.62.553-1.509.612-2.121 0a1.505 1.505 0 0 1-.21-1.859l.21-.263l5.656-5.656c.345-.308.76-.483 1.229-.43c.351.039.634.198.893.43l5.657 5.656l.209.263c.18.286.258.63.221.966a1.5 1.5 0 0 1-.43.893c-.613.612-1.502.553-2.122 0L13.5 7.965V20c-.046.83-.634 1.5-1.5 1.5s-1.453-.67-1.5-1.5Z"/></symbol>
<symbol id="i-sun" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M9.906 15.033c.354.084.669.179.976.383c1.126.748 1.453 2.31.715 3.445c-.32.492-.813.864-1.375 1.033A2.5 2.5 0 0 1 9.5 20H5a2.1 2.1 0 0 1-.919-.223c-1.273-.659-1.453-2.424-.344-3.327c.238-.195.492-.296.78-.391c-.02-.357-.014-.692.081-1.04c.434-1.579 2.219-2.441 3.726-1.801a2.76 2.76 0 0 1 1.306 1.154c.161.277.172.358.276.661m6.361-9.801c.189-.242.226-.315.461-.514a2.55 2.55 0 0 1 3.214-.043q.26.21.458.479l.18.282l.301.16c.287.181.535.423.723.706c.775 1.17.345 2.802-.901 3.443c-.308.159-.614.216-.954.26c.142.666.25 1.311.251 1.995c.003 3.177-1.951 6.126-4.875 7.367c-.591.25-1.188.397-1.813.526c.212-.382.284-.474.43-.889a4.54 4.54 0 0 0-1.211-4.83a4.5 4.5 0 0 0-.736-.545l-.409-.215l-.266-.418a4.8 4.8 0 0 0-1.031-1.054a4.79 4.79 0 0 0-4.846-.499c-.466.218-.848.509-1.238.838c-.017-.957.1-1.899.403-2.81C5.723 5.52 9.91 3.229 13.949 4.239c.834.209 1.578.565 2.318.993m1.578 1.306c.409.472.757.942 1.09 1.471h.676c.168-.019.313-.095.369-.266c.166-.502-.468-.496-.726-.681a1 1 0 0 1-.297-.337l-.139-.342a.534.534 0 0 0-.603-.242c-.209.06-.296.209-.37.397"/></symbol>
<symbol id="i-moon" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M13.574 3.137c1.471.211 3.002.972 4.142 1.911c5.493 4.52 3.788 13.389-2.999 15.534a9 9 0 0 1-10.064-3.383a9 9 0 0 1-1.374-2.968c-.032-.126-.164-.623-.157-.869c.018-.614.618-1.086 1.219-.953c.271.06.517.204.78.291l.604.164c.425.092.839.134 1.275.136a6.03 6.03 0 0 0 4.777-2.37a6.03 6.03 0 0 0 .923-5.509c-.173-.527-.495-1.003-.152-1.534q.105-.163.263-.277c.225-.162.491-.212.763-.173"/></symbol>
<symbol id="i-heart" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M12 4.338c.675-.496 1.353-.915 2.169-1.142c3.612-1.003 6.877 1.873 7.639 5.271c1.045 4.656-2.47 8.475-6.084 10.828C14.94 19.805 12.957 21 12 21s-2.94-1.195-3.724-1.705c-3.614-2.353-7.129-6.172-6.084-10.828c.762-3.398 4.027-6.274 7.639-5.271c.816.227 1.494.646 2.169 1.142"/></symbol>
<symbol id="i-play" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M7.436 3.495c.337.073.668.257.979.397l1.495.701a68 68 0 0 1 8.355 4.823l1.354.945c.544.392 1.131.755 1.205 1.486c.02.195.001.395-.057.583c-.176.567-.686.867-1.141 1.195l-.842.594a68 68 0 0 1-5.43 3.374a65 65 0 0 1-4.508 2.309c-.473.219-1.158.614-1.687.626a1.47 1.47 0 0 1-.766-.196c-.721-.417-.734-1.125-.809-1.864l-.095-1.032a67 67 0 0 1-.047-10.27l.142-1.642c.085-.833.133-1.649 1.05-1.977a1.47 1.47 0 0 1 .802-.052"/></symbol>
<symbol id="i-stop" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M19.324 3.026C20.308 3.186 20.961 4.031 21 5v14c-.046 1.146-.854 1.954-2 2H5c-.535-.022-1.03-.202-1.414-.586S3.022 19.535 3 19V5c.046-1.146.854-1.954 2-2h14Z"/></symbol>
<symbol id="i-wake" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M12.229 19.026c.466.109.745.514.771.974v1c-.036.63-.584 1.124-1.229.974c-.466-.109-.745-.514-.771-.974v-1c.036-.63.584-1.124 1.229-.974M6.596 16.69c.26.068.483.241.617.473c.231.406.132.864-.163 1.201l-.707.707c-.338.295-.795.395-1.201.163a1 1 0 0 1-.474-.616c-.094-.358.024-.69.261-.961l.707-.707c.27-.236.602-.354.96-.26m11.315 0c.197.052.301.127.453.26l.707.707c.237.271.355.603.261.961a1 1 0 0 1-.714.714c-.358.094-.69-.024-.961-.261l-.707-.707l-.163-.213c-.429-.753.288-1.681 1.124-1.461M12.578 6.027a6 6 0 0 1 3.469 1.543a6 6 0 0 1 1.713 2.746c1.184 4.058-2.135 8.057-6.338 7.657a6 6 0 0 1-3.469-1.543a6 6 0 0 1-1.713-2.746c-1.184-4.058 2.135-8.057 6.338-7.657m-8.349 4.999c.797.186 1.033 1.244.396 1.754A1.04 1.04 0 0 1 4 13H3c-.307-.018-.583-.129-.78-.375a1 1 0 0 1-.194-.854c.109-.466.514-.745.974-.771h1Zm17 0c.797.186 1.033 1.244.396 1.754A1.04 1.04 0 0 1 21 13h-1c-.307-.018-.583-.129-.78-.375a1 1 0 0 1-.194-.854c.109-.466.514-.745.974-.771h1ZM5.889 4.668c.198.052.302.128.454.261l.707.707c.236.27.354.602.26.96a.99.99 0 0 1-.714.714c-.358.094-.69-.024-.96-.26l-.707-.707l-.163-.213c-.43-.753.287-1.681 1.123-1.462m12.729 0c.259.069.483.241.616.474c.232.405.132.863-.163 1.201l-.707.707c-.337.295-.795.394-1.201.163a1 1 0 0 1-.473-.617c-.094-.358.024-.69.26-.96l.707-.707c.271-.237.603-.355.961-.261m-6.389-2.642c.466.109.745.514.771.974v1c-.036.63-.584 1.124-1.229.974c-.466-.109-.745-.514-.771-.974V3c.036-.63.584-1.124 1.229-.974"/></symbol>
<symbol id="i-check" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M9.171 15.365L19.424 5.112c.703-.635 1.769-.588 2.314.235c.403.609.281 1.363-.192 1.886L10.232 18.547c-.17.154-.283.243-.496.33c-.574.233-1.178.074-1.625-.33L2.454 12.89c-.474-.524-.595-1.277-.192-1.886c.544-.823 1.611-.87 2.313-.235Z"/></symbol>
<symbol id="i-x" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="m12 9.879l5.303-5.303c.606-.548 1.522-.6 2.122 0s.548 1.515 0 2.121l-5.304 5.304l5.304 5.303c.548.606.6 1.521 0 2.121s-1.516.548-2.122 0L12 14.122l-5.303 5.303c-.607.549-1.522.6-2.122 0s-.548-1.515 0-2.121l5.304-5.303l-5.304-5.304c-.548-.606-.6-1.521 0-2.121s1.515-.548 2.122 0Z"/></symbol>
<symbol id="i-drop" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M12.264 2.081c.422.098.758.461 1.071.737a28.6 28.6 0 0 1 2.929 2.974c1.79 2.112 3.442 4.664 3.702 7.487C20.395 17.941 16.676 22 12 22c-4.386 0-8.015-3.604-8-8c.009-2.651 1.347-5.114 2.908-7.176c1.03-1.362 2.211-2.612 3.477-3.757c.512-.462 1.106-1.164 1.879-.986"/></symbol>
<symbol id="i-down" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="m12 12.879l4.596-4.597c.714-.638 1.797-.587 2.331.263c.383.61.254 1.34-.209 1.859l-5.657 5.657c-.653.583-1.469.583-2.122 0l-5.657-5.657c-.231-.259-.39-.542-.429-.893c-.14-1.24 1.232-2.102 2.288-1.438l.263.209Z"/></symbol>
<symbol id="i-up" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="m10.5 7.965l-3.096 3.096c-.62.553-1.509.612-2.121 0a1.505 1.505 0 0 1-.21-1.859l.21-.263l5.656-5.656c.345-.308.76-.483 1.229-.43c.351.039.634.198.893.43l5.657 5.656l.209.263c.18.286.258.63.221.966a1.5 1.5 0 0 1-.43.893c-.613.612-1.502.553-2.122 0L13.5 7.965V20c-.046.83-.634 1.5-1.5 1.5s-1.453-.67-1.5-1.5Z"/></symbol>
<symbol id="i-flash" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M14.29 9H20c.869.046 1.289.943.768 1.64l-10 12c-.684.737-1.81.263-1.763-.741L9.711 15H4c-.869-.046-1.289-.943-.768-1.64l10-12c.684-.736 1.811-.262 1.763.742Z"/></symbol>
<symbol id="i-near" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M18.589 4.153c.611.092 1.004.569 1.384 1.012q.527.615.954 1.302c1.929 3.108 2.084 7.111.401 10.359a10.5 10.5 0 0 1-1.355 2.008c-.462.539-.948 1.083-1.72 1.026c-.945-.071-1.601-1.031-1.323-1.937c.136-.441.473-.704.764-1.043a7.51 7.51 0 0 0 .682-8.829a7.5 7.5 0 0 0-.682-.931c-.291-.34-.628-.602-.764-1.043c-.319-1.038.585-2.087 1.659-1.924m-12.512.049a1.515 1.515 0 0 1 .993 1.875c-.136.441-.473.703-.764 1.043A7.5 7.5 0 0 0 4.501 12a7.5 7.5 0 0 0 1.805 4.879c.291.34.628.603.764 1.044c.279.906-.377 1.866-1.323 1.937c-.772.057-1.258-.487-1.72-1.026q-.527-.614-.954-1.302C1.144 14.424.989 10.421 2.672 7.173c.372-.719.828-1.393 1.355-2.008c.551-.642 1.127-1.247 2.05-.963m2.815 2.824a1.514 1.514 0 0 1 1.069 1.535c-.042.652-.525.984-.863 1.484a3.5 3.5 0 0 0-.578 1.595a3.52 3.52 0 0 0 .814 2.625c.326.383.643.675.687 1.21c.076.945-.772 1.741-1.711 1.605c-.725-.105-1.266-.817-1.653-1.375A6.55 6.55 0 0 1 6.284 8.9q.3-.552.699-1.036c.5-.606 1.073-1.086 1.909-.838m6.938-.006c.563.1.938.525 1.276.953c1.592 2.018 1.836 4.869.61 7.127a6.5 6.5 0 0 1-.7 1.036c-.412.5-.882.941-1.577.896a1.514 1.514 0 0 1-1.4-1.593c.042-.653.525-.984.863-1.484a3.5 3.5 0 0 0-.155-4.12c-.336-.427-.648-.679-.677-1.264c-.046-.947.826-1.716 1.76-1.551m-3.258 2.536a2.52 2.52 0 0 1 1.386.874c1.308 1.632.132 4.08-1.958 4.08l-.572-.066a2.53 2.53 0 0 1-1.386-.875C8.734 11.938 9.91 9.49 12 9.49Z"/></symbol>
<symbol id="i-bell" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M13.574 3.138c1.471.212 3.001.973 4.142 1.911c5.493 4.52 3.787 13.389-3 15.534a9.1 9.1 0 0 1-4.089.314A9 9 0 0 1 4.653 17.2a9 9 0 0 1-1.374-2.968c-.032-.126-.164-.622-.157-.868c.018-.615.618-1.087 1.219-.955c.271.06.517.205.78.292l.603.164c.426.092.84.134 1.276.136a6.03 6.03 0 0 0 4.777-2.37a6.04 6.04 0 0 0 .924-5.509c-.174-.526-.496-1.003-.153-1.534q.105-.162.263-.277c.225-.162.491-.212.763-.173M6.996 9.314v.046c-.454.332-.876.644-1.185 1.132l-.285.504h-.051l-.285-.504c-.31-.488-.733-.798-1.186-1.132v-.046c.454-.331.876-.643 1.186-1.131l.284-.504h.052l.285.504c.309.487.73.802 1.185 1.131M8.56 2.808l.382.708c.257.423.574.808.94 1.141c.311.283.682.483.999.745v.072c-.317.262-.688.462-.999.745a5.2 5.2 0 0 0-.94 1.141l-.382.709l-.06.016l-.06-.016l-.382-.709a5.2 5.2 0 0 0-.939-1.141c-.311-.283-.683-.483-1-.745v-.072c.317-.262.689-.461 1-.745c.365-.333.682-.718.939-1.141l.382-.708l.06-.017Z"/></symbol>
<symbol id="i-target" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="m14.589 2.34l-2.124 2.124c-.246.261-.218.244-.422.537c-1.397.035-2.722.378-3.898 1.155a7.1 7.1 0 0 0-2.283 2.476a7.05 7.05 0 0 0-.761 4.562a7 7 0 0 0 1.387 3.121c3.093 3.947 9.235 3.447 11.65-.947c.584-1.062.831-2.208.861-3.411c.293-.204.275-.176.537-.422l2.124-2.124c.315 1.348.435 2.689.232 4.067c-.806 5.44-5.937 9.217-11.37 8.414a10.03 10.03 0 0 1-5.593-2.821a10.03 10.03 0 0 1-2.821-5.593c-.803-5.433 2.974-10.565 8.414-11.37c1.378-.203 2.719-.083 4.067.232m-2.998 7.24c-.344.344-.738.67-.945 1.123c-.634 1.383.474 2.954 1.989 2.825c.79-.068 1.254-.588 1.784-1.119l2.562.005c-.112.841-.331 1.614-.802 2.33a5.03 5.03 0 0 1-2.21 1.853c-3.697 1.585-7.678-1.687-6.865-5.617a5.03 5.03 0 0 1 1.758-2.873c.819-.66 1.696-.952 2.724-1.089Zm7.53-4.701h1.828l.237.028c.789.191.979 1.106.47 1.679l-3.535 3.535l-.152.125c-.17.113-.354.158-.555.168H15l-1.828 1.828c-.152.133-.256.209-.454.261a1.01 1.01 0 0 1-1.254-.968c0-.278.114-.502.293-.707L13.586 9V6.586c.01-.201.055-.385.168-.555l.125-.152l3.535-3.536c.573-.509 1.487-.319 1.679.47l.028.237Z"/></symbol>
<symbol id="i-fire" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="m14.995 6.287l.731-1.475c.588.588 1.189 1.161 1.727 1.796a18.4 18.4 0 0 1 1.98 2.837c1.378 2.435 2.018 4.997 1.224 7.753a6.23 6.23 0 0 1-3.4 3.974c-1.305.608-2.709.774-4.123.93c.966-.606 1.47-1.253 1.866-2.329c.386-1.05.293-2.043-.217-3.039c-.408-.797-1.069-1.428-1.484-2.222c-.333-.637-.527-1.359-.752-2.033c-1.001.626-2.021 1.226-2.881 2.046c-1.495 1.426-2.321 3.237-1.51 5.248c.174.429.417.823.712 1.18c.38.458.83.81 1.327 1.13c-1.376-.152-2.445-.334-3.675-1.019c-3.214-1.79-4.599-5.347-3.014-8.739c.528-1.13 1.311-2.125 2.2-2.993l1.139-1.051q.67-.662 1.243-1.407c.78-1.013 1.448-2.152 1.784-3.394c.157-.58.307-1.635.383-2.093c.439.263 1.391.81 1.897 1.177c1.36.988 2.199 2.191 2.843 3.723"/></symbol>
<symbol id="i-cal" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M3 12h18v7c-.017.43-.129.83-.386 1.181c-.385.526-.973.793-1.614.819H5c-1.146-.046-1.954-.854-2-2Zm14-7h2c1.146.046 1.954.854 2 2v3H3V7c.046-1.146.854-1.954 2-2h2V4a1.04 1.04 0 0 1 .22-.625c.51-.637 1.568-.401 1.754.396L9 4v1h6V4a1.04 1.04 0 0 1 .22-.625c.51-.637 1.568-.401 1.754.396L17 4Z"/></symbol>
<symbol id="i-gear" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="M15.181 2.537c.473.083 1.105.412 1.526.637q.61.326 1.169.733c.441.32.874.631 1.021 1.179c.091.337.021.662.025 1.005c.008.579.149 1.154.439 1.658a3.4 3.4 0 0 0 1.217 1.21c.522.31.978.438 1.206 1.064c.11.301.162.918.179 1.106l.037.87c0 .507-.049 1.22-.148 1.72a1.53 1.53 0 0 1-.673 1.004c-.316.204-.662.33-.965.562a3.3 3.3 0 0 0-.853.964a3.4 3.4 0 0 0-.439 1.658c-.004.343.066.668-.025 1.005a1.5 1.5 0 0 1-.26.529c-.183.235-.561.504-.761.65c-.738.537-1.571 1.01-2.439 1.301c-.811.272-1.126-.076-1.78-.443a3.4 3.4 0 0 0-1.657-.45c-.582 0-1.151.166-1.657.45c-.654.367-.969.715-1.78.443c-.868-.291-1.701-.764-2.439-1.301c-.2-.145-.578-.415-.761-.65a1.5 1.5 0 0 1-.26-.529c-.091-.337-.021-.662-.025-1.005a3.4 3.4 0 0 0-.439-1.658a3.4 3.4 0 0 0-1.217-1.209c-.642-.381-1.109-.486-1.275-1.321C2.049 13.22 2 12.505 2 11.999s.049-1.221.147-1.72c.083-.415.317-.773.674-1.003c.317-.204.662-.33.965-.563c.343-.263.636-.589.853-.964c.29-.504.431-1.079.439-1.658c.005-.452-.082-.854.126-1.278c.259-.527 1.016-.994 1.491-1.292q.588-.369 1.221-.653c.356-.159.751-.353 1.156-.352c.518 0 .843.293 1.271.533a3.35 3.35 0 0 0 2.088.421a3.5 3.5 0 0 0 1.226-.421c.529-.296.867-.627 1.524-.512m-3.588 6.489a3 3 0 0 0-1.714.852c-2.018 2.017-.295 5.475 2.528 5.094a3 3 0 0 0 1.714-.852c2.018-2.017.295-5.475-2.528-5.094"/></symbol>
<symbol id="i-bond" viewBox="0 0 24 24" fill="currentColor"><path fill="currentColor" d="m11.618 16.5l-.209.416l3.014 1.004l4.63-2.315l.319-.128c.421-.132.88-.126 1.298.014c.771.257 1.735 1.223 1.157 2.072a1 1 0 0 1-.312.294l-4.491 2.694a5 5 0 0 1-.888.42l-.471.143l-2.292.574c-.56.123-1.113.181-1.686.126c-.431-.041-.694-.109-1.108-.234l-4.014-1.338c-.771.838-1.453.803-2.565.758c-1.146-.046-1.954-.854-2-2v-4c.039-.969.692-1.814 1.676-1.974c.32-.052 1.248-.029 1.324-.026c.633.024 1.112.275 1.543.727l2.231-.835a4.3 4.3 0 0 1 2.374-.135l4.171 1.042c1.063.325 1.422 1.646.53 2.36c-.292.233-.648.327-1.015.341ZM4 15v4h1v-4ZM16 3.468c.392-.209.757-.38 1.203-.441c1.995-.274 3.6 1.456 3.778 3.341c.207 2.18-1.415 3.772-3.094 4.877c-.508.335-1.243.866-1.887.866s-1.379-.531-1.887-.866c-1.679-1.105-3.301-2.697-3.094-4.877c.178-1.885 1.783-3.615 3.778-3.341c.446.061.811.232 1.203.441"/></symbol>
</defs></svg>
<main>
<div class="offline" role="status">Can't reach PU. Make sure your phone is on the same Wi-Fi. It will reconnect by itself.</div>
<div class="top"><span class="net"><i></i><span id="net">Connecting</span></span><span id="wx"></span></div>
<div class="pu" id="pu"><img src="/pu.webp" width="600" height="824" alt="PU"><img class="shut" src="/shut.webp" width="600" height="824" alt=""></div>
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
<label class="card row"><span class="tile"><svg><use href="#i-bell"/></svg></span><span><b>Quiet mode</b><small id="qtxt">No reminders for an hour</small></span><span class="sw"><input type="checkbox" id="quiet" onchange="quiet(this.checked)" aria-label="Quiet mode"><span></span></span></label>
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
<details class="card"><summary><span class="tile"><svg><use href="#i-gear"/></svg></span>Settings<svg><use href="#i-down"/></svg></summary>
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
