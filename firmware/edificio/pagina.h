// ARCHIVO GENERADO por tools/generar_pagina.py a partir de web/index.html
// No lo edites a mano: edita web/index.html y vuelve a ejecutar el script.
#pragma once
#include <Arduino.h>

const char PAGINA[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="es"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0a1020">
<title>Residencial IoT</title>
<style>
:root{--bg:#0a1020;--head:rgba(10,16,32,.82);--card:#121a2e;--card2:#18233d;--line:#233152;--tx:#e9eefb;--mut:#8b9bbf;--acc:#4f8cff;--accs:rgba(79,140,255,.15);--ok:#2ecc71;--oks:rgba(46,204,113,.15);--warn:#f5a524;--warns:rgba(245,165,36,.15);--bad:#ff5468;--bads:rgba(255,84,104,.16);color-scheme:dark}
@media(prefers-color-scheme:light){:root{--bg:#eef2f9;--head:rgba(238,242,249,.86);--card:#fff;--card2:#f3f6fc;--line:#dde4f2;--tx:#0e1a33;--mut:#5d6d8f;--acc:#2563eb;--accs:rgba(37,99,235,.1);--ok:#16a34a;--oks:rgba(22,163,74,.1);--warn:#c26a05;--warns:rgba(217,119,6,.1);--bad:#dc2626;--bads:rgba(220,38,38,.09);color-scheme:light}}
*{box-sizing:border-box;margin:0;padding:0}
body{font:15px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,Arial,sans-serif;background:var(--bg);color:var(--tx);min-height:100vh}
[hidden]{display:none!important}
button{font:inherit;color:inherit;cursor:pointer;border:0;background:none}
.i{width:22px;height:22px;fill:none;stroke:currentColor;stroke-width:1.9;stroke-linecap:round;stroke-linejoin:round;flex:none}
header{position:sticky;top:0;z-index:20;background:var(--head);backdrop-filter:blur(12px);border-bottom:1px solid var(--line);padding-top:env(safe-area-inset-top)}
.hd{max-width:1100px;margin:auto;padding:12px 16px;display:flex;align-items:center;justify-content:space-between;gap:12px}
.brand{display:flex;align-items:center;gap:12px;min-width:0}
.logo{width:40px;height:40px;border-radius:12px;display:grid;place-items:center;background:linear-gradient(135deg,var(--acc),#7c5cff);color:#fff;flex:none}
.brand h1{font-size:17px}
small{color:var(--mut);font-size:12.5px}
.hr{display:flex;align-items:center;gap:8px}
.chip{display:inline-flex;align-items:center;gap:8px;padding:7px 12px;border-radius:999px;background:var(--card);border:1px solid var(--line);font-size:12.5px;white-space:nowrap}
.chip .i{width:16px;height:16px;color:var(--ok)}
.chip.off .i{color:var(--bad)}
main{max-width:1100px;margin:auto;padding:16px 16px 28px;display:grid;gap:24px}
.banner{display:flex;align-items:center;gap:12px;padding:14px 16px;border-radius:16px;border:1px solid var(--bad);background:var(--bads)}
.banner .i{color:var(--bad);width:26px;height:26px}
.banner div{flex:1;display:grid}
.banner span{color:var(--mut);font-size:13.5px}
.banner.warn{border-color:var(--warn);background:var(--warns)}
.banner.warn .i{color:var(--warn)}
.sec{display:grid;gap:12px}
.sh{display:flex;align-items:flex-end;justify-content:space-between;gap:12px;flex-wrap:wrap}
.sh h2{font-size:12.5px;letter-spacing:.1em;text-transform:uppercase;color:var(--mut);font-weight:700}
.sh .acts{display:flex;gap:8px;flex-wrap:wrap}
.grid{display:grid;gap:14px;grid-template-columns:repeat(auto-fit,minmax(min(100%,300px),1fr))}
.card{background:var(--card);border:1px solid var(--line);border-radius:18px;padding:16px;display:grid;gap:14px;align-content:start}
.card.lit{border-color:var(--warn);box-shadow:0 0 24px -10px var(--warn)}
.ch{display:flex;justify-content:space-between;align-items:center;gap:10px}
.ti{display:flex;align-items:center;gap:12px}
.ic{width:44px;height:44px;border-radius:13px;display:grid;place-items:center;background:var(--accs);color:var(--acc);flex:none}
.lit .ic{background:var(--warns);color:var(--warn)}
h3{font-size:16px}
.badge{padding:5px 11px;border-radius:999px;font-size:12.5px;font-weight:700;background:var(--card2);color:var(--mut);white-space:nowrap}
.badge.ok{background:var(--oks);color:var(--ok)}
.badge.warn{background:var(--warns);color:var(--warn)}
.badge.bad{background:var(--bads);color:var(--bad)}
.badge.acc{background:var(--accs);color:var(--acc)}
.rows{border:1px solid var(--line);border-radius:12px;overflow:hidden}
.rows>div{display:flex;justify-content:space-between;padding:10px 12px;background:var(--card2)}
.rows>div+div{border-top:1px solid var(--line)}
dt{color:var(--mut)}
dd{font-weight:600}
.hint{color:var(--mut);font-size:13.5px}
.btn{min-height:46px;padding:0 18px;border-radius:13px;background:var(--acc);color:#fff;font-weight:650;display:inline-flex;align-items:center;justify-content:center;gap:8px}
.btn:active{transform:scale(.97)}
.btn.ghost{background:var(--card2);color:var(--tx);border:1px solid var(--line)}
.btn.sm{min-height:38px;padding:0 13px;font-size:13.5px}
.btn.big{min-height:56px;font-size:16px;width:100%}
.btn.bad{background:var(--bad)}
.btn .i{width:18px;height:18px}
.log{list-style:none}
.log li{display:flex;gap:10px;padding:10px 0;border-top:1px solid var(--line)}
.log li:first-child{border-top:0;padding-top:0}
.k{width:8px;height:8px;border-radius:50%;margin-top:7px;flex:none;background:var(--acc)}
.k1{background:var(--warn)}
.k2{background:var(--bad)}
.log time{margin-left:auto;color:var(--mut);font-size:12.5px;white-space:nowrap;padding-left:8px}
.empty{color:var(--mut)}
.cam{aspect-ratio:4/3;border-radius:14px;overflow:hidden;background:#000;display:grid;place-items:center;color:#8b9bbf}
.cam img{width:100%;height:100%;object-fit:cover;grid-area:1/1}
.cam span{grid-area:1/1}
.login{min-height:100vh;display:grid;place-items:center;padding:24px 16px}
.lbox{width:min(100%,380px);background:var(--card);border:1px solid var(--line);border-radius:20px;padding:24px;display:grid;gap:14px}
.lbox .logo{margin:0 auto 4px;width:52px;height:52px;border-radius:15px}
.lbox h2{text-align:center;font-size:20px}
.lbox p{text-align:center}
label{display:grid;gap:6px;font-size:13.5px;color:var(--mut)}
input{font:inherit;color:var(--tx);background:var(--card2);border:1px solid var(--line);border-radius:12px;padding:12px 14px;outline:none}
input:focus{border-color:var(--acc)}
.err{color:var(--bad);font-size:13.5px;text-align:center;min-height:18px}
.cargando{min-height:100vh;display:grid;place-items:center;color:var(--mut)}
footer{text-align:center;color:var(--mut);font-size:12.5px;padding:0 16px 28px}
#toast{position:fixed;left:50%;bottom:24px;transform:translate(-50%,20px);background:var(--tx);color:var(--bg);padding:11px 18px;border-radius:12px;font-weight:600;opacity:0;pointer-events:none;transition:all .25s;z-index:50}
#toast.show{opacity:1;transform:translate(-50%,0)}
@media(max-width:520px){.q{display:none}.sh .acts{width:100%}.sh .acts .btn{flex:1}}
</style></head><body>
<svg width="0" height="0" style="position:absolute" aria-hidden="true"><defs>
<symbol id="i-shield" viewBox="0 0 24 24"><path d="M12 3l8 3v6c0 5-3.5 8-8 9-4.5-1-8-4-8-9V6l8-3z"/><path d="M9 12l2 2 4-4"/></symbol>
<symbol id="i-door" viewBox="0 0 24 24"><path d="M5 21V4a1 1 0 0 1 1-1h12a1 1 0 0 1 1 1v17M3 21h18"/><circle cx="15" cy="12" r="1"/></symbol>
<symbol id="i-garage" viewBox="0 0 24 24"><path d="M3 21V9l9-6 9 6v12"/><path d="M7 21v-7h10v7M7 17h10"/></symbol>
<symbol id="i-bulb" viewBox="0 0 24 24"><path d="M9 18h6M10 21h4M12 3a6 6 0 0 0-4 10.5c.7.7 1 1.5 1 2.5h6c0-1 .3-1.8 1-2.5A6 6 0 0 0 12 3z"/></symbol>
<symbol id="i-wifi" viewBox="0 0 24 24"><path d="M5 12.5a10 10 0 0 1 14 0M8.5 16a5 5 0 0 1 7 0M12 20h.01"/></symbol>
<symbol id="i-bell" viewBox="0 0 24 24"><path d="M6 16v-5a6 6 0 0 1 12 0v5l2 2H4l2-2zM10 21h4"/></symbol>
<symbol id="i-power" viewBox="0 0 24 24"><path d="M12 3v9M6.4 6.6a8 8 0 1 0 11.2 0"/></symbol>
<symbol id="i-sun" viewBox="0 0 24 24"><circle cx="12" cy="12" r="4"/><path d="M12 2v2M12 20v2M2 12h2M20 12h2"/></symbol>
<symbol id="i-cam" viewBox="0 0 24 24"><path d="M4 7h3l2-2h6l2 2h3a1 1 0 0 1 1 1v10a1 1 0 0 1-1 1H4a1 1 0 0 1-1-1V8a1 1 0 0 1 1-1z"/><circle cx="12" cy="13" r="3.5"/></symbol>
<symbol id="i-list" viewBox="0 0 24 24"><path d="M8 6h13M8 12h13M8 18h13M3 6h.01M3 12h.01M3 18h.01"/></symbol>
<symbol id="i-out" viewBox="0 0 24 24"><path d="M15 4h3a2 2 0 0 1 2 2v12a2 2 0 0 1-2 2h-3M10 17l5-5-5-5M15 12H4"/></symbol>
</defs></svg>

<div class="cargando" id="vCarga">Cargando…</div>

<div class="login" id="vLogin" hidden>
  <form class="lbox" id="fLogin">
    <div class="logo"><svg class="i"><use href="#i-shield"/></svg></div>
    <h2>Residencial IoT</h2>
    <p><small id="modo"></small></p>
    <label>Usuario<input id="lu" autocomplete="username" required></label>
    <label>Contraseña<input id="lp" type="password" autocomplete="current-password" required></label>
    <button class="btn big" id="lBtn">Ingresar</button>
    <div class="err" id="lerr"></div>
  </form>
</div>

<div id="vApp" hidden>
<header><div class="hd">
  <div class="brand"><div class="logo"><svg class="i"><use href="#i-shield"/></svg></div>
    <div><h1>Residencial IoT</h1><small id="who">—</small></div></div>
  <div class="hr">
    <div class="chip" id="wifi"><svg class="i"><use href="#i-wifi"/></svg><span id="wTxt">Conectando…</span></div>
    <button class="btn ghost sm" id="bSalir" title="Cerrar sesión"><svg class="i"><use href="#i-out"/></svg><span class="q">Salir</span></button>
  </div>
</div></header>

<main>
  <div class="banner" id="banner" hidden>
    <svg class="i"><use href="#i-bell"/></svg>
    <div><b>Alarma activa</b><span id="bmsg"></span></div>
    <button class="btn bad sm" id="bsil">Silenciar</button>
  </div>
  <div class="banner warn" id="off" hidden>
    <svg class="i"><use href="#i-wifi"/></svg>
    <div><b id="offT">Sin conexión con el controlador</b><span id="offS">Reintentando automáticamente…</span></div>
  </div>

  <section class="sec" id="secAcc">
    <div class="sh"><h2>Primer piso · Accesos</h2></div>
    <div class="grid">
      <article class="card">
        <div class="ch"><div class="ti"><span class="ic"><svg class="i"><use href="#i-door"/></svg></span>
          <div><h3>Puerta principal</h3><small>Lector RFID y sensor magnético</small></div></div>
          <span class="badge" id="pBadge">—</span></div>
        <dl class="rows">
          <div><dt>Cerradura</dt><dd id="pLock">—</dd></div>
          <div><dt>Sensor magnético</dt><dd id="pSens">—</dd></div>
          <div><dt>Alarma</dt><dd id="pAl">—</dd></div>
        </dl>
        <p class="hint" id="pHint"></p>
      </article>
      <article class="card">
        <div class="ch"><div class="ti"><span class="ic"><svg class="i"><use href="#i-garage"/></svg></span>
          <div><h3>Cochera común</h3><small>Servomotor</small></div></div>
          <span class="badge" id="kBadge">—</span></div>
        <p class="hint">Abre o cierra la cochera desde cualquier lugar.</p>
        <button class="btn big" id="kBtn">—</button>
      </article>
    </div>
  </section>

  <section class="sec">
    <div class="sh"><div><h2 id="lTit">Departamentos · Iluminación</h2><small id="lTot"></small></div>
      <div class="acts" id="acts">
        <button class="btn ghost sm" id="lOn"><svg class="i"><use href="#i-sun"/></svg>Encender todos</button>
        <button class="btn ghost sm" id="lOff"><svg class="i"><use href="#i-power"/></svg>Apagar todos</button>
      </div></div>
    <div class="grid" id="pisos"></div>
  </section>

  <section class="sec">
    <div class="sh"><h2>Actividad</h2></div>
    <article class="card">
      <div class="ch"><div class="ti"><span class="ic"><svg class="i"><use href="#i-list"/></svg></span>
        <div><h3>Actividad reciente</h3><small id="logSub">—</small></div></div></div>
      <ul class="log" id="log"></ul>
    </article>
  </section>

  <section class="sec" id="secCam">
    <div class="sh"><h2>Vigilancia</h2></div>
    <article class="card">
      <div class="ch"><div class="ti"><span class="ic"><svg class="i"><use href="#i-cam"/></svg></span>
        <div><h3>Cámara de entrada</h3><small>ESP32-CAM · red local</small></div></div>
        <span class="badge" id="camBadge">Conectando…</span></div>
      <div class="cam"><img id="camImg" alt=""><span id="camMsg">Cargando video…</span></div>
      <button class="btn ghost sm" id="camRe">Reconectar cámara</button>
    </article>
  </section>
</main>
<footer id="foot"></footer>
</div>
<div id="toast" role="status"></div>

<script>
(()=>{
// ================= CONFIGURACION =================
// Direccion WebSocket de tu servidor EMQX (Overview -> WebSocket over TLS, puerto 8084).
// No es secreta: cada usuario escribe su propia clave al iniciar sesion.
// Si la cambias, ejecuta: python3 tools/generar_pagina.py
const MQTT_URL="wss://o60a1168.aka.us-east-1.emqxsl.com:8084/mqtt";
// Foto de la ESP32-CAM (solo funciona dentro de la red local)
const CAM="http://192.168.100.200/foto";
// =================================================

const NUBE=location.protocol==="https:";      // Vercel = https = nube ; ESP32 = http = local
const $=s=>document.querySelector(s);
const esc=s=>String(s).replace(/[&<>"']/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]));
const PIS=[2,3,4];
let S=null,R=0,tt,cli=null,yo=null,fails=0,edifOn=true,camIni=false;

const toast=m=>{const t=$("#toast");t.textContent=m;t.classList.add("show");clearTimeout(tt);tt=setTimeout(()=>t.classList.remove("show"),2800)};
const badge=(el,txt,cls)=>{el.textContent=txt;el.className="badge "+(cls||"")};
const hace=s=>s<5?"ahora":s<60?`hace ${s} s`:s<3600?`hace ${Math.floor(s/60)} min`:`hace ${Math.floor(s/3600)} h`;
const dur=s=>s<60?`${s} s`:s<3600?`${Math.floor(s/60)} min`:`${Math.floor(s/3600)} h ${Math.floor(s%3600/60)} min`;
const vista=v=>{$("#vCarga").hidden=v!=="carga";$("#vLogin").hidden=v!=="login";$("#vApp").hidden=v!=="app"};
const offline=(on,t,s)=>{$("#off").hidden=!on;if(on){$("#offT").textContent=t;$("#offS").textContent=s}$("#wifi").classList.toggle("off",on)};

$("#modo").textContent=NUBE?"Acceso remoto por internet":"Acceso en red local";

$("#pisos").innerHTML=PIS.map((n,p)=>`<article class="card" data-p="${p}">
 <div class="ch"><div class="ti"><span class="ic"><svg class="i"><use href="#i-bulb"/></svg></span>
 <div><h3>Piso ${n}</h3><small>Departamento · 5 luces</small></div></div><span class="badge" data-b>—</span></div>
 <button class="btn big" data-t>—</button>
</article>`).join("");

const recibir=d=>{S=d;R=Date.now();fails=0;render()};

// ---------------- Envio de comandos ----------------
const enviar=async(a,p,v)=>{
  if(NUBE){
    if(!cli||!cli.connected){toast("Sin conexión con la nube");return}
    if(!edifOn){toast("El edificio no está conectado a internet");return}
    cli.publish("edificio/cmd/"+yo,`${a},${p},${v}`,{qos:1});
    return;
  }
  try{
    const r=await fetch("/api/cmd?"+new URLSearchParams({a,p,v}),{method:"POST"});
    if(r.status===401){salir();return}
    if(r.status===403){toast("No tienes permiso para esto");return}
    if(!r.ok)throw 0;
    recibir(await r.json());
  }catch(e){toast("No se pudo enviar el comando")}
};

// ---------------- Modo local (ESP32) ----------------
const poll=async()=>{
  try{
    const r=await fetch("/api/estado",{cache:"no-store"});
    if(r.status===401){S=null;vista("login");return}
    if(!r.ok)throw 0;
    recibir(await r.json());vista("app");offline(false);
  }catch(e){if(++fails>=2&&S)offline(true,"Sin conexión con el controlador","Reintentando automáticamente…")}
};

// ---------------- Modo nube (Vercel + EMQX) ----------------
const conectarNube=(u,p)=>{
  if(MQTT_URL.includes("TU-SERVIDOR")){$("#lerr").textContent="Falta configurar MQTT_URL en index.html";vista("login");return}
  if(!window.mqtt){$("#lerr").textContent="No se pudo cargar MQTT";vista("login");return}
  if(cli)cli.end(true);
  yo=u;let ok=false;
  cli=mqtt.connect(MQTT_URL,{username:u,password:p,clientId:"web_"+u+"_"+Math.random().toString(16).slice(2,8),reconnectPeriod:3000,connectTimeout:8000});
  cli.on("connect",()=>{
    ok=true;sessionStorage.setItem("acc",JSON.stringify({u,p}));
    cli.subscribe(["edificio/estado/"+u,"edificio/online"],{qos:1});
    if(S)vista("app");else{vista("carga");$("#vCarga").textContent="Esperando datos del edificio…"}
    offline(!edifOn,"El edificio no está conectado a internet","Puedes usar el panel local dentro de la red WiFi.");
  });
  cli.on("message",(t,m)=>{
    const s=m.toString();
    if(t==="edificio/online"){edifOn=s==="1";offline(!edifOn,"El edificio no está conectado a internet","Puedes usar el panel local dentro de la red WiFi.");render();return}
    try{recibir(JSON.parse(s));vista("app")}catch(e){}
  });
  cli.on("error",e=>{
    if(ok)return;
    cli.end(true);cli=null;sessionStorage.removeItem("acc");vista("login");
    $("#lerr").textContent=(e&&(e.code===4||e.code===5))?"Usuario o contraseña incorrectos":"No se pudo conectar a la nube";
  });
  cli.on("offline",()=>{if(ok)offline(true,"Sin conexión a internet","Reintentando automáticamente…")});
};

// ---------------- Login / salir ----------------
$("#fLogin").addEventListener("submit",async e=>{
  e.preventDefault();
  const u=$("#lu").value.trim(),p=$("#lp").value;
  $("#lerr").textContent="";$("#lBtn").disabled=true;
  if(NUBE){conectarNube(u,p)}
  else{
    try{
      const r=await fetch("/api/login",{method:"POST",body:new URLSearchParams({u,p})});
      if(r.ok){recibir(await r.json());vista("app")}
      else $("#lerr").textContent="Usuario o contraseña incorrectos";
    }catch(x){$("#lerr").textContent="No se pudo conectar"}
  }
  $("#lBtn").disabled=false;$("#lp").value="";
});

const salir=()=>{
  S=null;
  if(NUBE){if(cli)cli.end(true);cli=null;sessionStorage.removeItem("acc")}
  else fetch("/api/salir",{method:"POST"}).catch(()=>{});
  vista("login");
};
$("#bSalir").onclick=salir;

// ---------------- Botones ----------------
$("#pisos").addEventListener("click",e=>{
  const b=e.target.closest("[data-t]");if(!b||!S)return;
  const p=+b.closest("[data-p]").dataset.p;
  enviar("piso",p,S.pisos[p]?0:1);
});
$("#lOn").onclick=()=>enviar("luces",-1,1);
$("#lOff").onclick=()=>enviar("luces",-1,0);
$("#kBtn").onclick=()=>S&&enviar("cochera",-1,S.coch?0:1);
$("#bsil").onclick=()=>enviar("silenciar",-1,0);

// ---------------- Dibujar ----------------
const render=()=>{
  if(!S)return;
  const adm=S.rol==="admin",ahora=S.up+Math.floor((Date.now()-R)/1000);
  $("#who").textContent=adm?"Administrador":`Departamento · Piso ${S.piso+2}`;
  $("#secAcc").hidden=!adm;$("#acts").hidden=!adm;
  $("#secCam").hidden=!adm||NUBE;
  $("#lTit").textContent=adm?"Departamentos · Iluminación":"Mi departamento · Iluminación";
  $("#logSub").textContent=adm?"Todo el edificio":"Solo tu departamento";

  if(NUBE)$("#wTxt").innerHTML=edifOn?`Nube<span class="q"> · en línea</span>`:`Nube<span class="q"> · edificio sin internet</span>`;
  else{const q=S.rssi>-60?"Excelente":S.rssi>-70?"Buena":S.rssi>-80?"Regular":"Débil";$("#wTxt").innerHTML=`${S.ip}<span class="q"> · ${q}</span>`}

  const al=adm&&S.est==="alarma";
  $("#banner").hidden=!al;
  if(al){$("#bmsg").textContent=S.sil?"Silenciada. Cierre la puerta para restablecer.":"Apertura sin tarjeta autorizada.";$("#bsil").hidden=S.sil}

  if(adm){
    const e=S.est;
    badge($("#pBadge"),e==="alarma"?"ALARMA":e==="desbloqueada"?"Desbloqueada":"Bloqueada",e==="alarma"?"bad":e==="desbloqueada"?"acc":"ok");
    $("#pLock").textContent=e==="desbloqueada"?"Desbloqueada":"Bloqueada";
    $("#pSens").textContent=S.ab?"Abierta":"Cerrada";
    $("#pAl").textContent=e==="alarma"?(S.sil?"Silenciada":"Sonando"):"Normal";
    $("#pHint").textContent=e==="alarma"?"Pase una tarjeta autorizada o cierre la puerta.":e==="desbloqueada"?"Acceso autorizado. La puerta puede abrirse.":"Esperando una tarjeta autorizada.";
    badge($("#kBadge"),S.coch?"Abierta":"Cerrada",S.coch?"warn":"ok");
    $("#kBtn").textContent=S.coch?"Cerrar cochera":"Abrir cochera";
    $("#kBtn").className="btn big"+(S.coch?" ghost":"");
  }

  let tot=0,vis=0;
  document.querySelectorAll("#pisos [data-p]").forEach(c=>{
    const p=+c.dataset.p,v=S.pisos[p];
    c.hidden=v<0;if(v<0)return;vis++;
    const on=v===1;if(on)tot++;
    c.classList.toggle("lit",on);
    badge(c.querySelector("[data-b]"),on?"Encendido":"Apagado",on?"warn":"");
    const b=c.querySelector("[data-t]");
    b.textContent=on?"Apagar luces":"Encender luces";
    b.className="btn big"+(on?" ghost":"");
  });
  $("#lTot").textContent=adm?`${tot} de 3 departamentos encendidos`:(tot?"Luces encendidas":"Luces apagadas");

  $("#log").innerHTML=S.log.length?S.log.map(x=>`<li><span class="k k${x.k}"></span><span>${esc(x.m)}</span><time>${hace(Math.max(0,ahora-x.t))}</time></li>`).join(""):'<li class="empty">Sin actividad todavía.</li>';
  $("#foot").textContent=NUBE?"Residencial IoT · acceso remoto":`ESP32 · encendido hace ${dur(ahora)} · ${S.ip}`;

  if(adm&&!NUBE&&!camIni){camIni=true;setTimeout(camConectar,1500)}
};
setInterval(render,5000);

// ---------------- Camara (solo admin, solo red local) ----------------
const img=$("#camImg"),cMsg=$("#camMsg"),cBd=$("#camBadge");
let cFallos=0,cTimer;
const camSig=()=>{
  if(document.hidden||$("#secCam").hidden){cTimer=setTimeout(camSig,1000);return}
  const im=new Image();
  const lim=setTimeout(()=>{im.src="";camFalla()},5000);
  im.onload=()=>{clearTimeout(lim);cFallos=0;img.src=im.src;img.style.display="";cMsg.textContent="";badge(cBd,"En vivo","ok");cTimer=setTimeout(camSig,120)};
  im.onerror=()=>{clearTimeout(lim);camFalla()};
  im.src=CAM+"?t="+Date.now();
};
const camFalla=()=>{
  cFallos++;
  if(cFallos>=3){img.style.display="none";cMsg.textContent="Cámara sin conexión";badge(cBd,"Sin señal","bad")}
  clearTimeout(cTimer);cTimer=setTimeout(camSig,cFallos>=3?3000:500);
};
const camConectar=()=>{clearTimeout(cTimer);cFallos=0;cMsg.textContent="Cargando video…";badge(cBd,"Conectando…","");camSig()};
$("#camRe").onclick=camConectar;

// ---------------- Inicio ----------------
if(NUBE){
  const sc=document.createElement("script");
  sc.src="https://cdn.jsdelivr.net/npm/mqtt@5.10.1/dist/mqtt.min.js";
  sc.onload=()=>{const a=JSON.parse(sessionStorage.getItem("acc")||"null");if(a)conectarNube(a.u,a.p);else vista("login")};
  sc.onerror=()=>{vista("login");$("#lerr").textContent="No se pudo cargar MQTT"};
  document.head.appendChild(sc);
}else{
  poll();
  setInterval(()=>{if(!document.hidden&&S)poll()},2000);
  document.addEventListener("visibilitychange",()=>{if(!document.hidden&&S)poll()});
}
})();
</script></body></html>
)rawliteral";
