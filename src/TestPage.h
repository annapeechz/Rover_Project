// =====================================================================================================================
// TeamXB4 CHANGES (kit 04)
//   Fix 14b (19 Dec) MISSION SETTINGS: "Double-tap STOP threshold" field + line with threshold, last knock, highest shake (3 s).
//   Fix 4 (12 Dec)  CSV download: each log row has "CSV" (converted in the phone, all columns incl. LiDAR) and ".bin" buttons.
//                   Field tested in Test 9 (CSV matches the box log). Full fix list: top of RouteMission.cpp.
// =====================================================================================================================
#pragma once
// TeamXB4 dashboard - http://192.168.(10+BOX).1/mission  (race page stays at "/").
// Design = Team B4 MissionWeb.h (WAVE ROVER dashboard), data = mission v25:
//   /mis/status (RouteMission), /x4/status (XB4Status.h: wheel commands + box event log), /tmr/* (StartTimer),
//   /values (sensors), /log/* (MissionLog), /cal (RoverCal), /drive (manual pad), /mis/cmd, /mis/set.
// "Run Selection" = the v25 leg switches l3 / l4 (v25 has no zones). Manual pad: no spot turns.
// Needs CAS_FULL_DASH 1 (BuildConfig.h) for the ihgo / l4look commands.
static const char kTestPage[] PROGMEM = R"rawpage(<!doctype html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>WAVE ROVER - TeamXB4</title><style>
:root{--bg:#070b14;--card:#0e1524;--line:#1f2a3d;--text:#e9eef7;--muted:#8d9ab0;
--cyan:#2fc8e8;--green:#2ed06e;--purple:#a07cff;--orange:#ffa53d;--red:#ff4d55;--blue:#3b8cff}
*{box-sizing:border-box}
html,body{margin:0;background:var(--bg);color:var(--text);font-family:system-ui,-apple-system,"Segoe UI",Roboto,sans-serif}
.wrap{max-width:860px;margin:0 auto;padding:14px 12px 40px}
header{display:flex;align-items:center;gap:12px;padding:6px 2px 12px}header svg{flex:none}
.brand{flex:1;min-width:0}.brand b{display:block;font-size:22px;letter-spacing:.5px}.brand span{font-size:13px;color:var(--muted)}
.conn{border:1px solid var(--line);border-radius:12px;padding:6px 10px;font-size:12px;text-align:right;line-height:1.35;white-space:nowrap}
.dot{display:inline-block;width:9px;height:9px;border-radius:50%;background:var(--red);margin-right:5px}
.ok .dot{background:var(--green)}.conn b{font-size:13px}
.panel{background:#0a101c;border:1px solid var(--line);border-radius:16px;padding:12px;margin-top:12px}
.ptitle{display:flex;align-items:center;gap:8px;font-weight:700;font-size:17px;margin:0 0 10px}
.ptitle small{font-weight:400;color:var(--muted);font-size:13px}.ptitle .sp{flex:1}
.grid{display:grid;grid-template-columns:1fr 1fr;gap:10px}
.card{background:var(--card);border:1.5px solid var(--line);border-radius:14px;padding:11px;min-width:0}
.c-motor{border-color:rgba(47,200,232,.55)}.c-imu{border-color:rgba(160,124,255,.55)}
.c-route{border-color:rgba(46,208,110,.5);grid-column:1/-1}.c-obs{border-color:rgba(255,165,61,.55);grid-column:1/-1}.c-cd{border-color:rgba(59,140,255,.6)}
.ch{display:flex;align-items:center;gap:6px;font-weight:650;font-size:14px;margin-bottom:6px}.ch .sp{flex:1}
.big{font-size:34px;font-weight:750;line-height:1.1;font-variant-numeric:tabular-nums}
.sub{font-size:12px;color:var(--muted)}
.row{display:flex;justify-content:space-between;gap:8px;font-size:12.5px;margin-top:4px}.row span:first-child{color:var(--muted)}
.bar{height:9px;border-radius:6px;background:#1a2336;margin:8px 0 4px;overflow:hidden}
.bar i{display:block;height:100%;width:0;background:var(--green);border-radius:6px;transition:width .2s}
.badge{font-size:11.5px;font-weight:650;padding:3px 8px;border-radius:8px;border:1px solid currentColor;white-space:nowrap}
.b-cyan{color:var(--cyan)}.b-green{color:var(--green)}.b-orange{color:var(--orange)}
.b-red{color:var(--red)}.b-muted{color:var(--muted)}.b-purple{color:var(--purple)}.b-blue{color:var(--blue)}
.scale{position:relative;height:22px;margin-top:8px;border-bottom:1px solid #2b3650}
.scale i{position:absolute;bottom:0;width:3px;height:16px;margin-left:-1px;background:var(--cyan);border-radius:2px}
.scale u{position:absolute;bottom:0;width:2px;height:12px;margin-left:-1px;background:var(--orange);text-decoration:none}
.ticks{display:flex;justify-content:space-between;font-size:10.5px;color:var(--muted);margin-top:2px}
.steps{display:flex;align-items:flex-start;justify-content:space-between;margin:10px 0 6px}
.st{flex:1;text-align:center;font-size:9.5px;color:var(--muted);min-width:0}
.st i{display:block;width:16px;height:16px;margin:0 auto 4px;border-radius:50%;border:2.5px solid #4a5568}
.st.done i{background:var(--green);border-color:var(--green)}
.st.act i{border-color:var(--blue);box-shadow:0 0 0 3px rgba(59,140,255,.35);background:#16335e}
.st.act,.st.done{color:var(--text)}.st.bad i{border-color:var(--red);background:#4a1418}
.mono{font-family:ui-monospace,Menlo,Consolas,monospace;font-size:12px;color:var(--cyan);word-break:break-word;text-align:right}
.dist{display:grid;grid-template-columns:repeat(3,1fr);gap:6px;margin:4px 0 6px}
.dist div{border:1px solid var(--line);border-radius:10px;padding:6px 4px;text-align:center;background:#0b1220}
.dist small{display:block;font-size:11px;color:var(--muted)}.dist b{font-size:17px;font-variant-numeric:tabular-nums;white-space:nowrap}
.near{color:var(--red)}.warn{color:var(--orange)}
.dec{font-weight:700;color:var(--orange);font-size:14.5px;margin-top:6px}
.btns{display:grid;grid-template-columns:1.25fr 1fr;gap:10px;margin-top:14px}
button{font:inherit;color:inherit;cursor:pointer}
.bigbtn{border:0;border-radius:14px;padding:14px 10px;text-align:center;color:#fff}
.bigbtn b{display:block;font-size:21px;letter-spacing:.5px}.bigbtn span{font-size:12.5px;opacity:.9}
.go{background:linear-gradient(180deg,#2fbf55,#178a36);box-shadow:0 0 0 1.5px #47e07a inset}
.brk{background:linear-gradient(180deg,#e2363d,#a3161c);box-shadow:0 0 0 1.5px #ff6b70 inset}
.zones{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.z{background:var(--card);border:1.5px solid #2b3650;border-radius:12px;padding:9px 4px;text-align:center}
.z b{display:block;font-size:16px}.z span{display:block;font-size:11px;color:var(--muted);margin-top:2px}
.z.sel{background:#123a73;border-color:var(--blue)}.z.sel span{color:#cfe0ff}
.zt{width:100%;margin-top:10px;border-radius:12px;padding:12px;background:#12305c;border:1.5px solid var(--blue);font-weight:700;font-size:16px}
button:disabled{opacity:.38;cursor:default}
.status{display:flex;flex-wrap:wrap;gap:6px 16px;align-items:center;border:1px solid var(--line);border-radius:12px;padding:10px 12px;margin-top:10px;font-size:14px}
.status b{font-weight:700}.reason{width:100%;font-size:12.5px;color:var(--muted)}
.ask{border:1.5px solid var(--blue);background:#0f2140;border-radius:12px;padding:10px;margin-top:10px}
.log{background:#060a12;border:1px solid var(--line);border-left:3px solid var(--blue);border-radius:10px;padding:8px 10px;max-height:240px;overflow-y:auto;font-family:ui-monospace,Menlo,Consolas,monospace;font-size:12px}
.log div{padding:2px 0;white-space:pre-wrap}.log time{color:var(--muted);margin-right:8px}
.small{font-size:12.5px;padding:6px 12px;border-radius:9px;background:transparent;border:1px solid #3a4660}
details{margin-top:12px;background:#0a101c;border:1px solid var(--line);border-radius:16px;padding:10px 12px}
summary{font-weight:700;font-size:15px;cursor:pointer}
.rb{display:block;width:100%;margin:6px 0;font-size:15px;border-radius:10px;border:1px solid #3a4660;background:#121b2c;padding:9px 4px}
.rb.g{background:#1d5f30;border-color:#2e9d4d}.rb.r{background:#6e1a1e;border-color:#c62828}
.two{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.note{font-size:12px;color:var(--orange)}
.cdrow{display:flex;gap:8px;margin-top:10px;align-items:stretch}
.cdrow input,.set input{background:#0b1220;color:var(--text);border:1px solid #3a4660;border-radius:10px;padding:9px 10px;font:inherit;font-size:16px}
.cdrow input{flex:1;min-width:0}
.cdbtn{border-radius:10px;padding:9px 12px;font-weight:700;font-size:14px;border:1.5px solid var(--blue);background:#12305c}
.cdcan{border-color:#c62828;background:#3a1215}
.cdbig{font-size:44px;font-weight:780;font-variant-numeric:tabular-nums;line-height:1.05;color:var(--green)}
.cdbig.off{color:var(--muted);font-size:30px}
.pad{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin:8px 0;touch-action:none;user-select:none;-webkit-user-select:none}
.pad button{padding:20px 0;font-size:24px;border-radius:12px;border:1px solid #3a4660;background:#121b2c;touch-action:none}
.set label{display:flex;justify-content:space-between;align-items:center;gap:8px;margin:6px 0;font-size:14px}
.set input[type=number]{width:110px}
table{width:100%;border-collapse:collapse;font-size:13px}td{padding:6px 4px;border-bottom:1px solid var(--line)}
canvas{display:block;margin:0 auto;max-width:100%}
@media (max-width:520px){.big{font-size:28px}.z b{font-size:14px}.z span{font-size:10px}.bigbtn b{font-size:18px}.brand b{font-size:19px}}
@media (max-width:370px){.grid{grid-template-columns:1fr}}
</style></head><body><div class="wrap">

<header>
<svg width="46" height="40" viewBox="0 0 46 40" fill="none" stroke="#e9eef7" stroke-width="2.6" stroke-linecap="round">
<path d="M6 26h34l-4-10H10z"/><circle cx="13" cy="30" r="5"/><circle cx="33" cy="30" r="5"/>
<path d="M20 9a5 5 0 0 1 6 0M17 5a10 10 0 0 1 12 0"/></svg>
<div class="brand"><b>WAVE ROVER</b><span>TeamXB4 &middot; Autonomous Navigation (mission v25)</span></div>
<div class="conn" id="conn"><b><span class="dot"></span><span id="connT">Connecting</span></b><br>
<span id="host"></span><br><span id="link">Rover link -</span></div>
</header>

<div class="panel">
<div class="ptitle">Live Telemetry <span class="sp"></span><small id="age"></small></div>
<div class="grid">

<div class="card c-motor">
<div class="ch">Motor Command <span class="sp"></span><span class="badge b-muted" id="mMotion">-</span></div>
<div class="big" id="mAvg">-</div>
<div class="sub">L <span id="mL">-</span> &nbsp;|&nbsp; R <span id="mR">-</span> &nbsp;(to the rover, after the ramps)</div>
<div class="bar"><i id="mBar"></i></div>
<div class="row"><span>Mission asked</span><span id="mCmd">-</span></div>
<div class="row"><span>Limit</span><span>&plusmn;0.50</span></div>
</div>

<div class="card c-imu">
<div class="ch">IMU Heading <span class="sp"></span><span class="badge b-cyan" id="iTurn">-</span></div>
<div class="big" id="iYaw">-</div>
<div class="scale"><u id="iTgt" style="display:none"></u><i id="iMark"></i></div>
<div class="ticks"><span>-180&deg;</span><span>-90&deg;</span><span>0&deg;</span><span>+90&deg;</span><span>+180&deg;</span></div>
<div class="row"><span>Target / error</span><span id="iErr">-</span></div>
<div class="row"><span>Pitch (from start)</span><span id="iPitch">-</span></div>
<div class="row"><span>Turn / tactic</span><span id="iTac">-</span></div>
</div>

<div class="card c-route">
<div class="ch">Route Progress <span class="sp"></span><span class="badge b-blue" id="rBadge">-</span></div>
<div style="font-weight:650;font-size:14px" id="rLeg">-</div>
<div class="steps" id="rSteps"></div>
<div class="row"><span>Navigation state</span><span class="mono" id="rState">-</span></div>
<div class="row"><span>Next</span><span id="rNext">-</span></div>
<div class="row"><span>Left wall</span><span id="rWall">-</span></div>
<div class="row"><span>Distance this leg (estimate)</span><span id="rDist">-</span></div>
</div>

<div class="card c-obs">
<div class="ch">Obstacle Monitoring <span class="sp"></span><span class="badge b-green" id="oBadge">-</span></div>
<div class="dist">
<div><small>Free ahead m</small><b id="oF">-</b></div>
<div><small>Left US cm</small><b id="oL">-</b></div>
<div><small>Right US cm</small><b id="oR">-</b></div>
</div>
<div class="sub">Rear US: <span id="oRear">-</span> &middot; Front US: <span id="oFU">-</span></div>
<div class="sub" style="margin-top:6px">Autonomous decision</div>
<div class="dec" id="oDec">-</div>
<div class="sub" id="oMsg"></div>
</div>

</div></div>

<div class="panel">
<div class="ptitle">Countdown Start <span class="sp"></span><span class="badge b-muted" id="cdBadge">-</span></div>
<div class="card c-cd">
<div class="sub" id="cdLbl">Countdown</div>
<div class="cdbig off" id="cdBig">-</div>
<div class="sub" id="cdAt">-</div>
<div class="row" style="margin-top:10px"><span>Clock</span><span id="cdClock" style="font-variant-numeric:tabular-nums">-</span></div>
<div class="row"><span>Cancel</span><span>CANCEL or BRAKE</span></div>
<div class="cdrow"><input id="cdIn" type="time"><button class="cdbtn" id="cdArm">ACTIVATE</button><button class="cdbtn cdcan" id="cdCan">CANCEL</button></div>
<div class="cdrow"><input id="cdMin" type="number" min="0" placeholder="or start in ... min"><button class="cdbtn" id="cdIn2">START IN</button></div>
<div class="sub" style="margin-top:6px" id="cdMsg"></div>
<div class="note">Without a GPS fix the box uses the phone clock (sent with ACTIVATE).</div>
</div></div>

<div class="btns">
<button class="bigbtn go" id="bStart"><b>&#9654; START MISSION</b><span>Zone 1 start at B (random start) &rarr; until the selection below</span></button>
<button class="bigbtn brk" id="bBrake"><b>&#9632; BRAKE</b><span>Stop the rover (any phase)</span></button>
</div>

<div class="panel">
<div class="ptitle">Zone Selection <small>(where the run stops)</small></div>
<div class="zones" id="zones"></div>
<button class="zt" id="bApply">APPLY SELECTION</button>
<button class="zt" id="bSea" style="background:#10324a">START ZONE 2 HERE <span style="font-weight:400">(Open Sea, skips Zone 1)</span></button>
<div class="status">
<span>Zone run: <b id="sGrp" style="color:var(--cyan)">-</b></span>
<span>Mission: <b id="sState">-</b></span>
<span class="reason" id="sReason"></span>
</div>
<div class="ask" id="ask" style="display:none"><div id="askT" style="font-weight:650"></div><div class="two" id="askB" style="margin-top:6px"></div></div>
<div class="two" id="acts" style="margin-top:6px"></div>
</div>

<div class="panel">
<div class="ptitle">System Log <small>(on the box)</small><span class="sp"></span><button class="small" id="bClear">Clear</button></div>
<div class="log" id="log"><div>Waiting for the box...</div></div>
<div class="sub" style="margin-top:6px">Times are box uptime (h:mm:ss).</div>
</div>

<details id="dMan">
<summary>MANUAL DRIVE (hold) - no spot turns</summary>
<p class="note">Touching a button during an autonomous run = you take over (MANUAL). Resume continues the route.</p>
<div class="pad"><button data-l="0.12" data-r="0.30">&#8598;</button><button data-l="0.22" data-r="0.22">&#9650;</button><button data-l="0.30" data-r="0.12">&#8599;</button>
<span></span><button data-l="-0.15" data-r="-0.15">&#9660;</button><span></span></div>
<div class="two"><button class="rb" onclick="cmd('manual')">Manual (take over)</button><button class="rb g" onclick="cmd('resume')">Resume autonomous</button></div>
</details>

<details id="dSet" class="set">
<summary>MISSION SETTINGS</summary>
<label>Speed (0.12 - 0.40) <input type="number" id="sSpeed" step="0.01" min="0.12" max="0.40"></label>
<label>Leg 4 speed (0.15 - 0.40) <input type="number" id="sL4" step="0.01" min="0.15" max="0.40"></label>
<label>Open Sea expected length (m) <input type="number" id="sL2" step="0.5" min="5" max="80"></label>
<label>T1 turn by itself (off = it asks) <input type="checkbox" id="sAuto" style="width:24px;height:24px"></label>
<label>Double-tap STOP threshold m/s&sup2; (0 = off) <input type="number" id="sTsg" step="0.5" min="0" max="40"></label>
<button class="rb g" id="bSet">Apply settings</button><div class="sub" id="setNow"></div>
</details>

<details id="dSen">
<summary>SENSORS (LiDAR top view, ultrasonic, IMU, GPS)</summary>
<canvas id="envCv" width="280" height="280"></canvas><div class="sub" id="lidInfo" style="text-align:center">-</div>
<table id="senT"></table>
<p class="note">Pitch check: lift the FRONT of the rover - pitch must go POSITIVE.</p>
</details>

<details id="dRec">
<summary>TEST DATA &amp; RECORDINGS</summary>
<p class="note">Drive logs (mis_NNN.bin, 4 records/s). CSV = converted in the phone, all columns incl. LiDAR. .bin = raw file.</p>
<div class="sub" id="lgInfo">-</div>
<div class="two"><button class="rb g" onclick="g('/log/start')">Start log</button><button class="rb" onclick="g('/log/stop')">Stop and save</button></div>
<button class="rb" onclick="g('/log/mark')">Mark</button>
<table id="files"></table>
<button class="rb r" onclick="if(confirm('Delete ALL logs on the box? Download them first!'))g('/log/clear')">Delete all logs</button>
</details>

<details id="dCal">
<summary>CALIBRATION (wheel trim / LiDAR angle)</summary>
<div class="sub" id="calInfo">-</div>
<div class="two"><button class="rb" onclick="calGet('')">Show</button><button class="rb r" onclick="if(confirm('Reset? Leg 1 learns it again on the next run.'))calGet('?reset=1')">Reset</button></div>
</details>

<div class="sub" style="margin-top:14px">Race page: <a href="/" style="color:var(--cyan)">/</a></div>
</div>
<script>
const $=i=>document.getElementById(i);
let M=null,X=null,T=null,V=null,G=null,lastUp=-1,lastOk=0,grpSel=0,seeded=false,clearedSeq=0,clearedBoot=0,busy=false;
$('host').textContent=location.host||'-';
try{const v=(localStorage.getItem('x4_clear')||'').split('@');clearedSeq=+v[0]||0;clearedBoot=+v[1]||0}catch(e){}
const STAND=[0,2,10,11,12,13,19];
function g(u){return fetch(u,{cache:'no-store'}).catch(()=>{}).finally(()=>setTimeout(poll,150));}
function cmd(c){return g('/mis/cmd?c='+c);}
function fmt(v,d){return (v===null||v===undefined||!isFinite(v))?'-':(+v).toFixed(d);}
function sgn(v,d){return (v===null||v===undefined||!isFinite(v))?'-':((v>=0?'+':'')+(+v).toFixed(d));}
function hms(ms){let s=Math.floor(ms/1000),h=Math.floor(s/3600),m=Math.floor(s/60)%60;s%=60;return h+':'+String(m).padStart(2,'0')+':'+String(s).padStart(2,'0');}
function badge(el,txt,cls){el.textContent=txt;el.className='badge '+cls;}
function btn(t,c,cl){return "<button class='rb "+(cl||'')+"' onclick=\"cmd('"+c+"')\">"+t+"</button>";}

// ---- route stages of v25 (legs / phases of RouteMission)
const STEPS=["Z1 Start","Z1 B/C","Z1 T1","Z2 Sea","Z2 E","Z2 T3","Z3 Walk","Z3 Ramp","Z4 Pole","Z4 K","Z4 H"];
const NEXT=["Find the B wall, turn it to the left","Follow B, find the B/C gap","Car-like right turn into the Open Sea","Cross the Open Sea to wall E",
 "Follow wall E until it ends","Corner at the end of E","Walkway, then the railing","Up the ramp to Block I","Around the Block I pole",
 "K glass, then along K","Reverse park at H (rear to H)"];
function stage(m){const st=m.st,ph=m.l4ph,msg=m.msg||'';
 if(/PARKED/i.test(msg))return 11;
 if(st===0)return /^start/.test(msg)?0:-1;
 if(m.leg<=1)return [2,3,4].includes(st)?2:1;
 if(m.leg===2)return ([3,4].includes(st)&&m.turnNo===2)?4:3;
 if(m.leg===3)return ([3,4].includes(st)&&m.turnNo===3)?5:4;
 if(/park/i.test(msg))return 10;
 if(ph>=22)return 9;if(ph>=20)return 8;return m.ramp?7:6;}

// ---- run selection = the v25 leg switches l3 / l4
// ---- TeamXB4 zone names (display only; the firmware keeps Arjun's legs / phases)
const ZNAME=['','Zone 1: B \u2192 Open Sea','Zone 2: Open Sea \u2192 E \u2192 E/D gap','Zone 3: E/D gap \u2192 Building I','Zone 4: I \u2192 K \u2192 H'];
function zoneOf(m){if(m.leg<=1)return 1;if(m.leg<=3)return 2;return (m.l4ph>=20||m.st===17)?4:3;}
const TNAME={1:'T1 right (Zone 1 \u2192 2, information board)',2:'T2 right (at wall E)',3:'T3 left (into the E/D gap)',8:'line-up on the board',9:'line-up with the wall',10:'random start: line-up',
 11:'obstacle bypass',12:'I \u2192 H turn',13:'back to the wall',14:'back onto the course',15:'turn onto the K glass',5:'K turn (old route)',6:'K turn (old route)'};
const STXT=[['LEG 1: following the left wall','Zone 1: following B / C'],['LEG 3: following the left wall','Zone 2: following wall E'],
 ['LEG 4: following the left wall (after T3)','Zone 3/4: walkway \u2192 I \u2192 K'],['OPEN SEA START: lining up on the board','Zone 2: Open Sea start, lining up'],
 ['OPEN SEA: driving straight','Zone 2: Open Sea, driving straight'],['turning right 90 deg','turning (curve)'],['TURN? waiting for you','turn here? waiting for you'],
 ['I -> H (autonomous)','Zone 4: I \u2192 K \u2192 H'],['Leg 1 |','Zone 1 |'],['Leg 2 |','Zone 2 |'],['Leg 3 |','Zone 2 |']];
function friendly(t){t=''+t;for(const [a,b] of STXT)t=t.split(a).join(b);return t;}
const GRP=[[1,"Zone 1 &rarr; wall E","stops at the Open Sea end wall (Zone 2)"],[2,"Zone 1 &rarr; 2","stops at the end of Zone 2 (wall E ends)"],[3,"All zones","Zone 1 \u2192 4, reverse park at H"]];
const GNAME=["-","Zone 1 to wall E","Zone 1 to end of Zone 2","all zones to the H park"];
function drawZones(cur){$('zones').innerHTML=GRP.map(([n,a,b])=>'<button class="z'+(n===(grpSel||cur)?' sel':'')+'" data-g="'+n+'"><b>'+a+'</b><span>'+b+'</span></button>').join('');
 document.querySelectorAll('.z').forEach(b=>b.onclick=()=>{grpSel=+b.dataset.g;drawZones(cur);});}
$('bApply').onclick=()=>{if(!grpSel)return;if(M&&!STAND.includes(M.st))return alert('BRAKE first');g('/mis/set?l3='+(grpSel>1?1:0)+'&l4='+(grpSel>2?1:0)).then(()=>{grpSel=0;});};
$('bStart').onclick=()=>{if(confirm('START MISSION from B?\nPut the rover near the B wall, any direction: it finds the wall and lines itself up.\nRun until: '+$('sGrp').textContent))cmd('start');};
$('bSea').onclick=()=>{if(confirm('Start Zone 2 (Open Sea) HERE?\nThe rover stands after the T1 turn (any heading); Zone 1 is skipped.'))cmd('l2here');};
$('bBrake').onclick=()=>{cmd('stop');g('/tmr/off');};
$('bSet').onclick=()=>{if(M&&!STAND.includes(M.st))return alert('BRAKE first');
 let q='auto='+($('sAuto').checked?1:0);[['speed','sSpeed'],['l4speed','sL4'],['l2','sL2'],['tsg','sTsg']].forEach(([k,i])=>{if($(i).value!=='')q+='&'+k+'='+$(i).value;});g('/mis/set?'+q);};
// ---- countdown (StartTimer: hm = Europe local HH:MM, in = seconds; now = phone clock as fallback)
const now=()=>Math.floor(Date.now()/1000);
$('cdArm').onclick=()=>{const t=$('cdIn').value;if(!t)return alert('Start time HH:MM');if(confirm('ACTIVATE the countdown for '+t+'?\nThe whole mission starts on its own at 0.'))g('/tmr/set?hm='+t+'&now='+now());};
$('cdIn2').onclick=()=>{const m=+$('cdMin').value;if(!(m>0))return alert('minutes > 0');g('/tmr/set?in='+Math.round(m*60)+'&now='+now());};
$('cdCan').onclick=()=>g('/tmr/off');
function renderCd(){if(!T)return;const on=!!T.on,src=['no clock','phone clock','GPS'][T.src]||'';
 badge($('cdBadge'),on?'ACTIVE':'INACTIVE',on?'b-green':'b-muted');$('cdBig').className='cdbig'+(on?'':' off');
 $('cdLbl').textContent=on?'Mission starts in':'Countdown';$('cdBig').textContent=on?T.left+' s':'INACTIVE';
 $('cdAt').innerHTML=on?'at <b style="color:var(--text)">'+T.atl+' '+T.zone+'</b> (the whole mission starts on its own)':'Set a start time and press ACTIVATE';
 $('cdClock').textContent=T.src?(T.loc+' '+T.zone+' ('+src+(T.src==2?', '+T.sats+' sat':'')+')'):'no clock yet';
 $('cdClock').style.color=T.src==2?'':'var(--orange)';$('cdMsg').textContent=(T.msg||'')+(T.why?' | not ready: '+T.why:'');$('cdCan').disabled=!on;}
// ---- system log (box events)
$('bClear').onclick=()=>{if(X&&X.log.length){clearedSeq=X.log[X.log.length-1][0];clearedBoot=Date.now()-X.up;}
 try{localStorage.setItem('x4_clear',clearedSeq+'@'+clearedBoot)}catch(e){}renderLog();};
function renderLog(){if(!X||!X.log)return;
 if(clearedSeq&&Math.abs(Date.now()-X.up-clearedBoot)>5000)clearedSeq=0;
 const e=X.log.filter(x=>x[0]>clearedSeq),box=$('log'),atEnd=box.scrollTop+box.clientHeight>=box.scrollHeight-8;
 box.innerHTML='';if(!e.length){box.innerHTML='<div class="sub">No new events.</div>';return;}
 for(const x of e){const d=document.createElement('div'),t=document.createElement('time');t.textContent='['+hms(x[1])+']';d.appendChild(t);d.appendChild(document.createTextNode(friendly(x[2])));
  if(/PAUSED|STOP|LOST|failed|gave up|STUCK|lifted|blocked/i.test(x[2]))d.style.color='#ff8a8f';
  else if(/ARRIVED|PARKED|started|found|done|saved/i.test(x[2]))d.style.color='#7fe3a6';box.appendChild(d);}
 if(atEnd)box.scrollTop=box.scrollHeight;}
// ---- LiDAR top view
function drawEnv(s){const cv=$('envCv'),c2=cv.getContext('2d'),W=cv.width,c=W/2,MAX=300,k=(c-12)/MAX;c2.clearRect(0,0,W,W);
 c2.strokeStyle='rgba(255,255,255,.12)';c2.lineWidth=1;for(let m=100;m<=MAX;m+=100){c2.beginPath();c2.arc(c,c,m*k,0,2*Math.PI);c2.stroke();}
 const d=(s.lidar&&s.lidar.d)||[],N=d.length,st=360/Math.max(N,1);
 const P=d.map((cm,i)=>{if(!cm||cm>MAX)return null;const a=(i*st)*Math.PI/180;return [c+cm*k*Math.sin(a),c-cm*k*Math.cos(a),cm];});
 const near=(p,q)=>p&&q&&Math.abs(p[2]-q[2])<Math.max(30,0.25*Math.min(p[2],q[2]));
 c2.strokeStyle='#3b8cff';c2.fillStyle='#3b8cff';c2.lineWidth=3;c2.lineCap='round';
 for(let i=0;i<N;i++){const p=P[i];if(!p)continue;const q=P[(i+1)%N],o=P[(i+N-1)%N];
  if(near(p,q)){c2.beginPath();c2.moveTo(p[0],p[1]);c2.lineTo(q[0],q[1]);c2.stroke();}else if(!near(o,p)){c2.beginPath();c2.arc(p[0],p[1],2.5,0,2*Math.PI);c2.fill();}}
 c2.fillStyle='#e9eef7';c2.fillRect(c-9,c-12,18,24);c2.fillStyle='#ffa53d';c2.beginPath();c2.moveTo(c,c-20);c2.lineTo(c-6,c-12);c2.lineTo(c+6,c-12);c2.fill();}
function calGet(p){fetch('/cal'+p,{cache:'no-store'}).then(r=>r.json()).then(c=>{$('calInfo').textContent=(c.calibrated?'calibrated':'NOT calibrated (leg 1 learns it)')+' | trim '+c.trim+' | LiDAR angle '+c.crab+' deg | pitch0 '+c.pitch0+' | runs '+c.runs+(c.recal?' | recalibrate on next leg 1':'');}).catch(()=>{});}
async function dl(n){try{const b=await (await fetch('/log/file?name='+n,{cache:'no-store'})).blob();const a=document.createElement('a');a.href=URL.createObjectURL(b);a.download=n;document.body.appendChild(a);a.click();a.remove();}catch(e){alert('download failed');}}
// ---- TeamXB4: log -> CSV in the phone (same layout as tools/decode_mission_log.py; CASLOG v7, 270-byte records)
const EVN={0:'NONE',1:'START',2:'PILLAR',3:'T1_ASK',4:'OP_TURN',5:'OP_ON1M',6:'MANUAL_ON',7:'MANUAL_OFF',8:'TURN_DONE',9:'LOOK',10:'ALIGN',11:'GO_L2',12:'CHECK_OK',13:'CHECK_FAIL',14:'HOLD',15:'HOLD_END',16:'END_WALL',17:'PAUSE',18:'RESUME',19:'MARK',20:'L2_MAX',21:'FAILSAFE',22:'RIGHT_OPEN',23:'WALL_LOST',24:'WALL_FOUND',25:'SNAP_OK',26:'SNAP_FAIL',27:'DONE',28:'TURN_STALL',29:'IMG',30:'L3_START',31:'WALL_END',32:'TURN_PILLAR',33:'AIM_DONE',34:'REALIGN',35:'BOARD_SEEN',36:'BOARD_LOCK',37:'END_BOARD',38:'T3_TURN',39:'L4_START',40:'FRONT_IS_WALL',41:'REF_REAR',42:'REF_FRONT',43:'REF_BOARD',44:'REF_ROW',45:'REF_BLD',46:'L4_WALL',47:'P_STOP',48:'P_PHONE',49:'P_ROVER',50:'P_TILT',51:'P_TURN',52:'P_BLOCKED',53:'P_DRIVE',54:'GHOST',55:'CLIMB',56:'RECORD',57:'LINK_WAIT',58:'RETRY',59:'STRUCT',60:'GAP_ANCHOR',61:'EDGE_PUSH',62:'BACKUP',63:'L4_OPEN',64:'RAILING',65:'RAMP',66:'AT_I',67:'SPEED',68:'RAMP_GAP',69:'GAP_WAIT',70:'ALIGN_START',71:'AVOID',72:'AVOID_END',73:'TIMER',74:'X_LEG',75:'X_POST',76:'IH',77:'IH_ABORT',78:'CURVE_PIECE',79:'SO_ROUND',80:'REST_REV',81:'US_BLOCK',82:'CORNER_STOP',83:'TURN_ASK',84:'TURN_SPEEDUP',85:'START_ESCAPE',86:'I_POLE',87:'PARKED',88:'TAP_START',100:'AR_START',101:'AR_RESUME',102:'AR_FAIL',103:'AR_TILT',104:'AR_AUTO'};
function toCsv(buf){const v=new DataView(buf);const mg=String.fromCharCode(...new Uint8Array(buf,0,6));
 if(mg!=='CASLOG')throw 'not a CASLOG file';const ver=v.getUint8(6),lp=v.getUint8(7),rs=v.getUint16(8,true),per=v.getUint16(10,true),st0=v.getUint32(12,true);
 if(ver!==7||rs!==270||lp!==90)throw 'log version '+ver+' / '+rs+' B - only v7 / 270 B';
 const H=['t_s','ms','lat','lon','hdop','sats','gps_fix','imu_ok','lidar_ok','manual','hold','slope','yaw_deg','pitch_deg','roll_deg','state','leg','event','event_name','pillars',
  'cmd_l','cmd_r','out_l','out_r','rtt_ms','battery_v','us_front','us_left','us_right','us_back','us_front_angled','tgt_deg','err_deg','crab_deg','wall_d_m','wall_ang_deg','dist_m','front_m',
  'loop_max_ms','ds_status','trim','corr','yaw_rate_dps','crab_est','boost','drive_s','vib_peak','vib_rms','spike_peak','spike_w_ms','spike_age_ms'];
 for(let i=0;i<90;i++)H.push('lidar_'+i*4);const L=[H.join(',')],n=Math.floor((buf.byteLength-16)/270);
 for(let k=0;k<n;k++){let o=16+k*270;const u32=()=>{const x=v.getUint32(o,true);o+=4;return x},i32=()=>{const x=v.getInt32(o,true);o+=4;return x},
  u16=()=>{const x=v.getUint16(o,true);o+=2;return x},i16=()=>{const x=v.getInt16(o,true);o+=2;return x},u8=()=>v.getUint8(o++),i8=()=>v.getInt8(o++);
  const ms=u32(),lat=i32(),lon=i32(),hd=u16(),sat=u8(),fl=u8(),yaw=i16(),pit=i16(),rol=i16(),st=u8(),leg=u8(),ev=u8(),pil=u8(),cl=i8(),cr=i8(),ol=i8(),orr=i8(),rtt=u8(),bat=u16();
  const us=[u16(),u16(),u16(),u16(),u16()],ld=[];for(let i=0;i<90;i++)ld.push(u16());
  const tgt=i16(),err=i16(),crab=i16(),wd=u16(),wa=i16(),di=u16(),fr=u16();u8();u8();i16();i16();u16();u16();
  const lm=u8(),ds=u8(),tr=i16(),co=i16(),ra=i16(),ce=i16(),bo=i16(),dr=u16(),vp=u16(),vr=u16(),sp=u16(),sw=u8(),sa=u16();
  L.push([((ms-st0)/1000).toFixed(3),ms,lat/1e7,lon/1e7,hd/100,sat,fl&1,fl>>1&1,fl>>2&1,fl>>4&1,fl>>5&1,fl>>6&1,yaw/100,pit/100,rol/100,st,leg,ev,EVN[ev]||'',pil,
   cl/200,cr/200,ol/200,orr/200,rtt*10,bat/100,...us,tgt/100,err/100,crab/100,wd/100,wa/10,di/100,fr/100,lm*4,ds,tr/1000,co/1000,ra/100,ce/100,bo/1000,dr/10,vp/100,vr/100,sp/100,sw*10,sa*10,...ld].join(','));}
 return L.join('\n');}
async function dlCsv(n){try{const buf=await (await fetch('/log/file?name='+n,{cache:'no-store'})).arrayBuffer();const csv=toCsv(buf);
 const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([csv],{type:'text/csv'}));a.download=n.replace(/\.bin$/,'.csv');document.body.appendChild(a);a.click();a.remove();}
 catch(e){alert('CSV failed: '+e);}}

function render(){if(!M)return;const st=M.st,S=M.set||{};
 $('link').textContent='Rover link '+(M.rover?'OK':'LOST')+(M.rover?' · '+fmt(M.batt,1)+' V':'');$('link').style.color=M.rover?'':'var(--red)';
 // motor
 if(X){const l=X.outL,r=X.outR,avg=(l+r)/2;$('mAvg').textContent=fmt(avg,2);$('mL').textContent=fmt(l,2);$('mR').textContent=fmt(r,2);
  $('mCmd').textContent='L '+fmt(X.cmdL,2)+' | R '+fmt(X.cmdR,2);$('mBar').style.width=Math.min(100,Math.max(Math.abs(l),Math.abs(r))/0.5*100)+'%';
  const mv=(l===0&&r===0)?'STOPPED':(Math.abs(l-r)>0.04?'TURNING':(avg<0?'REVERSING':'DRIVING'));
  badge($('mMotion'),mv,mv==='STOPPED'?'b-muted':(mv==='TURNING'?'b-purple':(mv==='REVERSING'?'b-orange':'b-green')));$('mBar').style.background=avg<0?'var(--orange)':'var(--green)';}
 // imu
 if(M.imu){$('iYaw').textContent=fmt(M.yaw,1)+'°';$('iMark').style.left=((M.yaw+180)/360*100)+'%';$('iMark').style.display='';}else{$('iYaw').textContent='IMU lost';$('iMark').style.display='none';}
 if(st!==0&&st!==13&&st!==19){$('iTgt').style.display='';$('iTgt').style.left=((M.tgt+180)/360*100)+'%';$('iErr').textContent=fmt(M.tgt,1)+'° / '+sgn(M.err,1)+'°';}else{$('iTgt').style.display='none';$('iErr').textContent='-';}
 $('iPitch').textContent=sgn(M.pitch,1)+'°'+(M.slope?' (slope)':'');$('iTac').textContent=[3,4].includes(st)?((TNAME[M.turnNo]||('turn #'+M.turnNo))+' \u00b7 '+M.tac):'-';
 badge($('iTurn'),[3,4].includes(st)?'Turning':(st===0||st>=12&&st!==14&&st!==15&&st!==16&&st!==18?'Idle':'Heading hold'),[3,4].includes(st)?'b-purple':'b-cyan');
 // route
 const ix=stage(M),hold=[9,12,18].includes(st),fin=ix===11;
 $('rLeg').innerHTML=(st===0&&ix<0?'Ready at Zone 1':ZNAME[zoneOf(M)])+' <span class="sub">(code: leg '+M.leg+(M.leg===4?', phase '+M.l4ph:'')+')</span>';
 $('rSteps').innerHTML=STEPS.map((s,i)=>{let c='st';if(fin||i<ix)c+=' done';else if(i===ix)c+=hold?' bad':' act';return '<div class="'+c+'"><i></i>'+s+'</div>';}).join('');
 $('rState').textContent=friendly(M.state);$('rNext').textContent=fin?'-':(ix>=0?NEXT[ix]:'Press START MISSION');
 $('rWall').textContent=M.wallOk?fmt(M.wallD*100,0)+' cm (set '+fmt(M.dSet*100,0)+')':'not seen';
 $('rDist').textContent=fmt(M.leg===2?M.dist2:M.dist,1)+' m';
 badge($('rBadge'),fin?'Complete':(hold?'HOLD':(STAND.includes(st)?'Idle':'Active')),fin?'b-green':(hold?'b-red':'b-blue'));
 // obstacles
 $('oF').textContent=M.front>=9.9?'> 9':fmt(M.front,2);$('oF').className=M.front<0.5?'near':(M.front<1.0?'warn':'');
 if(V){const u=V.us||[],mx=V.usMax||300,cm=v=>v>=mx?'>'+mx:''+v;$('oL').textContent=cm(u[1]);$('oR').textContent=cm(u[2]);$('oRear').textContent=cm(u[3])+' cm';$('oFU').textContent=cm(u[0])+' cm';
  $('oL').className=u[1]<60?'warn':'';$('oR').className=u[2]<60?'warn':'';}
 const dec=st===9?['STOPPED','Something in front - waiting until clear','b-red']:st===16?['AVOIDING','Going around an obstacle','b-orange']:st===18?['RECOVERY','Auto recovery - trying again by itself','b-orange']:
  (M.front<1.0&&!STAND.includes(st)?['Detected','Close object ahead','b-orange']:(STAND.includes(st)?['INACTIVE','Rover standing','b-muted']:['CLEAR','Path clear','b-green']));
 badge($('oBadge'),dec[0],dec[2]);$('oDec').textContent=dec[1];$('oMsg').textContent=friendly(M.msg||'');
 // run selection
 const cur=S.l3?(S.l4?3:2):1;drawZones(cur);$('sGrp').textContent=GNAME[cur];
 $('sState').textContent=friendly(M.state);$('sState').style.color=fin?'var(--green)':(hold?'var(--red)':(STAND.includes(st)?'var(--green)':'var(--cyan)'));
 $('sReason').textContent=M.msg?('Message: '+friendly(M.msg)):'';
 const run=!STAND.includes(st);$('bStart').disabled=run||!(st===0||st===13||st===19);$('bSea').disabled=run;$('bApply').disabled=run;
 // questions and actions
 let qb='';if(st===2)qb=btn('Turn RIGHT here','turn','g')+btn('Drive on 1 m','on1m');
 if(st===10)qb=(M.l4q=='1'?btn('Look for the I wall','l4look','g'):'')+btn('Finish (save log)','finish','g');
 if(M.ihask=='1'&&[9,11,12].includes(st))qb+=btn('Continue I → K → H here','ihgo','g');
 $('ask').style.display=(M.q||qb)?'':'none';$('askT').textContent=M.q||'';$('askB').innerHTML=qb;
 let a='';if(st===1)a=btn('Turn right NOW (T1)','turn')+btn('T1 later +1 m','on1m');
 if(st===11||st===12)a=btn('Resume ('+M.prev+')','resume','g')+btn('Finish (save log)','finish');$('acts').innerHTML=a;
 // settings
 if(!seeded&&S.speed!=null){seeded=true;$('sSpeed').value=S.speed;$('sL4').value=S.l4speed;$('sL2').value=S.l2;$('sAuto').checked=!!S.auto;$('sTsg').value=S.tsg;}
 $('setNow').textContent='active: speed '+S.speed+', leg 4 speed '+S.l4speed+', Open Sea '+S.l2+' m, T1 '+(S.auto?'by itself':'asks')+' | double-tap stop: threshold '+S.tsg+', last knock '+S.tsk+', highest shake (3 s) '+S.tsmax+' m/s\u00b2';
 // sensors / logs
 if(V&&$('dSen').open){drawEnv(V);const L=V.lidar||{},I=V.imu||{},P=V.gps||{},u=V.us||[],n=['Front','Left','Right','Back','Front 45°'];
  $('lidInfo').textContent=L.ok?('LiDAR '+L.pps+' packets/s, checksum errors '+L.crc+' %'):'LiDAR: no data';
  $('senT').innerHTML=n.map((x,i)=>'<tr><td>Ultrasonic '+x+'</td><td>'+(u[i]>=(V.usMax||300)?'-':u[i]+' cm')+'</td></tr>').join('')+
   '<tr><td>Roll / pitch / yaw</td><td>'+I.roll+'° / '+I.pitch+'° / '+I.yaw+'°</td></tr><tr><td>IMU cal sys/gyr/acc/mag</td><td>'+(I.cal||[]).join(' / ')+'</td></tr>'+
   '<tr><td>GPS</td><td>'+(P.fix?'fix':'no fix')+', '+P.sats+' sat'+(P.fix?', '+P.lat+', '+P.lon:'')+'</td></tr><tr><td>Free memory</td><td>'+(X?X.heap+' kB':'-')+'</td></tr>';}
 if(G){$('lgInfo').textContent=(G.active?'recording '+G.file+', '+G.recs+' records ('+Math.round(G.recs/4)+' s)':'not recording')+' | '+G.usedKB+'/'+G.totalKB+' kB'+(G.err?' | '+G.err:'');
  let t='';G.files.forEach(f=>{t+='<tr><td>'+f[0]+'</td><td>'+f[1]+' kB</td><td>'+((G.active&&f[0]==G.file)?'(recording)':"<button class='small' onclick=\"dlCsv('"+f[0]+"')\">CSV</button> <button class='small' onclick=\"dl('"+f[0]+"')\">.bin</button>")+'</td></tr>';});$('files').innerHTML=t||'<tr><td class="sub">No logs yet.</td></tr>';}
 renderCd();renderLog();}

// one round of requests at a time; the next starts 500 ms after the last answer
let pIn=false,pT=0,n=0;
function poll(){clearTimeout(pT);if(pIn)return;pIn=true;n++;
 const c=new AbortController(),to=setTimeout(()=>c.abort(),2000),j=u=>fetch(u,{cache:'no-store',signal:c.signal}).then(r=>r.json());
 const want=['/mis/status','/x4/status','/tmr/status'];if(n%2===0||$('dSen').open)want.push('/values');if(n%4===0||$('dRec').open)want.push('/log/status');
 Promise.all(want.map(j)).then(r=>{M=r[0];X=r[1];T=r[2];let k=3;if(want.includes('/values'))V=r[k++];if(want.includes('/log/status'))G=r[k++];
  if(X&&X.up!==lastUp){lastUp=X.up;lastOk=Date.now();}render();}).catch(()=>{}).finally(()=>{clearTimeout(to);pIn=false;pT=setTimeout(poll,500);});}
setInterval(()=>{const ok=Date.now()-lastOk<2500;$('conn').classList.toggle('ok',ok);$('connT').textContent=ok?'Connected':'Disconnected';$('age').textContent=ok?'':'no data from the box';},500);
poll();
// keep-alive while a mission runs (v25 page heartbeat)
setInterval(()=>{if(M&&M.st!==0&&M.st!==13&&!document.hidden)fetch('/mis/alive',{cache:'no-store'}).catch(()=>{});},250);
$('dCal').addEventListener('toggle',()=>{if($('dCal').open)calGet('');});
// manual pad: hold to drive, forward arcs only (no spot turns)
const PID=Math.floor(Math.random()*1e9);let seq=0,holdT=null;
function drv(l,r){seq++;fetch('/drive?l='+l+'&r='+r+'&id='+PID+'&n='+seq,{cache:'no-store'}).catch(()=>{});}
document.querySelectorAll('.pad button').forEach(b=>{const l=b.dataset.l,r=b.dataset.r;
 const start=e=>{e.preventDefault();clearInterval(holdT);drv(l,r);holdT=setInterval(()=>drv(l,r),150);};
 const end=()=>{if(holdT){clearInterval(holdT);holdT=null;drv(0,0);}};
 b.addEventListener('contextmenu',e=>e.preventDefault());b.addEventListener('pointerdown',start);['pointerup','pointerleave','pointercancel'].forEach(ev=>b.addEventListener(ev,end));});
document.addEventListener('visibilitychange',()=>{if(document.hidden&&holdT){clearInterval(holdT);holdT=null;drv(0,0);}});
</script></body></html>)rawpage";
