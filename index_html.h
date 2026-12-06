// File ini dibuat otomatis dari index.html oleh gen_html.py. Jangan edit langsung.
#pragma once
#include <pgmspace.h>
const char INDEX_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="id">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="color-scheme" content="light dark">
<title>Pakan Mencit</title>
<meta name="author" content="Electrical Workshop">
<style>
:root{
  --bg:#E3E8EB;--surface:#F5F7F8;--ink:#1B2430;--steel:#5A6775;--rule:#C2CBD2;
  --act:#1F4FA8;--act-strong:#173E86;--act-ink:#FFFFFF;--act-soft:#DAE3F4;
  --card:#F1CC3F;--card-ink:#2B240C;--card-rule:rgba(43,36,12,.26);--card-soft:rgba(43,36,12,.68);
  --pellet:#B5844A;--ok:#2B6B47;--ok-soft:#DCEDE2;
  --warn:#8C4A00;--warn-soft:#F6E4CC;--bad:#B3261E;--bad-soft:#F5DCD9;
  --focus:#0A58D0;
  --f-num:"DIN Alternate","Bahnschrift SemiCondensed","Bahnschrift","DIN Condensed","Roboto Condensed","sans-serif-condensed","Arial Narrow",system-ui,sans-serif;
  --f-body:system-ui,-apple-system,"Segoe UI",Roboto,"Helvetica Neue",sans-serif;
  --nav-h:64px;
}
@media (prefers-color-scheme:dark){
  :root{
    --bg:#121820;--surface:#19212A;--ink:#E2E8ED;--steel:#97A5B2;--rule:#2B3641;
    --act:#86A9EE;--act-strong:#A6C0F3;--act-ink:#0B1730;--act-soft:#1D2B44;
    --card:#D8B632;--card-ink:#221C05;--card-rule:rgba(34,28,5,.3);--card-soft:rgba(34,28,5,.72);
    --pellet:#C89459;--ok:#7FC79C;--ok-soft:#183325;
    --warn:#F0B067;--warn-soft:#352612;--bad:#FF8E84;--bad-soft:#3B1C19;
    --focus:#8CB8FF;
  }
}
*{box-sizing:border-box}
html{-webkit-text-size-adjust:100%}
body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.5 var(--f-body)}
h1,h2,h3{margin:0;font-family:var(--f-num);font-weight:600;line-height:1.15;letter-spacing:.005em}
h1{font-size:1.5625rem}
h2{font-size:1.25rem}
h3{font-size:1rem}
p{margin:0}
a{color:var(--act)}
button,input,select{font:inherit;color:inherit}
:focus-visible{outline:3px solid var(--focus);outline-offset:2px}
[hidden]{display:none!important}
.num{font-family:var(--f-num);font-variant-numeric:tabular-nums}
.muted{color:var(--steel)}
.small{font-size:.875rem}
.sr{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0);white-space:nowrap}

