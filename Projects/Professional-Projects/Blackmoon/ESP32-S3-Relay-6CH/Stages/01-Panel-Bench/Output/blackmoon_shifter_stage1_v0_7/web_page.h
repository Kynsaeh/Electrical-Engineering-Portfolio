// web_page.h - the stage 1 gear selector test page, served from flash at "/".
// Stage 1 bench fixture only. Self-contained: no external fonts, scripts or
// styles, because the phone is on the board's own access point with no internet.
// Layout follows the faceplate: P alone on the left, R / N / D stacked.
#pragma once
#include <pgmspace.h>

static const char PAGE_HTML[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>Black Moon shifter</title>
<style>
:root{--bg:#141517;--panel:#1d1f23;--edge:#2b2e34;--chrome1:#d9dbdf;--chrome2:#8d9096;--ink:#e8e9ec;--mute:#9a9ea6;
--blue:#4f6cff;--P:#ff3b3b;--R:#ffd23b;--N:#ffffff;--D:#3bff6a;--ok:#3bff6a;--warn:#ffb13b;--bad:#ff3b3b;--mag:#ff3bff}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
body{margin:0;background:var(--bg);color:var(--ink);font:15px/1.4 system-ui,-apple-system,Segoe UI,Roboto,sans-serif;padding:12px 16px 40px}
h1{font-size:17px;margin:0;font-weight:600}
header{display:flex;align-items:center;justify-content:space-between;gap:8px;margin-bottom:12px}
.dot{display:inline-block;width:10px;height:10px;border-radius:50%;background:var(--bad);margin-right:6px;vertical-align:middle}
.dot.on{background:var(--ok)}
small,.mute{color:var(--mute)}
section{background:var(--panel);border:1px solid var(--edge);border-radius:14px;padding:12px;margin-bottom:12px}
section h2{font-size:12px;letter-spacing:.08em;text-transform:uppercase;color:var(--mute);margin:0 0 10px;font-weight:600}

/* --- faceplate --- */
.plate{display:grid;grid-template-columns:96px 120px;justify-content:center;gap:22px;align-items:center;padding:18px 8px 10px;
 background:radial-gradient(ellipse at 50% 30%,#2a2c31,#121316 70%);border-radius:18px}
.stack{display:flex;flex-direction:column;gap:8px;padding:8px;border-radius:70px;background:#0b0c0e;border:3px solid #55585e;box-shadow:inset 0 0 0 2px #17181b}
.key{position:relative;border:0;border-radius:16px;cursor:pointer;user-select:none;touch-action:manipulation;
 background:linear-gradient(160deg,var(--chrome1),var(--chrome2) 60%,#6c6f75);box-shadow:0 3px 0 #4a4d53,0 0 0 2px #2c2e33,inset 0 1px 0 #fff8;
 color:var(--blue);font-size:34px;font-weight:700;font-family:Georgia,"Times New Roman",serif;letter-spacing:.02em}
.key:active{transform:translateY(2px);box-shadow:0 1px 0 #4a4d53,0 0 0 2px #2c2e33}
.key.P{width:96px;height:150px;border-radius:26px;font-size:40px}
.key.R,.key.D{width:104px;height:64px;border-radius:52px}
.key.N{width:104px;height:64px;border-radius:14px;background:linear-gradient(160deg,#2a2b2e,#0d0d0f);color:#6f86ff;box-shadow:0 3px 0 #000,0 0 0 2px #45484e,inset 0 1px 0 #fff2}
.key.D::after{content:"";position:absolute;left:36px;right:36px;bottom:10px;height:3px;background:var(--blue);border-radius:2px}
.led{position:absolute;top:6px;right:8px;width:14px;height:14px;border-radius:50%;background:#2a2c30;box-shadow:inset 0 0 3px #000;transition:background .05s}
.key.P .led{top:8px;right:10px;width:16px;height:16px}
.led.solid{background:var(--c);box-shadow:0 0 10px 3px var(--c),inset 0 0 2px #fff8}
.led.blink{animation:blink .3s steps(1,end) infinite}
.led.pulse{animation:pulse .6s ease-in-out infinite}
@keyframes blink{0%{background:var(--c);box-shadow:0 0 10px 3px var(--c)}50%{background:#2a2c30;box-shadow:inset 0 0 3px #000}}
@keyframes pulse{0%,100%{background:#2a2c30;box-shadow:none}50%{background:var(--c);box-shadow:0 0 5px 1px var(--c);opacity:.5}}
.key.P .led{--c:var(--P)}.key.R .led{--c:var(--R)}.key.N .led{--c:var(--N)}.key.D .led{--c:var(--D)}

.rgb{display:flex;align-items:center;gap:8px;justify-content:center;margin-top:10px}
.rgb i{width:16px;height:16px;border-radius:50%;display:inline-block;background:#333;box-shadow:0 0 8px 2px #0000}
.modes{display:flex;flex-wrap:wrap;gap:8px;justify-content:center;margin-top:12px}
.btn{border:1px solid #3a3d44;background:#26292f;color:var(--ink);border-radius:10px;padding:9px 12px;font-size:14px;cursor:pointer;touch-action:manipulation}
.btn.sel{background:var(--blue);border-color:var(--blue);color:#fff}
.btn.warn{border-color:#6a4a13}
.btn:active{filter:brightness(1.25)}
.legend{font-size:12px;color:var(--mute);text-align:center;margin-top:10px}

/* --- physical inputs --- */
.phys{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
.pin{border:1px solid var(--edge);border-radius:10px;padding:8px;text-align:center;background:#16181c}
.pin b{display:block;font-size:20px}
.pin .st{display:inline-block;padding:2px 8px;border-radius:6px;font-size:12px;background:#2a2d33;color:var(--mute);margin:4px 0}
.pin.down{border-color:var(--ok);background:#12301c}.pin.down .st{background:var(--ok);color:#000;font-weight:700}
.pin.web{border-color:var(--blue)}.pin.web .st{background:var(--blue);color:#fff}
.pin small{display:block;font-size:11px}

/* --- status --- */
.grid{display:grid;grid-template-columns:1fr 1fr;gap:6px 12px;font-size:14px}
.grid div{display:flex;justify-content:space-between;border-bottom:1px dashed #2b2e34;padding:3px 0}
.grid span:last-child{font-weight:600;font-variant-numeric:tabular-nums}
.tag{padding:1px 8px;border-radius:6px;font-size:12px}
.t-ok{background:#12301c;color:var(--ok)}.t-warn{background:#3a2a0e;color:var(--warn)}.t-bad{background:#3a1212;color:var(--bad)}.t-mute{background:#2a2d33;color:var(--mute)}
.sim{display:flex;flex-wrap:wrap;gap:8px}

/* --- log --- */
pre{margin:0;background:#0c0d0f;border:1px solid var(--edge);border-radius:10px;padding:10px;font:12px/1.45 ui-monospace,Menlo,Consolas,monospace;
 max-height:260px;overflow:auto;white-space:pre-wrap;word-break:break-word;color:#cfd3da}
pre .w{color:#8fa0ff}pre .b{color:#ffd27a}pre .r{color:#ff8a8a}pre .g{color:#9df0b1}
.off{position:fixed;left:0;right:0;top:0;background:var(--bad);color:#fff;text-align:center;padding:6px;font-weight:600;display:none;z-index:9}
.off.show{display:block}
@media (max-width:360px){.plate{grid-template-columns:84px 110px;gap:14px}.key.P{width:84px}.key.R,.key.N,.key.D{width:96px}}
</style></head><body>
<div class="off" id="off">Lost the board. Still on WiFi "BlackMoon-Shifter"?</div>
<header><h1>Black Moon shifter <small id="fw"></small></h1><small><span class="dot" id="dot"></span><span id="clients"></span></small></header>

<section>
 <h2>Gear selector (presses go through the real button path)</h2>
 <div class="plate">
  <button class="key P" data-g="P">P<i class="led" id="ledP"></i></button>
  <div class="stack">
   <button class="key R" data-g="R">R<i class="led" id="ledR"></i></button>
   <button class="key N" data-g="N">N<i class="led" id="ledN"></i></button>
   <button class="key D" data-g="D">D<i class="led" id="ledD"></i></button>
  </div>
 </div>
 <div class="rgb"><i id="rgb"></i><small id="rgbtxt">board RGB</small></div>
 <div class="modes">
  <button class="btn sel" id="mHold" onclick="setMode('hold')">Hold 300 ms (sends)</button>
  <button class="btn" id="mTap" onclick="setMode('tap')">Tap 80 ms (must not send)</button>
  <button class="btn warn" onclick="press('ND')">N + D together (must cancel)</button>
 </div>
 <div class="legend">LED dots mirror the faceplate: solid = VCU confirmed, blink = armed or requested (the confirmed gear goes dark meanwhile), all four blinking = fault, all four pulsing = truth stale.</div>
</section>

<section>
 <h2>Physical switch inputs (live, read straight from the pins)</h2>
 <div class="phys" id="phys"></div>
 <div class="legend">Press a real switch: its tile must turn green while held and the count must go up. If the page press works and the switch tile never changes, the fault is in the bench wiring, not the firmware.</div>
</section>

<section>
 <h2>State</h2>
 <div class="grid" id="state"></div>
</section>

<section>
 <h2>Simulated VCU (same letters as the serial commands)</h2>
 <div class="sim">
  <button class="btn" onclick="cmd('r')">r: refuse next</button>
  <button class="btn" onclick="cmd('s')">s: toggle Start_Safe</button>
  <button class="btn" onclick="cmd('t')">t: toggle truth alive</button>
  <button class="btn" onclick="cmd('l')">l: cycle latency</button>
  <button class="btn" onclick="cmd('P')">force P</button>
  <button class="btn" onclick="cmd('R')">force R</button>
  <button class="btn" onclick="cmd('N')">force N</button>
  <button class="btn" onclick="cmd('D')">force D</button>
  <button class="btn" onclick="cmd('b')">b: buzzer</button>
 </div>
</section>

<section>
 <h2>Log (same lines as the serial monitor)</h2>
 <pre id="log"></pre>
</section>

<script>
const G=['P','R','N','D'],C={P:'var(--P)',R:'var(--R)',N:'var(--N)',D:'var(--D)'};
let mode='hold',logSeq=0,busy=false;
function setMode(m){mode=m;document.getElementById('mHold').classList.toggle('sel',m==='hold');document.getElementById('mTap').classList.toggle('sel',m==='tap');}
async function press(g){const ms=mode==='tap'?80:300;try{await fetch('/press?g='+g+'&ms='+ms,{cache:'no-store'});}catch(e){}}
async function cmd(c){try{await fetch('/cmd?c='+encodeURIComponent(c),{cache:'no-store'});}catch(e){}}
document.querySelectorAll('.key').forEach(k=>k.addEventListener('click',()=>press(k.dataset.g)));
const gn=i=>i>=0&&i<4?G[i]:'-';
function tag(txt,cls){return '<span class="tag '+cls+'">'+txt+'</span>';}
function row(k,v){return '<div><span>'+k+'</span><span>'+v+'</span></div>';}
function render(s){
 document.getElementById('fw').textContent=s.fw;
 document.getElementById('clients').textContent=s.clients+' on WiFi';
 const p=s.panel;
 G.forEach((g,i)=>{const e=document.getElementById('led'+g);e.className='led';
  if(p.hazard)e.classList.add('blink');else if(p.stale)e.classList.add('pulse');
  else if(p.requested===i||p.armed===i)e.classList.add('blink');else if(p.confirmed===i&&p.requested<0&&p.armed<0)e.classList.add('solid');});
 const rgb=document.getElementById('rgb'),rt=document.getElementById('rgbtxt');
 let col='#ff2020',txt='RGB red: truth STALE';
 if(p.healthy){if(p.notReady){col='#ffa020';txt='RGB amber: fresh, Start_Safe = 0';}else{col='#ff40ff';txt='RGB magenta: fresh (stage 1 fixture)';}}
 rgb.style.background=col;rgb.style.boxShadow='0 0 8px 2px '+col;rt.textContent=txt;
 let ph='';G.forEach((g,i)=>{const down=s.phys[i]===1,web=s.webHeld[i]===1;
  ph+='<div class="pin'+(down?' down':(web?' web':''))+'"><b style="color:'+C[g]+'">'+g+'</b><span class="st">'+(down?'DOWN':(web?'WEB':'up'))+'</span><small>'+s.physCount[i]+' presses</small><small>last '+s.physLast[i]+' ms</small></div>';});
 document.getElementById('phys').innerHTML=ph;
 const t=s.truth;
 document.getElementById('state').innerHTML=
  row('VCU (sim) gear',gn(t.gear))+row('Truth',t.stale?tag('STALE','t-bad'):tag('fresh '+t.age+' ms','t-ok'))+
  row('Start_Safe',t.startSafe?tag('1 ready','t-ok'):tag('0 not ready','t-warn'))+row('Frames',t.frames)+
  row('Confirmed',gn(p.confirmed))+row('Requested',gn(p.requested))+row('Armed (held)',gn(p.armed))+
  row('Hazard flash',p.hazard?tag('FLASHING','t-bad'):tag('off','t-mute'))+
  row('Sim latency',s.sim.latency+' ms')+row('Refuse next',s.sim.refuseNext?tag('armed','t-warn'):tag('no','t-mute'))+
  row('Sim alive',s.sim.alive?tag('yes','t-ok'):tag('DEAD','t-bad'))+row('Uptime',s.up+' s');
}
function colorize(l){if(l.startsWith('[web]'))return '<span class="w">'+l+'</span>';if(l.startsWith('[btn]'))return '<span class="b">'+l+'</span>';
 if(/REFUSED|EXPIRED|NOT SENT|STALE|cancelled/.test(l))return '<span class="r">'+l+'</span>';if(/CONFIRMED|sent \(/.test(l))return '<span class="g">'+l+'</span>';return l;}
function esc(x){return x.replace(/&/g,'&amp;').replace(/</g,'&lt;');}
function appendLog(j){const pre=document.getElementById('log');const atEnd=pre.scrollTop+pre.clientHeight>=pre.scrollHeight-8;
 if(j.from<logSeq||logSeq===0)pre.innerHTML='';j.lines.forEach(l=>{pre.innerHTML+=colorize(esc(l))+'\n';});
 while(pre.childNodes.length>400)pre.removeChild(pre.firstChild);logSeq=j.seq;if(atEnd)pre.scrollTop=pre.scrollHeight;}
async function poll(){if(!busy){busy=true;try{const s=await (await fetch('/state',{cache:'no-store'})).json();render(s);
  if(s.logSeq!==logSeq){const l=await (await fetch('/log?since='+logSeq,{cache:'no-store'})).json();appendLog(l);}
  document.getElementById('dot').classList.add('on');document.getElementById('off').classList.remove('show');}
 catch(e){document.getElementById('dot').classList.remove('on');document.getElementById('off').classList.add('show');}busy=false;}
 setTimeout(poll,250);}
poll();
</script></body></html>
)HTML";