/* ---------- Kerangka aplikasi ---------- */
.app{min-height:100vh}
.rail{position:fixed;left:0;right:0;bottom:0;z-index:5;display:grid;grid-template-columns:repeat(4,1fr);background:var(--surface);border-top:1px solid var(--rule);padding-bottom:env(safe-area-inset-bottom)}
.brand{display:none}
.rail a{display:flex;flex-direction:column;align-items:center;justify-content:center;gap:2px;min-height:var(--nav-h);color:var(--steel);text-decoration:none;font-size:.75rem;font-weight:600;position:relative}
.rail a svg{width:24px;height:24px}
.rail a[aria-current=page]{color:var(--act)}
.rail a[aria-current=page]::before{content:"";position:absolute;top:0;left:28%;right:28%;height:3px;border-radius:0 0 3px 3px;background:var(--act)}
.rail .dot{position:absolute;top:12px;right:calc(50% - 18px);width:8px;height:8px;border-radius:50%;background:var(--warn)}
.main{padding:0 16px calc(var(--nav-h) + 24px + env(safe-area-inset-bottom));max-width:1120px}
.bar{display:flex;flex-wrap:wrap;align-items:center;justify-content:space-between;gap:8px 16px;padding:16px 0 14px}
.bar h1{outline:none}
.chips{display:flex;flex-wrap:wrap;gap:6px}
.chip{display:inline-flex;align-items:center;gap:6px;padding:3px 10px 3px 8px;border-radius:999px;background:var(--surface);border:1px solid var(--rule);font-size:.8125rem;color:var(--steel);max-width:100%}
.chip svg{width:14px;height:14px;flex:none}
.chip span{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.chip.ok{color:var(--ok)}
.chip.bad{color:var(--bad);border-color:currentColor}
.credit{margin-top:32px;padding-top:16px;border-top:1px solid var(--rule);text-align:center;font-size:.8125rem;color:var(--steel)}
.credit strong{color:var(--ink);font-weight:600}
.view{animation:viewIn .22s ease-out}
@keyframes viewIn{from{opacity:0;transform:translateY(6px)}to{opacity:1;transform:none}}

@media (min-width:900px){
  .app{display:grid;grid-template-columns:232px 1fr}
  .rail{position:sticky;top:0;height:100vh;display:flex;flex-direction:column;gap:2px;padding:20px 12px;border-top:0;border-right:1px solid var(--rule)}
  .brand{display:flex;align-items:center;gap:10px;padding:0 10px 22px;font-family:var(--f-num);font-weight:600;font-size:1.125rem}
  .brand svg{width:30px;height:30px;color:var(--act)}
  .rail a{flex-direction:row;justify-content:flex-start;gap:12px;min-height:46px;padding:0 12px;border-radius:8px;font-size:.9375rem}
  .rail a:hover{background:var(--bg);color:var(--ink)}
  .rail a[aria-current=page]{background:var(--act-soft);color:var(--act)}
  .rail a[aria-current=page]::before{display:none}
  .rail .dot{position:static;margin-left:auto}
  .main{padding:8px 32px 48px}
  .bar{padding:20px 0 18px}
}

/* ---------- Tombol & input ---------- */
.btn{display:inline-flex;align-items:center;justify-content:center;gap:8px;min-height:44px;padding:8px 16px;border-radius:8px;border:1px solid var(--rule);background:var(--surface);cursor:pointer;font-weight:600;text-decoration:none;color:var(--ink)}
.btn:hover{border-color:var(--steel)}
.btn svg{width:18px;height:18px;flex:none}
.btn.primary{background:var(--act);border-color:var(--act);color:var(--act-ink)}
.btn.primary:hover{background:var(--act-strong);border-color:var(--act-strong)}
.btn.danger{color:var(--bad);border-color:currentColor;background:transparent}
.btn.stop{background:var(--bad);border-color:var(--bad);color:#fff}
.btn:disabled{opacity:.45;cursor:not-allowed}
.btn.big{min-height:52px;padding:10px 22px;font-size:1.0625rem}
.row{display:flex;flex-wrap:wrap;gap:8px;align-items:center}
label.f{display:block;font-size:.875rem;font-weight:600;margin-bottom:4px}
input[type=number],input[type=text],input[type=password],input[type=time],select{width:100%;min-height:44px;padding:8px 10px;border:1px solid var(--rule);border-radius:8px;background:var(--surface)}
input:hover,select:hover{border-color:var(--steel)}
.hint{font-size:.8125rem;color:var(--steel);margin-top:4px}
.form-grid{display:grid;grid-template-columns:1fr;gap:14px}
@media (min-width:560px){.form-grid{grid-template-columns:1fr 1fr}}
.switch{display:inline-flex;align-items:center;gap:10px;cursor:pointer;min-height:44px;position:relative}
.switch input{position:absolute;opacity:0;width:1px;height:1px}
.switch .track{width:44px;height:26px;border-radius:999px;background:var(--rule);position:relative;flex:none;transition:background .2s}
.switch .track::after{content:"";position:absolute;top:3px;left:3px;width:20px;height:20px;border-radius:50%;background:#fff;box-shadow:0 1px 2px rgba(0,0,0,.25);transition:transform .2s}
.switch input:checked+.track{background:var(--act)}
.switch input:checked+.track::after{transform:translateX(18px)}
.switch input:focus-visible+.track{outline:3px solid var(--focus);outline-offset:2px}

/* ---------- Beranda: adegan 3D + kartu kandang ---------- */
.hero{display:grid;grid-template-columns:1fr;gap:14px;margin-bottom:20px}
@media (min-width:1000px){.hero{grid-template-columns:minmax(0,1.55fr) minmax(300px,1fr);align-items:stretch}}
.scene{position:relative;height:300px;border-radius:12px;background:var(--surface);border:1px solid var(--rule);overflow:hidden;touch-action:pan-y;user-select:none;-webkit-user-select:none}
@media (min-width:600px){.scene{height:360px}}
@media (min-width:1000px){.scene{height:auto;min-height:400px}}
.scene canvas{position:absolute;inset:0;width:100%;height:100%;cursor:grab;display:block}
.scene.grab canvas{cursor:grabbing}
.scene-hint{position:absolute;left:14px;top:10px;font-size:.8125rem;color:var(--steel);pointer-events:none;transition:opacity .4s}
.scene-hint.gone{opacity:0}
.scene-btn{position:absolute;right:10px;bottom:10px;min-height:36px;padding:4px 12px;border-radius:999px;border:1px solid var(--rule);background:var(--surface);color:var(--ink);font-size:.8125rem;font-weight:600;cursor:pointer}
.scene-btn:hover{border-color:var(--steel)}
.scene-btn[aria-pressed=true]{background:var(--ink);color:var(--surface);border-color:var(--ink)}
.run{position:absolute;left:10px;right:10px;top:10px;display:none;align-items:center;gap:12px;flex-wrap:wrap;padding:10px 10px 10px 14px;border-radius:10px;background:var(--ink);color:var(--surface)}
.run.show{display:flex}
.run.show~.scene-hint,.scene:has(.run.show) .scene-hint{opacity:0}
.run strong{font-weight:600;font-size:.9375rem;flex:1 1 180px}
.run .bar2{flex:1 1 120px;height:6px;border-radius:3px;background:rgba(255,255,255,.2);overflow:hidden}
@media (prefers-color-scheme:dark){.run .bar2{background:rgba(0,0,0,.2)}}
.run .bar2>span{display:block;height:100%;background:var(--pellet);transform-origin:left;transform:scaleX(0);transition:transform .6s linear}

.cagecard{position:relative;background:var(--card);color:var(--card-ink);border-radius:6px;padding:26px 20px 18px;box-shadow:0 1px 0 rgba(0,0,0,.08),0 14px 28px -18px rgba(60,45,0,.55);display:flex;flex-direction:column}
.cagecard::before{content:"";position:absolute;top:9px;left:50%;width:30px;height:8px;margin-left:-15px;border-radius:4px;background:var(--bg);box-shadow:inset 0 1px 2px rgba(0,0,0,.25)}
.cc-head{display:flex;justify-content:space-between;align-items:baseline;gap:12px;padding-bottom:10px;border-bottom:2px solid var(--card-ink)}
.cc-head h2{font-size:1.375rem}
.cc-head span{font-size:.875rem;color:var(--card-soft)}
.cc-f{padding:12px 0;border-bottom:1px solid var(--card-rule)}
.cc-f:last-child{border-bottom:0;padding-bottom:0}
.cc-l{font-size:.8125rem;font-weight:600;color:var(--card-soft)}
.cc-big{font-family:var(--f-num);font-weight:700;font-size:3.75rem;line-height:1;letter-spacing:-.01em;margin:4px 0 6px;font-variant-numeric:tabular-nums}
.cc-mid{font-family:var(--f-num);font-weight:600;font-size:1.5rem;line-height:1.1;margin:2px 0 2px;font-variant-numeric:tabular-nums}
.cc-s{font-size:.875rem;color:var(--card-soft)}
.cc-two{display:grid;grid-template-columns:1fr 1fr;gap:0 16px}
.cc-two>.cc-f:first-child{border-right:1px solid var(--card-rule);padding-right:16px}
.cc-two>.cc-f{border-bottom:0}
.gauge{height:8px;border-radius:4px;background:var(--card-rule);overflow:hidden;margin:8px 0 6px}
.gauge>span{display:block;height:100%;background:var(--card-ink);transform-origin:left;transform:scaleX(0);transition:transform .5s}
.gauge.low>span{background:var(--bad)}
@media (min-width:1000px){.cc-big{font-size:4.5rem}}
@media (min-width:420px){.cc-mid{font-size:1.75rem}}

.notice{display:flex;gap:12px;align-items:center;flex-wrap:wrap;padding:12px 14px;margin-bottom:14px;border-radius:8px;background:var(--warn-soft);border-left:4px solid var(--warn)}
.notice svg{width:20px;height:20px;color:var(--warn);flex:none}
.notice p{flex:1 1 220px}

.home{display:grid;grid-template-columns:1fr;gap:0}
.home>section{padding:18px 0;border-top:1px solid var(--rule)}
@media (min-width:760px){
  .home{grid-template-columns:1.1fr 1fr;gap:0 32px}
  .home>section+section{border-left:1px solid var(--rule);padding-left:32px}
}
.home h2{margin-bottom:12px}
.stepper{display:inline-flex;align-items:stretch;border:1px solid var(--rule);border-radius:10px;overflow:hidden;background:var(--surface)}
.stepper button{width:52px;min-height:52px;border:0;background:transparent;cursor:pointer;font-size:1.5rem;line-height:1}
.stepper button:hover{background:var(--bg)}
.stepper output{min-width:76px;display:flex;align-items:center;justify-content:center;font-family:var(--f-num);font-size:1.75rem;font-weight:700;border-left:1px solid var(--rule);border-right:1px solid var(--rule)}
.feed-row{display:flex;flex-wrap:wrap;gap:12px;align-items:center;margin-bottom:10px}
.feed-row p{flex:1 1 120px}

/* ---------- Jadwal ---------- */
.lead{display:flex;flex-wrap:wrap;gap:8px 16px;align-items:center;justify-content:space-between;margin-bottom:14px}
.day24{position:relative;height:96px;margin:6px 0 22px;background:var(--surface);border:1px solid var(--rule);border-radius:10px}
.day24 .axis{position:absolute;left:14px;right:14px;bottom:28px;height:1px;background:var(--rule)}
.day24 .tick{position:absolute;bottom:6px;transform:translateX(-50%);font-size:.75rem;color:var(--steel);font-family:var(--f-num)}
.day24 .tick::before{content:"";position:absolute;left:50%;bottom:16px;width:1px;height:6px;background:var(--rule)}
.day24 .pin{position:absolute;bottom:0;width:10px;margin-left:-5px;border-radius:3px 3px 0 0;background:var(--pellet)}
.day24 .pin.dim{background:transparent;border:1.5px dashed var(--pellet);border-bottom:0}
.day24 .now{position:absolute;bottom:-4px;top:-38px;width:2px;margin-left:-1px;background:var(--act)}
.day24 .now span{position:absolute;top:-16px;left:-1px;font-size:.75rem;font-weight:600;color:var(--act);white-space:nowrap}
.sched{list-style:none;margin:0 0 16px;padding:0;border-top:1px solid var(--rule)}
.sched li{display:grid;grid-template-columns:1fr auto;gap:10px 12px;padding:14px 0;border-bottom:1px solid var(--rule)}
.sched li.off .times,.sched li.off .days{opacity:.55}
.sched .times{display:flex;flex-wrap:wrap;gap:10px;align-items:end}
.sched .times>div{width:160px}
.sched .times>div.p{width:96px}
.sched input[type=time],.sched input[type=number]{font-family:var(--f-num);font-size:1.25rem;font-weight:600;padding:6px 10px}
.days{grid-column:1/-1;display:flex;gap:4px;flex-wrap:wrap}
.days label{position:relative}
.days input{position:absolute;opacity:0;width:1px;height:1px}
.days span{display:inline-flex;align-items:center;justify-content:center;width:44px;height:40px;border-radius:8px;border:1px solid var(--rule);font-size:.8125rem;font-weight:600;cursor:pointer;color:var(--steel);background:var(--surface)}
.days input:checked+span{background:var(--act-soft);border-color:var(--act);color:var(--act)}
.days input:focus-visible+span{outline:3px solid var(--focus);outline-offset:2px}
.icon-btn{width:44px;height:44px;border-radius:8px;border:1px solid transparent;background:none;cursor:pointer;color:var(--steel);display:inline-flex;align-items:center;justify-content:center}
.icon-btn:hover{border-color:var(--rule);color:var(--bad)}
.icon-btn svg{width:20px;height:20px}
.dirty{color:var(--warn);font-size:.875rem;font-weight:600}
.empty{padding:28px 8px;text-align:center;color:var(--steel)}

/* ---------- Riwayat ---------- */
.logday{margin:18px 0 6px;font-size:.875rem;font-weight:600;color:var(--steel)}
.logday:first-child{margin-top:0}
.log{list-style:none;margin:0;padding:0;border-top:1px solid var(--rule)}
.log li{display:grid;grid-template-columns:64px 1fr auto;grid-template-areas:"t s r" "t p r";gap:0 12px;align-items:center;padding:10px 0;border-bottom:1px solid var(--rule)}
.log .lt{grid-area:t;font-family:var(--f-num);font-size:1.25rem;font-weight:600}
.log .ls{grid-area:s;font-weight:600}
.log .lp{grid-area:p;font-size:.875rem;color:var(--steel)}
.log .tag{grid-area:r}
@media (min-width:700px){
  .log li{grid-template-columns:72px 120px 1fr auto;grid-template-areas:"t s p r"}
  .log .lp{font-size:1rem;color:var(--ink)}
}
.tag{display:inline-block;padding:2px 10px;border-radius:999px;font-size:.75rem;font-weight:600;background:var(--ok-soft);color:var(--ok);white-space:nowrap}
.tag.warn{background:var(--warn-soft);color:var(--warn)}
.tag.bad{background:var(--bad-soft);color:var(--bad)}

/* ---------- Pengaturan ---------- */
.atur{display:grid;grid-template-columns:1fr;gap:20px}
.amenu{list-style:none;margin:0;padding:0;border-top:1px solid var(--rule)}
.amenu a{display:flex;align-items:center;gap:14px;padding:14px 4px;border-bottom:1px solid var(--rule);text-decoration:none;color:var(--ink)}
.amenu a>svg:first-child{width:22px;height:22px;color:var(--steel);flex:none}
.amenu a>span{flex:1;min-width:0}
.amenu b{display:block;font-weight:600}
.amenu small{display:block;color:var(--steel);font-size:.8125rem;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.amenu .chev{width:18px;height:18px;color:var(--steel);flex:none}
.amenu a[aria-current=page]{color:var(--act)}
.amenu a[aria-current=page]>svg:first-child{color:var(--act)}
.apanel h2{margin-bottom:4px}
.apanel>p.muted{margin-bottom:18px}
.apanel .body{display:grid;gap:18px}
.back{display:inline-flex;align-items:center;gap:6px;margin-bottom:12px;font-weight:600;text-decoration:none;min-height:44px}
.back svg{width:18px;height:18px}
.calib{background:var(--surface);border:1px solid var(--rule);border-radius:10px;padding:14px;display:grid;gap:12px}
.calib ol{margin:0;padding-left:20px;display:grid;gap:4px}
.subhead{padding-top:14px;border-top:1px solid var(--rule)}
.subhead h3{margin-bottom:4px}
@media (max-width:899px){
  .atur.in-sub .amenu{display:none}
  .atur:not(.in-sub) .apanels{display:none}
}
@media (min-width:900px){
  .atur{grid-template-columns:280px minmax(0,1fr);gap:36px;align-items:start}
  .amenu{position:sticky;top:20px}
  .back{display:none}
}

.toast{position:fixed;left:50%;bottom:calc(var(--nav-h) + 16px + env(safe-area-inset-bottom));transform:translate(-50%,16px);opacity:0;background:var(--ink);color:var(--surface);padding:12px 16px;border-radius:8px;max-width:calc(100% - 32px);transition:transform .2s,opacity .2s;pointer-events:none;z-index:9}
.toast.show{transform:translate(-50%,0);opacity:1}
.toast.err{background:var(--bad);color:#fff}
@media (min-width:900px){.toast{bottom:24px;left:calc(50% + 116px)}}
@media (prefers-reduced-motion:reduce){*{transition:none!important;animation:none!important}}
</style>
</head>
<body>
<svg width="0" height="0" style="position:absolute" aria-hidden="true">
  <symbol id="i-home" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linejoin="round"><path d="M5 4h9l-2.5 6h-4z"/><rect x="3" y="10" width="15" height="5" rx="2.5"/><path d="M18 12.5h2.5M16 15v3M14 20.5h4"/></symbol>
  <symbol id="i-cal" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><circle cx="12" cy="12" r="8.5"/><path d="M12 7v5l3.5 2"/></symbol>
  <symbol id="i-list" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M9 6h11M9 12h11M9 18h11"/><circle cx="4.5" cy="6" r="1"/><circle cx="4.5" cy="12" r="1"/><circle cx="4.5" cy="18" r="1"/></symbol>
  <symbol id="i-set" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M4 7h9M17 7h3M4 17h3M11 17h9"/><circle cx="15" cy="7" r="2"/><circle cx="9" cy="17" r="2"/></symbol>
  <symbol id="i-wifi" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M5 12.5a10 10 0 0 1 14 0M8.5 16a5 5 0 0 1 7 0M2 9a15 15 0 0 1 20 0"/><circle cx="12" cy="19.5" r="1" fill="currentColor"/></symbol>
  <symbol id="i-clock" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/></symbol>
  <symbol id="i-play" viewBox="0 0 24 24" fill="currentColor"><path d="M8 5.5v13a1 1 0 0 0 1.5.86l10.5-6.5a1 1 0 0 0 0-1.72L9.5 4.64A1 1 0 0 0 8 5.5z"/></symbol>
  <symbol id="i-stop" viewBox="0 0 24 24" fill="currentColor"><rect x="6" y="6" width="12" height="12" rx="2"/></symbol>
  <symbol id="i-plus" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M12 5v14M5 12h14"/></symbol>
  <symbol id="i-trash" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 7h16M10 11v6M14 11v6M6 7l1 12a2 2 0 0 0 2 2h6a2 2 0 0 0 2-2l1-12M9 7V4h6v3"/></symbol>
  <symbol id="i-alert" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M12 3 2 20h20L12 3z"/><path d="M12 10v4M12 17v.5"/></symbol>
  <symbol id="i-file" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 4v11M7 10l5 5 5-5M5 20h14"/></symbol>
  <symbol id="i-chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 6l6 6-6 6"/></symbol>
  <symbol id="i-back" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M15 6l-6 6 6 6"/></symbol>
  <symbol id="i-scale" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M4 18h16l-1.5-8h-13z"/><path d="M9 10V7a3 3 0 0 1 6 0v3"/></symbol>
  <symbol id="i-shield" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linejoin="round"><path d="M12 3 5 6v5c0 4.5 3 8 7 10 4-2 7-5.5 7-10V6z"/></symbol>
  <symbol id="i-chip" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><rect x="6" y="6" width="12" height="12" rx="2"/><path d="M9 3v3M15 3v3M9 18v3M15 18v3M3 9h3M3 15h3M18 9h3M18 15h3"/></symbol>
</svg>

<div class="app">
  <nav class="rail" aria-label="Halaman">
    <div class="brand"><svg aria-hidden="true"><use href="#i-home"/></svg><span>Pakan Mencit</span></div>
    <a href="#/beranda" data-nav="beranda"><svg aria-hidden="true"><use href="#i-home"/></svg>Beranda</a>
    <a href="#/jadwal" data-nav="jadwal"><svg aria-hidden="true"><use href="#i-cal"/></svg>Jadwal<i class="dot" id="navDirty" hidden></i></a>
    <a href="#/riwayat" data-nav="riwayat"><svg aria-hidden="true"><use href="#i-list"/></svg>Riwayat</a>
    <a href="#/atur" data-nav="atur"><svg aria-hidden="true"><use href="#i-set"/></svg>Pengaturan</a>
  </nav>

  <div class="main">
    <header class="bar">
      <h1 id="viewTitle" tabindex="-1">Beranda</h1>
      <div class="chips" aria-live="polite">
        <span class="chip" id="chipConn"><svg aria-hidden="true"><use href="#i-wifi"/></svg><span>Menghubungkan</span></span>
        <span class="chip" id="chipClock"><svg aria-hidden="true"><use href="#i-clock"/></svg><span class="num">--:--</span></span>
      </div>
    </header>

    <main>
      <!-- ================= BERANDA ================= -->
      <section class="view" id="v-beranda" aria-labelledby="viewTitle">
        <div class="hero">
          <div class="scene" id="scene">
            <canvas id="cv" tabindex="0" role="img" aria-label="Gambar 3D feeder"></canvas>
            <p class="scene-hint" id="sceneHint">Geser gambar untuk memutar</p>
            <button class="scene-btn" type="button" id="xrayBtn" aria-pressed="false">Lihat bagian dalam</button>
            <div class="run" id="running" role="status">
              <strong id="runLabel">Auger berputar</strong>
              <div class="bar2" aria-hidden="true"><span id="runBar"></span></div>
              <button class="btn stop" type="button" data-stop><svg aria-hidden="true"><use href="#i-stop"/></svg>Hentikan</button>
            </div>
          </div>

          <aside class="cagecard" aria-labelledby="cardName">
            <div class="cc-head"><h2 id="cardName">Rak Mencit</h2><span id="bandDate" class="num"></span></div>
            <div class="cc-f">
              <p class="cc-l">Pakan berikutnya</p>
              <p class="cc-big" id="nextTime">--:--</p>
              <p class="cc-s" id="nextInfo">Memuat jadwal</p>
            </div>
            <div class="cc-two">
              <div class="cc-f">
                <p class="cc-l">Hari ini</p>
                <p class="cc-mid" id="todayP">0</p>
                <p class="cc-s" id="todayG">kira-kira 0 g</p>
              </div>
              <div class="cc-f">
                <p class="cc-l">Stok hopper</p>
                <p class="cc-mid" id="stockG">0 g</p>
                <div class="gauge" id="stockMeter" role="meter" aria-label="Stok pakan" aria-valuemin="0" aria-valuemax="100" aria-valuenow="0"><span></span></div>
                <p class="cc-s" id="stockInfo"></p>
              </div>
            </div>
            <div class="cc-f"><p class="cc-s" id="lastFeed">Belum ada pakan tercatat</p></div>
          </aside>
        </div>

        <div class="notice" id="timeNotice" hidden>
          <svg aria-hidden="true"><use href="#i-alert"/></svg>
          <p>Jam perangkat belum diatur, jadi jadwal belum bisa berjalan. Sambungkan ke WiFi berinternet atau samakan dengan jam HP/laptop ini.</p>
          <button class="btn" type="button" data-sync>Samakan jam</button>
        </div>
        <div class="notice" id="stockNotice" hidden>
          <svg aria-hidden="true"><use href="#i-alert"/></svg>
          <p id="stockNoticeText">Stok pakan hampir habis.</p>
        </div>

        <div class="home">
          <section aria-labelledby="hManual">
            <h2 id="hManual">Beri pakan sekarang</h2>
            <div class="feed-row">
              <div class="stepper" role="group" aria-label="Jumlah porsi">
                <button type="button" id="pMinus" aria-label="Kurangi porsi">&minus;</button>
                <output id="pVal" aria-live="polite">1</output>
                <button type="button" id="pPlus" aria-label="Tambah porsi">+</button>
              </div>
              <p class="muted" id="pEst">1 porsi, kira-kira 2 g</p>
            </div>
            <div class="row">
              <button class="btn primary big" type="button" id="feedBtn"><svg aria-hidden="true"><use href="#i-play"/></svg>Beri pakan</button>
              <button class="btn danger" type="button" data-stop><svg aria-hidden="true"><use href="#i-stop"/></svg>Hentikan</button>
            </div>
            <p class="hint">Tombol FLASH di board juga memberi 1 porsi, dan menghentikan auger bila ditekan saat berputar.</p>
          </section>

          <section aria-labelledby="hStock">
            <h2 id="hStock">Isi ulang hopper</h2>
            <p class="muted small" style="margin-bottom:12px">Stok dihitung dari porsi yang keluar, jadi catat setiap kali hopper diisi.</p>
            <button class="btn primary" type="button" id="refillFull" style="margin-bottom:14px">Hopper diisi penuh</button>
            <label class="f" for="refillG">Atau tulis isi hopper sekarang (gram)</label>
            <div class="row">
              <input type="number" id="refillG" min="0" step="1" inputmode="decimal" style="flex:1 1 120px;width:auto">
              <button class="btn" type="button" id="refillSet">Simpan stok</button>
            </div>
          </section>
        </div>
      </section>

      <!-- ================= JADWAL ================= -->
      <section class="view" id="v-jadwal" aria-labelledby="viewTitle" hidden>
        <div class="lead">
          <p class="muted" style="flex:1 1 260px">Auger berjalan otomatis pada jam dan hari yang dipilih. Batang menunjukkan jumlah porsi.</p>
          <label class="switch"><input type="checkbox" id="schedOn"><span class="track"></span><span>Jadwal aktif</span></label>
        </div>
        <div class="day24" id="day24" aria-hidden="true"></div>
        <ul class="sched" id="schedList"></ul>
        <div class="row" style="justify-content:space-between">
          <div class="row">
            <button class="btn" type="button" id="schedAdd"><svg aria-hidden="true"><use href="#i-plus"/></svg>Tambah jadwal</button>
            <button class="btn primary" type="button" id="schedSave">Simpan jadwal</button>
          </div>
          <span class="dirty" id="schedDirty" hidden>Ada perubahan yang belum disimpan</span>
        </div>
      </section>

      <!-- ================= RIWAYAT ================= -->
      <section class="view" id="v-riwayat" aria-labelledby="viewTitle" hidden>
        <div class="lead">
          <p class="muted" style="flex:1 1 260px">40 pemberian terakhir, tersimpan di perangkat.</p>
          <div class="row">
            <a class="btn" href="/api/log.csv" download><svg aria-hidden="true"><use href="#i-file"/></svg>Unduh CSV</a>
            <button class="btn danger" type="button" id="logClear">Hapus riwayat</button>
          </div>
        </div>
        <div id="logBody"><p class="empty">Memuat riwayat</p></div>
      </section>

      <!-- ================= PENGATURAN ================= -->
      <section class="view" id="v-atur" aria-labelledby="viewTitle" hidden>
        <div class="atur" id="atur">
          <ul class="amenu">
            <li><a href="#/atur/kalibrasi" data-sub="kalibrasi"><svg aria-hidden="true"><use href="#i-scale"/></svg><span><b>Kalibrasi auger</b><small id="sumCal"></small></span><svg class="chev" aria-hidden="true"><use href="#i-chev"/></svg></a></li>
            <li><a href="#/atur/batas" data-sub="batas"><svg aria-hidden="true"><use href="#i-shield"/></svg><span><b>Batas dan hopper</b><small id="sumLim"></small></span><svg class="chev" aria-hidden="true"><use href="#i-chev"/></svg></a></li>
            <li><a href="#/atur/waktu" data-sub="waktu"><svg aria-hidden="true"><use href="#i-clock"/></svg><span><b>Waktu</b><small id="sumTime"></small></span><svg class="chev" aria-hidden="true"><use href="#i-chev"/></svg></a></li>
            <li><a href="#/atur/wifi" data-sub="wifi"><svg aria-hidden="true"><use href="#i-wifi"/></svg><span><b>WiFi</b><small id="sumWifi"></small></span><svg class="chev" aria-hidden="true"><use href="#i-chev"/></svg></a></li>
            <li><a href="#/atur/perangkat" data-sub="perangkat"><svg aria-hidden="true"><use href="#i-chip"/></svg><span><b>Perangkat</b><small id="sumDev"></small></span><svg class="chev" aria-hidden="true"><use href="#i-chev"/></svg></a></li>
          </ul>

          <div class="apanels">
            <div class="apanel" id="a-kalibrasi" hidden>
              <a class="back" href="#/atur"><svg aria-hidden="true"><use href="#i-back"/></svg>Pengaturan</a>
              <h2>Kalibrasi auger</h2>
              <p class="muted">Atur berapa lama auger berputar untuk satu porsi, lalu ukur gramnya.</p>
              <div class="body">
                <div class="calib">
                  <h3>Hitung gram per porsi</h3>
                  <ol class="small">
                    <li>Taruh wadah di timbangan, tepat di bawah corong.</li>
                    <li>Jalankan 5 porsi. Porsi ini tidak dihitung ke jatah harian.</li>
                    <li>Tulis berat pakan yang keluar.</li>
                  </ol>
                  <div><button class="btn" type="button" id="calRun">Jalankan 5 porsi</button></div>
                  <label class="f" for="calG" style="margin:0">Berat hasil 5 porsi (gram)</label>
                  <div class="row">
                    <input type="number" id="calG" min="0" step="0.1" inputmode="decimal" style="flex:1 1 120px;width:auto">
                    <button class="btn primary" type="button" id="calApply">Pakai hasil ini</button>
                  </div>
                </div>
                <div class="form-grid">
                  <div><label class="f" for="c_portionMs">Lama putar per porsi (ms)</label><input type="number" id="c_portionMs" min="200" max="20000" step="50"></div>
                  <div><label class="f" for="c_gpp">Gram per porsi</label><input type="number" id="c_gpp" min="0.05" step="0.05"></div>
                  <div><label class="f" for="c_speed">Kecepatan servo (%)</label><input type="number" id="c_speed" min="10" max="100" step="5"></div>
                  <div><label class="f" for="c_dir">Arah putar</label><select id="c_dir"><option value="1">Normal</option><option value="-1">Dibalik</option></select></div>
                  <div><label class="f" for="c_stopUs">Titik diam servo (µs)</label><input type="number" id="c_stopUs" min="1300" max="1700" step="5"><p class="hint">Ubah bila servo masih bergerak pelan saat berhenti. Biasanya 1500.</p></div>
                </div>
                <div class="subhead">
                  <label class="switch"><input type="checkbox" id="c_antiJam"><span class="track"></span><span>Anti-macet: putar balik sebentar secara berkala</span></label>
                </div>
                <div class="form-grid">
                  <div><label class="f" for="c_jamFwdMs">Maju tiap (ms)</label><input type="number" id="c_jamFwdMs" min="300" max="10000" step="50"></div>
                  <div><label class="f" for="c_jamRevMs">Mundur selama (ms)</label><input type="number" id="c_jamRevMs" min="50" max="2000" step="50"></div>
                </div>
                <div><button class="btn primary" type="button" data-save="portionMs,gpp,speed,dir,stopUs,antiJam,jamFwdMs,jamRevMs">Simpan kalibrasi</button></div>
                <div class="subhead">
                  <h3>Tes motor</h3>
                  <p class="small muted" style="margin-bottom:10px">Untuk mengisi ulir setelah hopper diisi, atau membuang sumbatan. Tidak dicatat di riwayat.</p>
                  <div class="row">
                    <button class="btn" type="button" data-jog="1">Maju 2 detik</button>
                    <button class="btn" type="button" data-jog="-1">Mundur 1 detik</button>
                  </div>
                </div>
              </div>
            </div>

            <div class="apanel" id="a-batas" hidden>
              <a class="back" href="#/atur"><svg aria-hidden="true"><use href="#i-back"/></svg>Pengaturan</a>
              <h2>Batas dan hopper</h2>
              <p class="muted">Mencegah pakan berlebih bila jadwal salah atur, dan menentukan kapan peringatan stok muncul.</p>
              <div class="body">
                <div class="form-grid">
                  <div><label class="f" for="c_maxPortions">Maksimal porsi sekali beri</label><input type="number" id="c_maxPortions" min="1" max="50"></div>
                  <div><label class="f" for="c_dailyMax">Batas porsi per hari</label><input type="number" id="c_dailyMax" min="0" max="1000"><p class="hint">0 berarti tanpa batas.</p></div>
                  <div><label class="f" for="c_hopperCap">Kapasitas hopper (g)</label><input type="number" id="c_hopperCap" min="10" step="1"></div>
                  <div><label class="f" for="c_lowStock">Peringatan stok di bawah (g)</label><input type="number" id="c_lowStock" min="0" step="1"></div>
                </div>
                <div class="row">
                  <button class="btn primary" type="button" data-save="maxPortions,dailyMax,hopperCap,lowStock">Simpan batas</button>
                  <button class="btn danger" type="button" id="resetCounters">Nol-kan penghitung porsi</button>
                </div>
              </div>
            </div>

            <div class="apanel" id="a-waktu" hidden>
              <a class="back" href="#/atur"><svg aria-hidden="true"><use href="#i-back"/></svg>Pengaturan</a>
              <h2>Waktu</h2>
              <p class="muted" id="timeSrc">Jam belum diatur.</p>
              <div class="body">
                <div class="form-grid">
                  <div><label class="f" for="c_tzMin">Zona waktu</label>
                    <select id="c_tzMin"><option value="420">WIB (UTC+7)</option><option value="480">WITA (UTC+8)</option><option value="540">WIT (UTC+9)</option><option value="0">UTC</option></select></div>
                </div>
                <div class="row">
                  <button class="btn primary" type="button" data-save="tzMin">Simpan zona waktu</button>
                  <button class="btn" type="button" data-sync>Samakan dengan jam perangkat ini</button>
                </div>
              </div>
            </div>

            <div class="apanel" id="a-wifi" hidden>
              <a class="back" href="#/atur"><svg aria-hidden="true"><use href="#i-back"/></svg>Pengaturan</a>
              <h2>WiFi</h2>
              <p class="muted" id="wifiInfo"></p>
              <div class="body">
                <div class="form-grid">
                  <div><label class="f" for="w_ssid">Nama WiFi</label><input type="text" id="w_ssid" list="w_list" autocomplete="off" autocapitalize="off"><datalist id="w_list"></datalist></div>
                  <div><label class="f" for="w_pass">Kata sandi</label><input type="password" id="w_pass" autocomplete="off"></div>
                </div>
                <div class="row">
                  <button class="btn" type="button" id="wScan">Cari jaringan</button>
                  <button class="btn primary" type="button" id="wSave">Simpan dan mulai ulang</button>
                </div>
                <p class="hint">Hotspot perangkat tetap menyala, jadi dashboard selalu bisa dibuka lewat 192.168.4.1.</p>
              </div>
            </div>

            <div class="apanel" id="a-perangkat" hidden>
              <a class="back" href="#/atur"><svg aria-hidden="true"><use href="#i-back"/></svg>Pengaturan</a>
              <h2>Perangkat</h2>
              <p class="muted" id="devInfo"></p>
              <div class="body">
                <div><label class="f" for="c_devName">Nama rak / kandang</label><input type="text" id="c_devName" maxlength="31"><p class="hint">Tampil di kartu kandang dan nama tab browser.</p></div>
                <div class="row">
                  <button class="btn primary" type="button" data-save="devName">Simpan nama</button>
                  <button class="btn" type="button" id="restartBtn">Mulai ulang perangkat</button>
                </div>
              </div>
            </div>
          </div>
        </div>
      </section>
    </main>
    <footer class="credit">Dibuat oleh <strong>Electrical Workshop</strong></footer>
  </div>
</div>
<div class="toast" id="toast" role="status" aria-live="polite"></div>

<script>
const $=s=>document.querySelector(s), $$=s=>document.querySelectorAll(s);
const DAYS=['Min','Sen','Sel','Rab','Kam','Jum','Sab'];
const DAYS_FULL=['Minggu','Senin','Selasa','Rabu','Kamis','Jumat','Sabtu'];
const SRC=['Web','Jadwal','Tombol','Kalibrasi'];
const RES=[['Selesai',''],['Dihentikan','warn'],['Ditolak: batas harian','bad'],['Ditolak','bad']];
const TZN={420:'WIB (UTC+7)',480:'WITA (UTC+8)',540:'WIT (UTC+9)',0:'UTC'};
let S=null, C=null, sched=[], dirty=false, portions=1, lastLogKey='', pollT=null, offline=false;
const clamp=(v,a,b)=>Math.max(a,Math.min(b,v));

async function api(path,body){
  const o=body===undefined?{}:{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)};
  const r=await fetch(path,o);
  const j=await r.json().catch(()=>({}));
  if(!r.ok) throw new Error(j.error||('Perangkat membalas '+r.status));
  return j;
}
let toastT;
function toast(msg,err){const t=$('#toast');t.textContent=msg;t.className='toast show'+(err?' err':'');clearTimeout(toastT);toastT=setTimeout(()=>t.className='toast',3500)}
async function act(fn,okMsg){try{await fn();if(okMsg)toast(okMsg);poll(true)}catch(e){toast(e.message,true)}}

const pad=n=>String(n).padStart(2,'0');
const fmtG=g=>(g<10?g.toFixed(1):Math.round(g))+' g';
const fmtN=p=>{const v=Math.round(p*10)/10;return Number.isInteger(v)?String(v):v.toFixed(1)};
const fmtP=p=>fmtN(p)+' porsi';
const tz=()=>S?S.tzMin:(C?C.tzMin:420);
function local(epoch){return new Date((epoch+tz()*60)*1000)}
function hm(epoch){const d=local(epoch);return pad(d.getUTCHours())+':'+pad(d.getUTCMinutes())}
function fmtTime(epoch,withDate){const d=local(epoch);const t=pad(d.getUTCHours())+':'+pad(d.getUTCMinutes());if(!withDate)return t;return d.getUTCDate()+'/'+(d.getUTCMonth()+1)+' '+t}
function fmtDur(s){const h=Math.floor(s/3600),m=Math.floor(s%3600/60);if(h>=24)return Math.floor(h/24)+' hari '+(h%24)+' jam';if(h)return h+' jam '+m+' menit';if(m)return m+' menit';return 'kurang dari 1 menit'}
const dayKey=epoch=>{const d=local(epoch);return d.getUTCFullYear()*400+d.getUTCMonth()*32+d.getUTCDate()};

/* =================== Adegan 3D (canvas, tanpa library) ===================
   Model mengikuti alat asli: depan = +x (lubang keluar pakan), belakang = -x (servo).
   Hopper kuning polos, tutup hitam bertab, kotak elektronik + USB-C
   di belakang hopper, servo vertikal + horn putih, tabung auger hitam, base plate. */
const Scene=(()=>{
  const cv=$('#cv'), g=cv.getContext('2d'), box=$('#scene'), xbtn=$('#xrayBtn');
  const RM=matchMedia('(prefers-reduced-motion: reduce)');
  const D=7, Ln=(()=>{const l=[0.35,0.85,0.5],n=Math.hypot(...l);return l.map(v=>v/n)})();
  // Warna bahan (tetap, mengikuti filamen asli)
  const YEL='#F0C11C', BLK='#2C3137', WHT='#E7E3D8', HOLE='#0C0E11', AUG='#D9D6CC';
  // Geometri
  const AY=0.35, TR=0.17, TX0=-0.74, TX1=0.56;           // sumbu & tabung auger
  const HX0=-0.45, HX1=0.55, HZ=0.5, HYB=0.86, HYT=1.78;  // badan hopper
  const NX=0.05, NY=0.6, NHW=0.17;                         // leher corong
  const OX=0.8;                                            // muka depan blok keluar
  let W=0,H=0,F=1,yaw=0.62,pitch=0.34,phase=0,spin=0,target=0,fill=0,fillT=0,xr=0,xrT=0,xrOn=false,feeding=false,pour=false;
  let raf=0,last=0,parts=[],drag=null,spawn=0,col={},list=[],cyw=1,syw=0,cp=1,sp=0;
  const dots=[...Array(60)].map(()=>[Math.random()*2-1,Math.random()*2-1,0.8+Math.random()*0.4]);

  function rgb(h){h=h.replace('#','');if(h.length===3)h=h.split('').map(c=>c+c).join('');const n=parseInt(h,16);return [n>>16&255,n>>8&255,n&255]}
  function rgba(h,a,k){k=k===undefined?1:k;const c=rgb(h).map(v=>clamp(Math.round(v*k),0,255));return 'rgba('+c[0]+','+c[1]+','+c[2]+','+a+')'}
  function colors(){const cs=getComputedStyle(document.documentElement);['ink','steel','rule','pellet','surface'].forEach(k=>col[k]=cs.getPropertyValue('--'+k).trim()||'#888')}
  const sh=(h,a,lo,hi)=>l=>rgba(h,a,lo+hi*l);

  function view(p){const x=p[0]-0.02,y=p[1]-0.9,z=p[2];const x1=x*cyw-z*syw,z1=x*syw+z*cyw;return [x1,y*cp-z1*sp,y*sp+z1*cp]}
  function scr(v){const d=D-v[2];return [W/2+v[0]*F/d,H/2-v[1]*F/d,d]}
  const S2=p=>scr(view(p));
  function poly(pts,fill,stroke,lw){
    const v=pts.map(view),a=v[0],b=v[1],c=v[2];
    const u=[b[0]-a[0],b[1]-a[1],b[2]-a[2]],w=[c[0]-a[0],c[1]-a[1],c[2]-a[2]];
    const n=[u[1]*w[2]-u[2]*w[1],u[2]*w[0]-u[0]*w[2],u[0]*w[1]-u[1]*w[0]],nl=Math.hypot(n[0],n[1],n[2])||1;
    const lit=Math.abs((n[0]*Ln[0]+n[1]*Ln[1]+n[2]*Ln[2])/nl);
    const s=v.map(scr);let dep=0;s.forEach(q=>dep+=q[2]);
    const it={k:0,s,d:dep/s.length,f:typeof fill==='function'?fill(lit):fill,st:stroke,lw:lw||1};
    list.push(it);return it;
  }
  function line(a,b,stroke,lw){const s=[S2(a),S2(b)];list.push({k:1,s,d:(s[0][2]+s[1][2])/2,st:stroke,lw})}
  function over(it,pts,f){(it.over=it.over||[]).push({s:pts.map(S2),f})}
  // kotak: urutan muka [z0,z1,x0,x1,atas,bawah]
  function cube(x0,x1,y0,y1,z0,z1,fill,stroke){
    return [
      poly([[x0,y0,z0],[x1,y0,z0],[x1,y1,z0],[x0,y1,z0]],fill,stroke),
      poly([[x0,y0,z1],[x1,y0,z1],[x1,y1,z1],[x0,y1,z1]],fill,stroke),
      poly([[x0,y0,z0],[x0,y0,z1],[x0,y1,z1],[x0,y1,z0]],fill,stroke),
      poly([[x1,y0,z0],[x1,y0,z1],[x1,y1,z1],[x1,y1,z0]],fill,stroke),
      poly([[x0,y1,z0],[x1,y1,z0],[x1,y1,z1],[x0,y1,z1]],fill,stroke),
      poly([[x0,y0,z0],[x1,y0,z0],[x1,y0,z1],[x0,y0,z1]],fill,stroke)];
  }
  // persegi panjang bulat 2D -> dipetakan ke bidang muka
  function rr(cu,cv,hu,hv,r,n){n=n||5;const o=[],c=[[cu+hu-r,cv+hv-r,0],[cu-hu+r,cv+hv-r,1],[cu-hu+r,cv-hv+r,2],[cu+hu-r,cv-hv+r,3]];
    c.forEach(([x,y,q])=>{for(let i=0;i<=n;i++){const a=(q+i/n)*Math.PI/2;o.push([x+r*Math.cos(a),y+r*Math.sin(a)])}});return o}
  const onX=(X,pts)=>pts.map(([u,v])=>[X,v,u]), onZ=(Z,pts)=>pts.map(([u,v])=>[u,v,Z]), onY=(Y,pts)=>pts.map(([u,v])=>[u,Y,v]);
  function cylX(x0,x1,r,n,fill,stroke,ringStroke){
    for(let i=0;i<n;i++){const a0=i/n*Math.PI*2,a1=(i+1)/n*Math.PI*2,c0=Math.cos(a0),s0=Math.sin(a0),c1=Math.cos(a1),s1=Math.sin(a1);
      poly([[x0,AY+r*c0,r*s0],[x1,AY+r*c0,r*s0],[x1,AY+r*c1,r*s1],[x0,AY+r*c1,r*s1]],fill,stroke,.6);
      if(ringStroke)[x0,x1].forEach(x=>line([x,AY+r*c0,r*s0],[x,AY+r*c1,r*s1],ringStroke,1.2));}
  }

  function build(){
    const edge=rgba(col.steel,.4), blk=sh(BLK,1,.72,.75), hopA=1-0.74*xr;
    // lantai: grid
    for(let i=-6;i<=6;i++){const z=i*0.25,a=.55-Math.abs(i)*.075;line([-1.8,0,z],[1.9,0,z],rgba(col.steel,Math.max(.05,a*.45)),1)}
    for(let i=-7;i<=7;i++){const x=i*0.27,a=.55-Math.abs(i)*.06;line([x,0,-1.5],[x,0,1.5],rgba(col.steel,Math.max(.05,a*.4)),1)}
    list.forEach(it=>it.d+=100);
    poly([[-1.3,0,-.62],[0.95,0,-.62],[0.95,0,.62],[-1.3,0,.62]],rgba(col.ink,.07),null).d+=99;
    // base plate + 4 lubang baut
    const bp=cube(-1.2,-0.2,0,0.03,-0.52,0.52,blk,edge);
    [[-1.12,-.44],[-1.12,.44],[-.28,-.44],[-.28,.44]].forEach(([x,z])=>over(bp[4],onY(0.031,rr(x,z,.028,.028,.028)),HOLE));
    // dudukan belakang (bearing)
    cube(-0.62,-0.5,0.03,0.58,-0.21,0.21,blk,edge);
    // servo vertikal + sirip dudukan
    cube(-1.08,-0.82,0.1,0.64,-0.19,0.19,blk,edge);
    cube(-0.86,-0.81,0.04,0.7,-0.25,0.25,blk,edge);
    // kabel servo (oranye, merah, coklat) ke kotak elektronik
    [['#E8892B',0.04],['#C8352C',0.08],['#6E4224',0.12]].forEach(([c,z])=>{
      const pts=[[-0.95,0.64,z],[-0.97,0.76,z+.02],[-0.93,0.88,z+.03],[-0.86,0.94,z+.03]];
      for(let i=0;i<3;i++)line(pts[i],pts[i+1],c,2.2)});
    // horn servo putih (ikut berputar)
    const hx=-0.79;
    over(poly(onX(hx,rr(0,AY,.055,.055,.055,4)),WHT,rgba(col.steel,.5)),onX(hx-.001,rr(0,AY,.015,.015,.015,3)),'#9b978d');
    for(const off of [0,Math.PI]){const a=phase+off,ca=Math.cos(a),sa=Math.sin(a),px=-sa*.022,py=ca*.022;
      poly([[hx-.003,AY+py,px],[hx-.003,AY+sa*.15+py,ca*.15+px],[hx-.003,AY+sa*.15-py,ca*.15-px],[hx-.003,AY-py,-px]].map(p=>[p[0],p[1],p[2]]),WHT,rgba(col.steel,.5))}
    // tabung auger (hitam, tembus saat x-ray)
    cylX(TX0,TX1,TR,20,sh(BLK,1-0.8*xr,.72,.75),rgba(col.steel,.12+.2*xr),rgba(col.steel,.45));
    // poros + ulir (hanya terlihat saat tembus)
    if(xr>0.02){
      const metal=sh(AUG,Math.min(1,xr*1.3),.6,.5);
      for(let i=0;i<8;i++){const a0=i/8*Math.PI*2,a1=(i+1)/8*Math.PI*2,r=.03;
        poly([[TX0-.05,AY+r*Math.cos(a0),r*Math.sin(a0)],[TX1,AY+r*Math.cos(a0),r*Math.sin(a0)],[TX1,AY+r*Math.cos(a1),r*Math.sin(a1)],[TX0-.05,AY+r*Math.cos(a1),r*Math.sin(a1)]],metal,null)}
      const P=0.3,xa=TX0+0.04,xb=TX1-0.04,steps=Math.round((xb-xa)/P*22),r0=.03,r1=.15;let prev=null;
      for(let i=0;i<=steps;i++){const x=xa+(xb-xa)*i/steps,th=Math.PI*2*(x-xa)/P+phase,c=Math.cos(th),s=Math.sin(th);
        const cur=[[x,AY+r0*c,r0*s],[x,AY+r1*c,r1*s]];
        if(prev){poly([prev[0],prev[1],cur[1],cur[0]],metal,null);line(prev[1],cur[1],rgba(col.ink,.35*xr),1)}
        prev=cur}
    }
    // blok keluaran depan + lubang
    const fb=cube(0.52,OX,0,0.62,-0.25,0.25,blk,edge);
    over(fb[3],onX(OX+.001,rr(0,AY,.11,.11,.11,6)),HOLE);
    over(fb[3],onX(OX+.002,rr(0.05,AY+.04,.012,.012,.012,2)),'#C8352C');
    // leher corong (hitam)
    const nf=sh(BLK,1-0.7*xr,.72,.75);
    for(let i=0;i<16;i++){const a0=i/16*Math.PI*2,a1=(i+1)/16*Math.PI*2,r0=.1,r1=.14;
      poly([[NX+r0*Math.cos(a0),AY+TR-.01,r0*Math.sin(a0)],[NX+r0*Math.cos(a1),AY+TR-.01,r0*Math.sin(a1)],[NX+r1*Math.cos(a1),NY+.02,r1*Math.sin(a1)],[NX+r1*Math.cos(a0),NY+.02,r1*Math.sin(a0)]],nf,null)}
    // isi pakan di hopper
    let fy=0;
    if(fill>0.004){
      fy=NY+fill*(HYT-0.05-NY);
      const pel=sh(col.pellet,1,.6,.45), hwAt=y=>y>=HYB?HZ*.97:(NHW+(HZ-NHW)*(y-NY)/(HYB-NY))*.97;
      const quad=(y0,y1,w0,w1)=>{const c=[[1,1],[1,-1],[-1,-1],[-1,1]];for(let i=0;i<4;i++){const a=c[i],b=c[(i+1)%4];
        poly([[NX+a[0]*w0,y0,a[1]*w0],[NX+b[0]*w0,y0,b[1]*w0],[NX+b[0]*w1,y1,b[1]*w1],[NX+a[0]*w1,y1,a[1]*w1]],pel,null)}};
      const yA=Math.min(fy,HYB);quad(NY,yA,hwAt(NY),hwAt(yA));
      if(fy>HYB)quad(HYB,fy,hwAt(HYB),hwAt(fy));
      const w=hwAt(fy),top=poly([[NX+w,fy,w],[NX+w,fy,-w],[NX-w,fy,-w],[NX-w,fy,w]],l=>rgba(col.pellet,1,.95+.15*l),null);
      top.dots=dots.map(q=>[S2([NX+q[0]*w*.9,fy+.002,q[1]*w*.9]),q[2]]);
    }
    // hopper kuning: corong bawah + badan
    const yf=sh(YEL,hopA,.7,.4), ye=rgba(YEL,Math.max(.35,hopA),.62);
    const c4=[[HX1,HZ],[HX1,-HZ],[HX0,-HZ],[HX0,HZ]], n4=[[1,1],[1,-1],[-1,-1],[-1,1]];
    for(let i=0;i<4;i++){const a=c4[i],b=c4[(i+1)%4],na=n4[i],nb=n4[(i+1)%4];
      poly([[a[0],HYB,a[1]],[b[0],HYB,b[1]],[NX+nb[0]*NHW,NY,nb[1]*NHW],[NX+na[0]*NHW,NY,na[1]*NHW]],yf,ye,.8)}
    for(let i=0;i<4;i++){const a=c4[i],b=c4[(i+1)%4];(poly([[a[0],HYB,a[1]],[b[0],HYB,b[1]],[b[0],HYT,b[1]],[a[0],HYT,a[1]]],yf,ye,.8))}
    // tutup hitam bertab
    const lidF=sh(BLK,1-0.65*xr,.72,.75);
    cube(HX0-.02,HX1+.03,HYT,HYT+.075,-HZ-.025,HZ+.025,lidF,edge);
    cube(HX1+.03,HX1+.1,HYT,HYT+.075,-.15,.15,lidF,edge);
    // kotak elektronik di belakang hopper + USB-C + baut
    const eb=cube(-0.93,HX0,0.94,1.7,-0.48,0.48,blk,edge);
    over(eb[1],onZ(0.481,rr(-0.69,1.2,.1,.04,.04,4)),'#111316');
    over(eb[1],onZ(0.482,rr(-0.69,1.2,.06,.012,.012,2)),'#5b6470');
    [[-.4,1.0],[.4,1.0],[-.4,1.64],[.4,1.64]].forEach(([z,y])=>over(eb[2],onX(-0.931,rr(z,y,.025,.025,.025,3)),HOLE));
    // butiran pakan yang keluar
    parts.forEach(p=>{const s=S2(p.p);list.push({k:2,s:[s],d:s[2]-(p.rest?0.02:0.3),r:0.026*F/s[2],f:rgba(col.pellet,p.a,p.k)})});
  }
  function paint(){
    list.sort((a,b)=>b.d-a.d);
    const path=s=>{g.beginPath();g.moveTo(s[0][0],s[0][1]);for(let i=1;i<s.length;i++)g.lineTo(s[i][0],s[i][1]);g.closePath()};
    for(const it of list){
      if(it.k===2){g.beginPath();g.arc(it.s[0][0],it.s[0][1],Math.max(1.2,it.r),0,Math.PI*2);g.fillStyle=it.f;g.fill();continue}
      if(it.k===1){g.beginPath();g.moveTo(it.s[0][0],it.s[0][1]);g.lineTo(it.s[1][0],it.s[1][1]);g.strokeStyle=it.st;g.lineWidth=it.lw;g.lineCap='round';g.stroke();continue}
      path(it.s);
      if(it.f){g.fillStyle=it.f;g.fill()}
      if(it.st){g.strokeStyle=it.st;g.lineWidth=it.lw;g.stroke()}
      if(it.over)it.over.forEach(o=>{path(o.s);g.fillStyle=o.f;g.fill()});
      if(it.dots)it.dots.forEach(([s,k])=>{g.beginPath();g.arc(s[0],s[1],Math.max(1,0.022*F/s[2]),0,Math.PI*2);g.fillStyle=rgba(col.pellet,1,.6*k);g.fill()});
    }
  }
  function draw(){
    if(!W)return;
    cyw=Math.cos(yaw);syw=Math.sin(yaw);cp=Math.cos(pitch);sp=Math.sin(pitch);
    g.clearRect(0,0,W,H);list=[];build();paint();
  }
  function tick(t){
    raf=0;const dt=last?Math.min(0.05,(t-last)/1000):0.016;last=t;
    spin+=(target-spin)*Math.min(1,dt*5);phase-=spin*dt;
    fill+=(fillT-fill)*Math.min(1,dt*3.2);
    xr+=(xrT-xr)*Math.min(1,dt*4);
    if(pour){spawn+=dt*20;while(spawn>=1&&parts.length<140){spawn--;parts.push({p:[OX+.02,AY-.06+Math.random()*.08,(Math.random()-.5)*.14],v:[0.35+Math.random()*.35,-0.1,(Math.random()-.5)*.35],rest:0,a:1,k:.75+Math.random()*.35})}}
    parts.forEach(p=>{
      if(p.rest){p.rest+=dt;if(p.rest>1.8)p.a=Math.max(0,p.a-dt*1.4);return}
      p.v[1]-=7.5*dt;for(let i=0;i<3;i++)p.p[i]+=p.v[i]*dt;
      if(p.p[1]<=0.02){p.p[1]=0.015+Math.random()*.015;p.rest=0.001}
    });
    parts=parts.filter(p=>p.a>0.02);
    draw();
    if(Math.abs(spin)>0.02||target||parts.length||Math.abs(fillT-fill)>0.002||Math.abs(xrT-xr)>0.003||drag)raf=requestAnimationFrame(tick);else last=0;
  }
  function kick(){if(!raf){last=0;raf=requestAnimationFrame(tick)}}
  function resize(){
    const r=box.getBoundingClientRect();if(!r.width)return;
    const dpr=Math.min(2,window.devicePixelRatio||1);W=r.width;H=r.height;
    cv.width=Math.round(W*dpr);cv.height=Math.round(H*dpr);g.setTransform(dpr,0,0,dpr,0,0);
    F=Math.min(W/3.5,H/2.85)*D;colors();draw();
  }
  function setX(){xrT=(xrOn||feeding)?1:0;xbtn.setAttribute('aria-pressed',xrOn);if(RM.matches){xr=xrT;draw()}else kick()}
  function set(o){
    fillT=clamp(o.fill,0,1);feeding=!!o.spin;
    const still=RM.matches;
    target=still?0:o.spin*3.4;pour=!still&&o.spin>0;
    if(still){fill=fillT;spin=0}
    setX();
    cv.setAttribute('aria-label','Gambar 3D alat pakan: hopper terisi '+Math.round(fillT*100)+'%'+(o.spin?', auger sedang berputar':', auger diam'));
  }
  xbtn.onclick=()=>{xrOn=!xrOn;setX()};
  const hint=$('#sceneHint');
  cv.addEventListener('pointerdown',e=>{drag={x:e.clientX,y:e.clientY};try{cv.setPointerCapture(e.pointerId)}catch(_){}box.classList.add('grab');hint.classList.add('gone');kick()});
  cv.addEventListener('pointermove',e=>{if(!drag)return;yaw+=(e.clientX-drag.x)*0.009;pitch=clamp(pitch+(e.clientY-drag.y)*0.006,0.06,1.1);drag={x:e.clientX,y:e.clientY};if(!raf)draw()});
  const up=()=>{drag=null;box.classList.remove('grab')};
  cv.addEventListener('pointerup',up);cv.addEventListener('pointercancel',up);
  cv.addEventListener('dblclick',()=>{yaw=0.62;pitch=0.34;draw()});
  cv.addEventListener('keydown',e=>{const k={ArrowLeft:[-.15,0],ArrowRight:[.15,0],ArrowUp:[0,-.1],ArrowDown:[0,.1]}[e.key];if(!k)return;e.preventDefault();yaw+=k[0];pitch=clamp(pitch+k[1],0.06,1.1);hint.classList.add('gone');draw()});
  if(window.ResizeObserver)new ResizeObserver(resize).observe(box);else addEventListener('resize',resize);
  matchMedia('(prefers-color-scheme: dark)').addEventListener?.('change',()=>{colors();draw()});
  return {set,resize,_view:(y,p,x)=>{yaw=y;pitch=p;if(x!==undefined){xrOn=x;xr=x?1:0}draw()}};
})();

/* =================== Navigasi halaman =================== */
const TITLES={beranda:'Beranda',jadwal:'Jadwal',riwayat:'Riwayat',atur:'Pengaturan'};
const WIDE=matchMedia('(min-width:900px)');
let route={v:'beranda',sub:null};
function parseHash(){
  const p=(location.hash||'').replace(/^#\/?/,'').split('/');
  const v=TITLES[p[0]]?p[0]:'beranda';
  return {v,sub:v==='atur'&&p[1]&&$('#a-'+p[1])?p[1]:null};
}
function go(){
  const prev=route.v;route=parseHash();
  $$('.view').forEach(el=>el.hidden=el.id!=='v-'+route.v);
  $$('[data-nav]').forEach(a=>a.dataset.nav===route.v?a.setAttribute('aria-current','page'):a.removeAttribute('aria-current'));
  if(route.v==='atur'){
    const sub=route.sub||(WIDE.matches?'kalibrasi':null);
    $('#atur').classList.toggle('in-sub',!!route.sub);
    $$('.apanel').forEach(p=>p.hidden=p.id!=='a-'+sub);
    $$('[data-sub]').forEach(a=>a.dataset.sub===sub?a.setAttribute('aria-current','page'):a.removeAttribute('aria-current'));
  }
  $('#viewTitle').textContent=TITLES[route.v];
  if(prev!==route.v||route.sub){window.scrollTo(0,0);$('#viewTitle').focus({preventScroll:true})}
  if(route.v==='beranda')Scene.resize();
  if(route.v==='riwayat')loadLog();
}
addEventListener('hashchange',go);
WIDE.addEventListener?.('change',go);

/* =================== Tampilan status =================== */
function render(){
  document.title=S.name+' | Pakan Mencit';
  $('#cardName').textContent=S.name;
  const cc=$('#chipConn');
  if(offline){cc.className='chip bad';cc.lastElementChild.textContent='Perangkat tidak terjangkau'}
  else if(S.wifi.sta){cc.className='chip ok';cc.lastElementChild.textContent=S.wifi.ssid+' ('+S.wifi.rssi+' dBm)'}
  else{cc.className='chip';cc.lastElementChild.textContent='Hotspot '+S.wifi.ap}
  const ck=$('#chipClock');
  if(S.timeValid){ck.className='chip';ck.lastElementChild.textContent=fmtTime(S.time)}
  else{ck.className='chip bad';ck.lastElementChild.textContent='Jam belum diatur'}
  if(S.timeValid){const d=local(S.time);$('#bandDate').textContent=DAYS_FULL[d.getUTCDay()]+', '+d.getUTCDate()+'/'+(d.getUTCMonth()+1)+'/'+d.getUTCFullYear()}
  else $('#bandDate').textContent='';
  $('#timeNotice').hidden=S.timeValid;

  if(S.paused){$('#nextTime').textContent='Jeda';$('#nextInfo').textContent='Jadwal otomatis dimatikan. Aktifkan lagi di halaman Jadwal.'}
  else if(!S.timeValid){$('#nextTime').textContent='--:--';$('#nextInfo').textContent='Menunggu jam perangkat'}
  else if(S.next){$('#nextTime').textContent=pad(S.next.h)+':'+pad(S.next.m);$('#nextInfo').textContent='Dalam '+fmtDur(S.next.in)+', '+S.next.p+' porsi (kira-kira '+fmtG(S.next.p*S.gpp)+')'}
  else{$('#nextTime').textContent='--:--';$('#nextInfo').textContent='Belum ada jadwal aktif'}

  $('#todayP').textContent=fmtN(S.today)+(S.dailyMax?' / '+S.dailyMax:'')+' porsi';
  $('#todayG').textContent='kira-kira '+fmtG(S.today*S.gpp);
  $('#lastFeed').textContent=S.last?'Pakan terakhir keluar '+fmtTime(S.last,true):'Belum ada pakan tercatat';

  const pct=clamp(S.stock/S.cap,0,1), low=S.stock<=S.low;
  $('#stockG').textContent=fmtG(S.stock);
  const m=$('#stockMeter');m.classList.toggle('low',low);m.firstElementChild.style.transform='scaleX('+pct+')';m.setAttribute('aria-valuenow',Math.round(pct*100));
  $('#stockInfo').textContent=Math.round(pct*100)+'%, cukup untuk '+Math.floor(S.stock/S.gpp)+' porsi';
  $('#stockNotice').hidden=!low;
  $('#stockNoticeText').textContent=S.stock<=0?'Hopper kosong menurut perhitungan. Isi ulang lalu tekan "Hopper diisi penuh".':'Stok pakan tinggal '+fmtG(S.stock)+'. Isi ulang hopper lalu catat di bawah.';

  const f=S.feed, run=$('#running');run.classList.toggle('show',!!f.active);
  let spin=0;
  if(f.active&&!offline){
    const d=f.dir||1;spin=f.reversing?-1:d;
    $('#runLabel').textContent=(f.jog?(d<0?'Tes motor: mundur':'Tes motor: maju'):(f.reversing?'Anti-macet: putar balik':'Memberi '+f.req+' porsi ('+SRC[f.src].toLowerCase()+')'))+', '+Math.round(f.progress*100)+'%';
    $('#runBar').style.transform='scaleX('+Math.min(1,f.progress)+')';
  }
  Scene.set({fill:pct,spin});
  $('#feedBtn').disabled=!!f.active;
  $$('[data-jog],#calRun').forEach(b=>b.disabled=!!f.active);
  if(portions>S.maxPortions){portions=S.maxPortions;renderStepper()}
  $('#schedOn').checked=!S.paused;

  $('#timeSrc').textContent=S.timeValid?(S.wifi.sta?'Jam disinkronkan otomatis lewat internet (NTP).':'Tanpa internet: jam berjalan dari sinkron terakhir dan hilang bila listrik padam.'):'Jam belum diatur. Samakan dengan jam HP/laptop ini atau sambungkan ke WiFi berinternet.';
  $('#wifiInfo').textContent=S.wifi.sta?'Tersambung ke '+S.wifi.ssid+', IP '+S.wifi.ip+'. Dashboard juga bisa dibuka di http://pakan.local':(S.wifi.ssid?'Belum tersambung ke '+S.wifi.ssid+'. Perangkat mencoba ulang tiap 3 menit.':'Belum ada WiFi tersimpan. Perangkat hanya bisa diakses lewat hotspot '+S.wifi.ap+'.');
  $('#devInfo').textContent='Firmware '+S.fw+', menyala '+fmtDur(S.uptime)+', memori bebas '+Math.round(S.heap/1024)+' KB, total pakan '+fmtP(S.total);
  renderSummary();renderDay();
}
function renderSummary(){
  if(C){
    $('#sumCal').textContent=C.portionMs+' ms per porsi, '+fmtG(C.gpp)+' per porsi';
    $('#sumLim').textContent='Maks '+C.maxPortions+' porsi sekali, '+(C.dailyMax?C.dailyMax+' per hari':'tanpa batas harian');
    $('#sumTime').textContent=(TZN[C.tzMin]||('UTC'+(C.tzMin>=0?'+':'')+C.tzMin/60))+(S&&!S.timeValid?', jam belum diatur':'');
    $('#sumDev').textContent=C.devName+(S?', firmware '+S.fw:'');
  }
  if(S)$('#sumWifi').textContent=S.wifi.sta?'Tersambung ke '+S.wifi.ssid:(S.wifi.ssid?'Mencoba '+S.wifi.ssid:'Hanya hotspot');
}

async function poll(force){
  clearTimeout(pollT);
  try{
    S=await api('/api/status');offline=false;render();
    const key=S.last+'|'+S.feed.active;
    if(force||key!==lastLogKey){lastLogKey=key;if(route.v==='riwayat'||force)loadLog()}
  }catch(e){offline=true;if(S)render();else{const cc=$('#chipConn');cc.className='chip bad';cc.lastElementChild.textContent='Perangkat tidak terjangkau'}}
  pollT=setTimeout(poll,S&&S.feed.active?700:3000);
}

/* =================== Riwayat =================== */
async function loadLog(){
  try{
    const L=await api('/api/log'), b=$('#logBody');
    if(!L.length){b.innerHTML='<p class="empty">Belum ada pakan tercatat. Riwayat muncul di sini setelah pemberian pertama.</p>';return}
    b.innerHTML='';
    const todayK=S&&S.timeValid?dayKey(S.time):null, yestK=S&&S.timeValid?dayKey(S.time-86400):null;
    let curK, ul;
    L.forEach(e=>{
      const k=e.t?dayKey(e.t):-1;
      if(k!==curK){
        curK=k;const h=document.createElement('h3');h.className='logday';
        if(k===-1)h.textContent='Saat jam belum diatur';
        else if(k===todayK)h.textContent='Hari ini';
        else if(k===yestK)h.textContent='Kemarin';
        else{const d=local(e.t);h.textContent=DAYS_FULL[d.getUTCDay()]+', '+d.getUTCDate()+'/'+(d.getUTCMonth()+1)}
        ul=document.createElement('ul');ul.className='log';b.appendChild(h);b.appendChild(ul);
      }
      const r=RES[e.res]||RES[3], li=document.createElement('li');
      const add=(cls,txt,tag)=>{const el=document.createElement(tag||'span');el.className=cls;el.textContent=txt;li.appendChild(el)};
      add('lt',e.t?hm(e.t):'--:--');
      add('ls',SRC[e.src]||'-');
      add('lp',fmtN(e.done)+' dari '+e.req+' porsi, kira-kira '+fmtG(e.done*(S?S.gpp:2)));
      add('tag '+r[1],r[0]);
      ul.appendChild(li);
    });
  }catch(e){}
}
$('#logClear').onclick=()=>{if(confirm('Hapus semua riwayat pakan? Unduh CSV dulu bila perlu disimpan.'))act(()=>api('/api/log/clear',{}),'Riwayat dihapus')};

/* =================== Pakan manual & stok =================== */
function renderStepper(){$('#pVal').textContent=portions;const g=portions*(S?S.gpp:2);$('#pEst').textContent=portions+' porsi, kira-kira '+fmtG(g)}
$('#pMinus').onclick=()=>{if(portions>1){portions--;renderStepper()}};
$('#pPlus').onclick=()=>{if(portions<(S?S.maxPortions:10)){portions++;renderStepper()}};
$('#feedBtn').onclick=()=>act(()=>api('/api/feed',{portions}),'Memberi '+portions+' porsi');
$$('[data-stop]').forEach(b=>b.onclick=()=>act(()=>api('/api/stop',{}),'Auger dihentikan'));
$('#refillFull').onclick=()=>act(()=>api('/api/refill',{}),'Stok dicatat penuh');
$('#refillSet').onclick=()=>{const g=parseFloat($('#refillG').value);if(isNaN(g)||g<0)return toast('Tulis isi hopper dalam gram, misalnya 150',true);act(()=>api('/api/refill',{grams:g}),'Stok dicatat '+fmtG(g))};

/* =================== Jadwal =================== */
function setDirty(v){dirty=v;$('#schedDirty').hidden=!v;$('#navDirty').hidden=!v;renderDay()}
function renderDay(){
  const el=$('#day24'), mp=S?S.maxPortions:10;
  let wd=-1,nowMin=-1;
  if(S&&S.timeValid){const d=local(S.time);wd=d.getUTCDay();nowMin=d.getUTCHours()*60+d.getUTCMinutes()}
  const pos=min=>'calc(14px + (100% - 28px) * '+(min/1440).toFixed(4)+')';
  let h='<div class="axis"></div>';
  [0,6,12,18,24].forEach(t=>h+='<span class="tick" style="left:'+pos(t*60)+'">'+pad(t)+'</span>');
  sched.forEach(s=>{if(!s.en)return;const today=wd<0||(s.d&(1<<wd));const ht=Math.round(12+42*Math.min(1,s.p/mp));
    h+='<span class="pin'+(today?'':' dim')+'" style="left:'+pos(s.h*60+s.m)+';bottom:28px;height:'+ht+'px" title="'+pad(s.h)+':'+pad(s.m)+', '+s.p+' porsi"></span>'});
  if(nowMin>=0)h+='<span class="now" style="left:'+pos(nowMin)+';top:22px;bottom:24px"><span>Sekarang</span></span>';
  el.innerHTML=h;
}
function renderSched(){
  const ul=$('#schedList');ul.innerHTML='';
  if(!sched.length){ul.innerHTML='<li class="empty" style="display:block">Belum ada jadwal. Tambahkan jam makan, misalnya 07:00 dan 17:00.</li>';renderDay();return}
  const mp=S?S.maxPortions:(C?C.maxPortions:10);
  sched.forEach((s,i)=>{
    const li=document.createElement('li');li.className=s.en?'':'off';
    const id='s'+i;
    li.innerHTML='<div class="times"><div><label class="f" for="'+id+'t">Jam</label><input type="time" id="'+id+'t" value="'+pad(s.h)+':'+pad(s.m)+'"></div>'+
      '<div class="p"><label class="f" for="'+id+'p">Porsi</label><input type="number" id="'+id+'p" min="1" max="'+mp+'" value="'+s.p+'"></div>'+
      '<label class="switch"><input type="checkbox" '+(s.en?'checked':'')+' data-en><span class="track"></span><span class="sr">Jadwal '+pad(s.h)+':'+pad(s.m)+' </span><span>Aktif</span></label></div>'+
      '<button class="icon-btn" type="button" aria-label="Hapus jadwal '+pad(s.h)+':'+pad(s.m)+'" data-del><svg><use href="#i-trash"/></svg></button>'+
      '<div class="days" role="group" aria-label="Hari">'+DAYS.map((d,k)=>'<label><input type="checkbox" data-day="'+k+'" '+(s.d&(1<<k)?'checked':'')+'><span>'+d+'</span></label>').join('')+'</div>';
    li.querySelector('input[type=time]').onchange=e=>{const [h,m]=e.target.value.split(':').map(Number);if(!isNaN(h)){s.h=h;s.m=m;setDirty(true)}};
    li.querySelector('input[type=number]').onchange=e=>{s.p=clamp(parseInt(e.target.value)||1,1,mp);e.target.value=s.p;setDirty(true)};
    li.querySelector('[data-en]').onchange=e=>{s.en=e.target.checked;li.className=s.en?'':'off';setDirty(true)};
    li.querySelectorAll('[data-day]').forEach(c=>c.onchange=()=>{const k=+c.dataset.day;s.d=c.checked?s.d|(1<<k):s.d&~(1<<k);setDirty(true)});
    li.querySelector('[data-del]').onclick=()=>{sched.splice(i,1);setDirty(true);renderSched()};
    ul.appendChild(li);
  });
  renderDay();
}
$('#schedAdd').onclick=()=>{if(sched.length>=8)return toast('Maksimal 8 jadwal',true);sched.push({en:true,h:12,m:0,p:2,d:127});setDirty(true);renderSched()};
$('#schedSave').onclick=()=>{
  if(sched.some(s=>s.en&&!s.d))return toast('Pilih minimal satu hari untuk setiap jadwal aktif',true);
  sched.sort((a,b)=>a.h*60+a.m-(b.h*60+b.m));
  act(async()=>{C=await api('/api/config',{sch:sched});sched=C.sch;setDirty(false);renderSched()},'Jadwal disimpan');
};
$('#schedOn').onchange=e=>act(()=>api('/api/config',{paused:!e.target.checked}),e.target.checked?'Jadwal diaktifkan':'Jadwal dijeda');
addEventListener('beforeunload',e=>{if(dirty){e.preventDefault();e.returnValue=''}});

/* =================== Pengaturan =================== */
function fillConfig(){
  Object.keys(C).forEach(k=>{const el=$('#c_'+k);if(!el)return;if(el.type==='checkbox')el.checked=!!C[k];else el.value=C[k]});
  $('#w_ssid').value=C.ssid||'';
  renderSummary();
}
$$('[data-save]').forEach(b=>b.onclick=()=>{
  const body={};
  b.dataset.save.split(',').forEach(k=>{const el=$('#c_'+k);if(el.type==='checkbox')body[k]=el.checked;else if(el.type==='text')body[k]=el.value.trim();else body[k]=Number(el.value)});
  act(async()=>{C=await api('/api/config',body);fillConfig()},'Pengaturan disimpan');
});
$$('[data-jog]').forEach(b=>b.onclick=()=>{const d=+b.dataset.jog;act(()=>api('/api/jog',{dir:d,ms:d>0?2000:1000}),d>0?'Auger maju 2 detik':'Auger mundur 1 detik')});
$('#calRun').onclick=()=>act(()=>api('/api/feed',{portions:5,calib:true}),'Kalibrasi: 5 porsi berjalan');
$('#calApply').onclick=()=>{const g=parseFloat($('#calG').value);if(!(g>0))return toast('Tulis berat hasil 5 porsi dalam gram',true);const gpp=Math.round(g/5*100)/100;$('#c_gpp').value=gpp;act(async()=>{C=await api('/api/config',{gpp});fillConfig()},'Gram per porsi diatur ke '+gpp+' g')};
$('#resetCounters').onclick=()=>{if(confirm('Nol-kan penghitung porsi hari ini dan total?'))act(()=>api('/api/counters/reset',{}),'Penghitung dinolkan')};
function syncTime(){act(()=>api('/api/time',{epoch:Math.floor(Date.now()/1000)}),'Jam perangkat disamakan')}
$$('[data-sync]').forEach(b=>b.onclick=syncTime);
$('#restartBtn').onclick=()=>{if(confirm('Mulai ulang perangkat? Auger yang sedang berputar akan dihentikan.'))act(()=>api('/api/restart',{}),'Perangkat dimulai ulang')};
$('#wScan').onclick=async()=>{
  const b=$('#wScan');b.disabled=true;b.textContent='Mencari...';
  try{for(let i=0;i<15;i++){const r=await api('/api/scan');if(r.nets){$('#w_list').innerHTML='';[...new Set(r.nets.map(n=>n.ssid))].forEach(s=>{const o=document.createElement('option');o.value=s;$('#w_list').appendChild(o)});toast(r.nets.length+' jaringan ditemukan. Pilih di kolom Nama WiFi.');break}await new Promise(res=>setTimeout(res,1000))}}
  catch(e){toast(e.message,true)}
  b.disabled=false;b.textContent='Cari jaringan';
};
$('#wSave').onclick=()=>{const ssid=$('#w_ssid').value.trim();if(!ssid)return toast('Tulis nama WiFi',true);act(()=>api('/api/wifi',{ssid,pass:$('#w_pass').value}),'Tersimpan. Perangkat mulai ulang, buka lagi dalam 10 detik.')};

/* =================== Mulai =================== */
go();
(async()=>{
  try{C=await api('/api/config');sched=C.sch||[];fillConfig();renderSched()}catch(e){$('#schedList').innerHTML='<li class="empty" style="display:block">Jadwal gagal dimuat. Periksa sambungan ke perangkat lalu muat ulang halaman.</li>'}
  await poll(true);
  // Perangkat tanpa internet: samakan jam otomatis dari browser
  if(S&&!S.timeValid)syncTime();
  renderStepper();
})();
</script>
</body>
</html>
)HTML";
