   #pragma once
   #include <pgmspace.h>

   const char INDEX_sHTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>AGGE DRAW</title>
<style>
:root{
  --bg:#3a3a3a; --panel:#2e2e2e; --line:#5a5a5a;
  --txt:#f0f0f0; --muted:#a8a8a8;
  --accent:#4a90e2; --teal:#0d9488; --pad:20px;
}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
body{margin:0;background:var(--bg);color:var(--txt);
  font-family:-apple-system,system-ui,sans-serif;
  padding:var(--pad);max-width:430px;margin:0 auto}
button{user-select:none;-webkit-user-select:none;-webkit-touch-callout:none;touch-action:manipulation}

header{display:flex;align-items:center;gap:10px;padding-bottom:14px}
header svg{width:32px;height:32px;flex:none}
header h1{margin:0;font-size:18px;font-weight:500;letter-spacing:1px}
hr{border:0;border-top:1px solid var(--line);margin:0 0 16px}

.tabs{display:flex;gap:8px;margin-bottom:12px}
.tabs button{flex:1 1 0;min-width:0;height:38px;border:0;border-radius:19px;
  background:#6b6b6b;color:var(--txt);font-size:13px;font-family:inherit}
.tabs button.on{background:var(--accent)}

#area{width:100%;aspect-ratio:210/297;background:var(--panel);
  border:1px solid #1a1a1a;border-radius:4px;overflow:hidden;position:relative}
#area.white{background:#fff}
.hint{position:absolute;inset:0;display:flex;flex-direction:column;
  align-items:center;justify-content:center;gap:8px;color:var(--muted);font-size:13px;text-align:center;padding:0 20px}
#placeHint{pointer-events:none;background:rgba(0,0,0,.55);color:#fff}
#svgPreview{display:none;width:100%;height:100%;object-fit:contain;background:#fff}
#svgRemove{display:none;position:absolute;top:6px;right:6px;width:26px;height:26px;border-radius:50%;
  background:rgba(0,0,0,.6);color:#fff;border:0;font-size:14px;z-index:2;align-items:center;justify-content:center}
canvas{display:block;width:100%;height:100%;touch-action:none}

.grid{display:grid;grid-template-columns:1fr 1fr;gap:8px;padding:10px;height:100%;overflow-y:auto}
.grid div{background:#d8d8d8;border-radius:4px;border:2px solid transparent;
  display:flex;flex-direction:column;align-items:center;justify-content:center;font-size:10px;color:#333;min-height:70px;padding:6px}
.grid div.on{border-color:var(--accent);background:#e8f0fc}
.grid svg{width:36px;height:36px;display:block;margin-bottom:4px}
.grid svg *{fill:none;stroke:#333;stroke-width:5;stroke-linejoin:round;stroke-linecap:round}
.grid div.on svg *{stroke:var(--accent)}
.grid svg.fino *{stroke-width:2.2}

.legend{font-size:11px;color:var(--muted);text-align:center;margin:8px 0}

#thickBar{display:none;align-items:center;gap:10px;padding:8px 10px;
  border:1px solid var(--line);border-radius:6px;margin-bottom:8px;background:var(--panel)}
#imgBar{display:none;flex-direction:column;gap:8px;padding:8px 10px;
  border:1px solid var(--line);border-radius:6px;margin-bottom:8px;background:var(--panel)}
#imgBar .seg{display:flex;gap:6px}
#imgBar .seg button{flex:1 1 0;min-width:0;height:30px;border:0;border-radius:15px;
  background:#6b6b6b;color:var(--txt);font-size:12px;font-family:inherit}
#imgBar .seg button.on{background:var(--accent)}
#imgBar .lim{display:flex;align-items:center;gap:10px;font-size:11px;color:var(--muted)}
#imgBar .lim input{flex:1}
#imgBar .lim #limVal{width:28px;text-align:right;flex:none}
#imgBar .inv{display:flex;align-items:center;gap:6px;font-size:12px;color:var(--muted)}
#textSizeBar{display:none;align-items:center;gap:10px;padding:8px 10px;
  border:1px solid var(--line);border-radius:6px;margin-bottom:8px;background:var(--panel)}
#textSizeBar span{flex:none;color:var(--muted)}
#thickPreview{width:4px;height:4px;border-radius:50%;background:#fff;flex:none}
#thickBar input{flex:1}
#thickVal{font-size:11px;color:var(--muted);width:28px;text-align:right;flex:none}

#tools{display:none;align-items:center;gap:6px;padding:8px;
  border:1px solid var(--line);border-radius:6px;margin-bottom:12px}
#tools button{background:none;border:0;color:var(--txt);font-size:16px;padding:4px 6px;flex:none;border-radius:8px}
#tools button.on{background:var(--accent)}

#send{width:100%;height:48px;border:0;border-radius:24px;
  background:#fff;color:#111;font-size:15px;font-weight:500;font-family:inherit}
#send:disabled{opacity:.5}
#status{font-size:12px;color:var(--muted);text-align:center;margin-top:10px;min-height:16px}

#thanks{display:none;flex-direction:column;align-items:center;text-align:center;padding:30px 0 10px}
#thanks .ok{width:56px;height:56px;border-radius:50%;background:var(--teal);
  display:flex;align-items:center;justify-content:center;font-size:28px;margin-bottom:14px}
#thanks h2{margin:0 0 6px;font-size:18px;font-weight:500}
#thanks p{margin:0 0 20px;font-size:13px;color:var(--muted)}
.pbar{width:100%;height:6px;background:var(--panel);border-radius:3px;overflow:hidden;margin-bottom:6px}
.pbar div{height:100%;width:0%;background:var(--accent);transition:width .4s}
#pct{font-size:12px;color:var(--muted);margin-bottom:16px}
#log{width:100%;text-align:left;font-size:12px;color:var(--muted);
  background:var(--panel);border-radius:6px;padding:10px;height:120px;
  overflow-y:auto;margin-bottom:16px;font-family:monospace;list-style:none}
#log li{padding:2px 0}
#log li:before{content:"> "}
#newBtn{width:100%;height:44px;border-radius:22px;border:1px solid var(--line);
  background:none;color:var(--txt);font-size:14px;font-family:inherit}
#cancelBtn{width:100%;height:44px;border:0;border-radius:22px;
  background:#c62828;color:#fff;font-size:14px;font-weight:600;font-family:inherit;
  margin-bottom:10px}
#cancelBtn:disabled{opacity:.55}
</style>
</head>
<body>

<header>
  <svg viewBox="0 0 90 90" aria-hidden="true">
    <rect x="5" y="5" width="80" height="80" rx="8" fill="none" stroke="#fff" stroke-width="5"/>
    <path d="M14 70C34 25 62 25 88 5" fill="none" stroke="#0d9488" stroke-width="5" stroke-linecap="round"/>
  </svg>
  <h1>AGGE DRAW</h1>
</header>
<hr>

<div id="main">
  <div class="tabs">
    <button class="on" data-t="svg">SVG</button>
    <button data-t="draw">Desenhar</button>
    <button data-t="tpl">Modelos</button>
  </div>

  <div id="area">
    <div class="hint" id="hint">
      <span style="font-size:26px">&#8679;</span>
      Toque para escolher um SVG ou imagem
    </div>
    <img id="svgPreview" alt="Pre-visualizacao do SVG">
    <button id="svgRemove" title="Remover imagem">&times;</button>
    <canvas id="cv" style="display:none"></canvas>
    <div class="grid" id="grid" style="display:none"></div>
    <div class="hint" id="placeHint" style="display:none">Toque no desenho para posicionar o texto</div>
  </div>

  <div class="legend" id="legend">Area util A4 &middot; 210 &times; 297 mm</div>

  <div id="imgBar">
    <div class="seg">
      <button data-m="auto" class="on">Auto</button>
      <button data-m="cont">Contorno</button>
      <button data-m="linha">Linha central</button>
    </div>
    <div class="lim">
      <span>Limiar</span>
      <input type="range" id="limiar" min="40" max="230" value="128">
      <span id="limVal">128</span>
    </div>
    <label class="inv"><input type="checkbox" id="inv"> Inverter (desenho claro em fundo escuro)</label>
  </div>
  <div id="textSizeBar">
    <span>A</span>
    <input type="range" id="textSize" min="0.6" max="2.2" step="0.1" value="1">
    <span style="font-size:18px">A</span>
  </div>
  <div id="thickBar">
    <span id="thickPreview"></span>
    <input type="range" id="thickSlider" min="1" max="10" value="2">
    <span id="thickVal">2px</span>
  </div>
  <div id="tools">
    <button id="pen" class="on">&#9998;</button>
    <button id="eraser">&#9003;</button>
    <button id="txt" title="Adicionar texto">T</button>
    <button id="undo">&#8630;</button>
    <button id="redo">&#8631;</button>
    <button id="clr">&#128465;</button>
  </div>

  <button id="send">Confirmar e Enviar</button>
  <div id="status"></div>
</div>

<div id="thanks">
  <div class="ok">&#10003;</div>
  <h2>Obrigado pelo envio!</h2>
  <p>Seu desenho entrou na fila de plotagem</p>
  <div class="pbar"><div id="pfill"></div></div>
  <div id="pct">0%</div>
  <ul id="log"></ul>
  <button id="cancelBtn" type="button">⏹ Cancelar desenho</button>
  <button id="newBtn">Novo desenho</button>
</div>

<input type="file" id="file" accept=".svg,image/*" hidden>

<script>
var A=document.getElementById('area'),H=document.getElementById('hint'),
    C=document.getElementById('cv'),G=document.getElementById('grid'),
    T=document.getElementById('tools'),TB=document.getElementById('thickBar'),
    S=document.getElementById('status'),LG=document.getElementById('legend'),
    MAIN=document.getElementById('main'),THANKS=document.getElementById('thanks'),
    SVGP=document.getElementById('svgPreview'),PH=document.getElementById('placeHint'),
    tab='svg', mode='pen', curWidth=2, pendingText=null, textScale=1;

/* ---------- modelos com previa em svg ---------- */
var TPL=[
 {name:'Gato', svg:'<svg class="fino" viewBox="0 0 100 100"><path d="M17.7 31.2 L22.9 33.2"/><path d="M95.9 31.6 L94.1 32.8 L91.6 34 L85.8 35.4"/><path d="M22.9 33.2 L24.7 27.4 L28.1 21.3 L26.3 5 L26.6 3.8 L26.9 3.6 L27.6 3.8 L37.9 10.5 L39 11 L42.4 10.1 L47.3 9.2 L52.2 9.2 L55.1 9.5 L56.1 8.8 L62.8 2.5 L63.9 2 L64.5 2.7 L67.1 12.6 L70.8 15.7 L74.7 19.8 L76.2 22.6 L77.2 25.1 L78.4 29.9 L81.1 31.3 L83.4 32.9 L84.6 34.1 L84.9 35.2"/><path d="M22.9 33.2 L22.9 33.8"/><path d="M22.9 33.8 L24.7 34.2 L27.8 35.8 L29.4 37"/><path d="M22.9 33.8 L22.5 35.6 L22.5 37.9 L23.1 41.3"/><path d="M84.9 35.2 L85.8 35.4"/><path d="M85.8 35.4 L86.5 38.3 L86.3 41.5"/><path d="M29.8 40.4 L26.5 41.2 L23.6 41.3"/><path d="M18.4 41.2 L18.6 41 L23.1 41.3"/><path d="M84.7 41.2 L86.3 41.5"/><path d="M23.1 41.3 L23.6 41.3"/><path d="M23.6 41.3 L23.8 42.6 L24.4 44.1 L26.9 47.7 L30.5 51.3 L34.6 54.1 L35.2 55.1"/><path d="M86.3 41.9 L89.7 42.4 L94.6 42.4"/><path d="M86.3 41.9 L85 45.3 L82.9 48.4 L79.4 51.5 L76.2 53.6 L71.9 55.5 L66.4 57.1 L61.9 58 L55.1 58.7"/><path d="M35.2 55.1 L37 55.3 L40.4 56.9"/><path d="M35.2 55.1 L32.1 56.2 L28.5 58.4 L25.1 61 L22.9 63.6 L22.4 65.2 L22.5 66.3 L25.1 72.6"/><path d="M40.4 56.9 L47.3 58.1 L55.1 58.7"/><path d="M40.4 56.9 L40.2 59.2 L38.8 61.4 L33.2 65.8 L32.7 66.5 L32.9 67.5 L35.1 70.6 L35.8 72.1 L36 73.7 L35.4 76"/><path d="M55.1 58.7 L55.6 61"/><path d="M55.6 61 L56.9 61.5 L60.5 64.7 L62.8 65.9 L64.1 65.7 L66.8 63.3 L68.6 62.1 L69.9 61.8 L71.3 61.9 L72.4 62.4 L73.6 63.6 L74 64.8 L73.9 66.1 L73 67.9 L70.8 70.4 L67.5 72.8 L64.8 73.7 L61.6 73.7 L58.7 72.7 L56.5 71.4 L53.8 69.2"/><path d="M55.6 61 L55.1 65.2 L53.9 68.1 L53.8 69.2"/><path d="M53.8 69.2 L53.1 69.7 L51.1 72.8 L49 75.3 L48.9 76 L49.3 76.6 L55.8 82.9 L61.9 88.1 L63.2 88.3 L65.9 88 L68.6 88 L72.2 88.6 L74.2 89.5 L75.6 90.8 L76 92.1 L75.9 94.3 L74.9 95.5 L72.2 96.9 L67.3 97.5 L60.8 97.3 L58.5 96.8 L52.2 91.4 L41.9 81.6 L40.6 80.6 L39.9 80.4"/><path d="M25.1 72.6 L24.9 72.8 L23.6 72.6 L21.5 71.9 L19.8 71.3 L17.5 69.7 L14 65.7 L9.7 59.4 L8.6 58.7 L7.2 58.5 L5.9 59.1 L4.8 60.7 L4.3 62.7 L4.1 63.9 L4.3 65.9 L5.1 69 L6.6 71.7 L8.6 74 L11.3 76 L16 77.9 L19.8 78.6 L23.3 78.7 L24 79.1"/><path d="M25.1 72.6 L28.1 75.7 L28.7 76.6"/><path d="M35.4 76 L33.4 76.9 L31.9 77.1 L28.7 76.6"/><path d="M35.4 76 L39.2 79.3 L39.9 80.4"/><path d="M28.7 76.6 L26.3 78.3 L24 79.1"/><path d="M24 79.1 L22.7 80.3 L18.9 81.9 L16.9 82 L14.6 81.5 L13 82 L11.8 83.1 L11.3 84.9 L12.5 88.9 L13.6 91 L15.9 94.1 L18.9 96.9 L20.7 97.8 L22 98 L24.2 97.6 L25.3 96.8 L25.9 95.9 L25.9 93.2 L23.9 89.2 L24.2 88.4 L29.2 86.5 L33 84.7 L39.9 80.4"/><path d="M64.7 15.9 L66.6 16.2 L69.3 17.4 L71.3 19.1 L72.9 21.1 L74 23.1 L74.9 25.8 L75.1 29.2 L74.3 31.4 L73.3 32.4 L72.2 32.9 L69.5 32.9 L66.8 31.7 L64.1 29.2 L62.1 26.2 L60.8 22.2 L60.9 19.7 L61.3 18.4 L62.1 17.3 L63.2 16.5 L64.6 15.9 Z"/><path d="M40.3 18.8 L41.5 18.8 L43.1 19.2 L45.5 20.5 L48.4 23.5 L50 26.2 L50.6 28 L50.9 29.8 L50.6 33 L49.5 35 L47.8 36 L46 36.3 L44.4 36.1 L41.7 34.9 L39.2 32.7 L37 29.2 L36.1 26 L36.1 23.6 L36.4 22.4 L37.1 20.9 L38.1 19.8 L40.2 18.8 Z"/><path d="M47.9 40.5 L53.6 41.9 L58.9 42.8 L60.7 43 L71.3 42.9 L71.5 43.5 L70.9 45.1 L68.6 48.6 L66.1 50.7 L64.5 51.6 L62.3 52.4 L59.4 52.9 L55.4 52.7 L52.7 52 L50.2 50.4 L48.4 48.2 L47.6 46 L47.1 43.2 L47.1 41.5 L47.3 41 L47.8 40.5 Z"/><path d="M71.3 28.8 L70.1 28.6 L69.3 27.6 L69.3 26.1 L69.8 25.5 L70.5 25.1 L71.1 25.1 L71.7 25.3 L72.4 26.2 L72.4 27.6 L72 28.2 L71.3 28.7 Z"/><path d="M46.7 31.6 L45.5 31.3 L44.9 30.3 L45 28.8 L45.5 28.2 L46 27.9 L46.7 27.9 L47.4 28.2 L48.1 29.2 L47.9 30.7 L47.5 31.2 L46.8 31.6 Z"/><path d="M63.1 38.3 L62 38.3 L60.4 37.8 L58.5 36.7 L57.3 35.6 L56.5 34.4 L56.5 33.6 L57 32.9 L58.2 32.5 L59.9 32.3 L63.4 32.3 L64.9 32.5 L66.1 33.1 L66.3 33.6 L66.3 34.2 L65.6 36.1 L64.3 37.7 L63.2 38.3 Z"/></svg>'},
 {name:'Estrela', path:'M50 6 L61 38 L96 38 L68 59 L79 94 L50 73 L21 94 L32 59 L4 38 L39 38 Z'},
 {name:'Coracao', path:'M50 88 L18 55 C0 36 8 12 30 10 C40 9 48 17 50 27 C52 17 60 9 70 10 C92 12 100 36 82 55 Z'},
 {name:'Arvore', path:'M50 12 L26 44 L40 44 L14 74 L38 74 L38 92 L62 92 L62 74 L86 74 L60 44 L74 44 Z'},
 {name:'UTFPR', svg:'<svg class="fino" viewBox="0 0 100 100"><path d="M16.9 65.4 L12.2 65.4 L9.7 65 L7.9 64.4 L6.9 63.9 L5.7 63.2 L4 61.5 L3.3 60.3 L2.4 57.9 L2 55.2 L2 34.9 L2.3 34.6 L7.7 34.6 L8 34.7 L8 53.1 L8.4 56.2 L9.3 58.2 L10.3 59.5 L11.1 60 L12.2 60.5 L14.3 60.8 L15.7 60.7 L16.6 60.5 L18.3 59.6 L19.5 58.2 L20.3 56.2 L20.8 53.5 L20.8 34.9 L20.9 34.6 L64.1 34.6 L64.3 34.7 L64.4 39 L64.1 39.3 L40.4 39.3 L40 39.4 L40 64.5 L39.8 64.9 L34 64.9 L33.9 39.4 L33.5 39.3 L26.9 39.3 L26.8 39.7 L26.8 55.4 L26.6 57.1 L25.9 59.2 L24.7 61.5 L23.7 62.6 L22.4 63.7 L19.8 64.7 L17.1 65.3 Z"/><path d="M70.4 64.9 L67.4 64.9 L67.1 64.5 L67.1 47.3 L67.2 46.9 L74.5 46.9 L76.7 47 L77.6 47.2 L78.5 47.7 L79.6 48.7 L80.4 49.9 L80.8 51.2 L80.8 53.3 L80.6 54.4 L79.9 55.7 L78.7 57 L77.5 57.6 L76.5 57.8 L74.5 58 L70.8 58.1 L70.6 58.2 L70.5 64.8 Z"/><path d="M97.9 64.9 L93.9 64.8 L91 60.4 L89.2 58.1 L88.1 57.5 L86.1 57.3 L85.7 57.4 L85.6 57.8 L85.6 64.7 L85.2 64.9 L82.1 64.8 L82.1 47.3 L82.2 46.9 L90 46.9 L92.5 47 L94.2 47.4 L94.7 47.7 L95.6 48.6 L96.2 49.4 L96.7 50.6 L96.8 52.1 L96.5 53.8 L96 54.7 L95 55.8 L93.8 56.4 L92.3 56.9 L92.3 57.1 L94.5 59 L96.7 62.4 L98 64.6 L98 64.8 Z"/><path d="M54.3 65 L49.4 65 L49 64.7 L49 47.3 L49.4 47 L63.9 47 L64.3 47.1 L64.3 51.2 L64.2 51.6 L55 51.6 L54.7 51.8 L54.6 64.5 L54.4 65 Z"/><path d="M74.1 55 L75.7 54.7 L76.2 54.5 L76.8 53.8 L77.1 53.1 L77.2 52.3 L77.1 51.6 L76.8 51.1 L76.2 50.4 L75.1 49.9 L70.8 49.9 L70.6 50.2 L70.6 55 L71 55.1 L74.1 55.1 Z"/><path d="M90.7 54.5 L92.1 54.1 L92.9 53.2 L93.2 51.9 L92.9 51.1 L92.5 50.5 L91.4 49.9 L85.8 49.9 L85.6 50.2 L85.7 54.4 L86.1 54.6 L90.6 54.5 Z"/><path d="M47.3 65 L41.8 65 L41.4 64.7 L41.4 40.9 L41.6 40.6 L63.9 40.6 L64.3 40.7 L64.3 45 L64.2 45.4 L48 45.4 L47.6 45.6 L47.4 65 Z"/></svg>'},
 {name:'Engrenagem', gear:true}
];
TPL.forEach(function(t,i){
  var svg;
  if(t.svg){
    svg=t.svg;
  } else if(t.gear){
    var teeth='';
    for(var k=0;k<8;k++){ teeth+='<rect x="46" y="4" width="8" height="14" transform="rotate('+(k*45)+' 50 50)"/>'; }
    svg='<svg viewBox="0 0 100 100">'+teeth+'<circle cx="50" cy="50" r="26"/><circle cx="50" cy="50" r="10"/></svg>';
  } else {
    svg='<svg viewBox="0 0 100 100"><path d="'+t.path+'"/></svg>';
  }
  t.svgStr=svg.replace('<svg ','<svg xmlns="http://www.w3.org/2000/svg" ');
  var d=document.createElement('div');d.dataset.i=i;
  d.innerHTML=svg+'<span>'+t.name+'</span>';
  d.onclick=function(){
    [].forEach.call(G.children,function(c){c.classList.remove('on')});
    d.classList.add('on');
  };
  G.appendChild(d);
});

/* ---------- fonte de traco unico (stick font), grade 0-3 x 0-5 ---------- */
var TL=[0,0],TM=[1.5,0],TR=[3,0],uM=[1.5,1.25],
    ML=[0,2.5],MM=[1.5,2.5],MR=[3,2.5],
    BL=[0,5],BM=[1.5,5],BR=[3,5];
function seg(name){
  var s={top:[TL,TR],topleft:[TL,ML],topright:[TR,MR],middle:[ML,MR],
    bottomleft:[ML,BL],bottomright:[MR,BR],bottom:[BL,BR]};
  return s[name];
}
var DIGITS={
  '0':['top','topleft','topright','bottomleft','bottomright','bottom'],
  '1':['topright','bottomright'],
  '2':['top','topright','middle','bottomleft','bottom'],
  '3':['top','topright','middle','bottomright','bottom'],
  '4':['topleft','topright','middle','bottomright'],
  '5':['top','topleft','middle','bottomright','bottom'],
  '6':['top','topleft','middle','bottomleft','bottomright','bottom'],
  '7':['top','topright'],
  '8':['top','topleft','topright','middle','bottomleft','bottomright','bottom'],
  '9':['top','topleft','topright','middle','bottomright','bottom']
};
var LETTERS={
  A:[[BL,TM,BR],[ML,MR]], B:[[TL,BL],[TL,TR,MR,ML],[ML,BR,BL]],
  C:[[TR,TL,BL,BR]], D:[[TL,BL],[TL,TR,BR,BL]],
  E:[[TR,TL,BL,BR],[ML,MR]], F:[[BL,TL,TR],[ML,MR]],
  G:[[TR,TL,BL,BR,MR],[MM,MR]], H:[[TL,BL],[TR,BR],[ML,MR]],
  I:[[TL,TR],[TM,BM],[BL,BR]], J:[[TR,BR,BL]],
  K:[[TL,BL],[TR,ML,BR]], L:[[TL,BL,BR]],
  M:[[BL,TL,uM,TR,BR]], N:[[BL,TL,BR,TR]],
  O:[[TL,TR,BR,BL,TL]], P:[[BL,TL,TR,MR,ML]],
  Q:[[TL,TR,BR,BL,TL],[[1.8,3.5],BR]], R:[[BL,TL,TR,MR,ML],[ML,BR]],
  S:[[TR,TL,ML,MR,BR,BL]], 
  T:[[TL,TR],[TM,BM]],
  U:[[TL,BL,BR,TR]], 
  V:[[TL,BM,TR]],
  W:[[TL,BL,MM,BR,TR]], 
  X:[[TL,BR],[TR,BL]],
  Y:[[TL,MM],[TR,MM],[MM,BM]],
  Z:[[TL,TR,BL,BR]],
  '.':[[[1.4,4.9],[1.6,5]]], ',':[[[1.4,4.9],[1.7,5.3]]], '-':[[ML,MR]]
};
function glyphStrokes(ch){
  if(ch===' ') return [];
  if(DIGITS[ch]) return DIGITS[ch].map(seg);
  if(LETTERS[ch]) return LETTERS[ch];
  return [];
}

/* ---------- estado do canvas: traco, zoom/pan, pressao ---------- */
var ctx,strokes=[],redoStack=[],cur=null,lastStroke=null;
var scale=1,panX=0,panY=0,pinch=null,lastTap=0;
var activePointers=new Map();

function dist(a,b){var dx=a.x-b.x,dy=a.y-b.y;return Math.sqrt(dx*dx+dy*dy);}
function mid(a,b){return {x:(a.x+b.x)/2,y:(a.y+b.y)/2};}
function applyTransform(){ C.style.transformOrigin='0 0'; C.style.transform='translate('+panX+'px,'+panY+'px) scale('+scale+')'; }
function resetZoom(){ scale=1;panX=0;panY=0;applyTransform(); }

function initCanvas(){
  var r=A.getBoundingClientRect();
  C.width=r.width;C.height=r.height;
  resetZoom();
  ctx=C.getContext('2d');redraw();
}
function redraw(){
  ctx.clearRect(0,0,C.width,C.height);
  ctx.lineCap='round';ctx.lineJoin='round';ctx.strokeStyle='#111';ctx.fillStyle='#111';
  strokes.forEach(function(s){
    var p=s.p;
    if(p.length===1){
      ctx.beginPath();ctx.arc(p[0].x,p[0].y,(s.w||2)/2,0,Math.PI*2);ctx.fill();return;
    }
    ctx.lineWidth=s.w||2;
    ctx.beginPath();
    p.forEach(function(pt,i){ i?ctx.lineTo(pt.x,pt.y):ctx.moveTo(pt.x,pt.y); });
    ctx.stroke();
  });
}
function toLocal(cx,cy){
  var r=A.getBoundingClientRect();
  return {x:(cx-r.left-panX)/scale, y:(cy-r.top-panY)/scale};
}
function eraseAt(lp){
  var R=14,before=strokes.length;
  strokes=strokes.filter(function(s){
    return !s.p.some(function(pt){var dx=pt.x-lp.x,dy=pt.y-lp.y;return dx*dx+dy*dy<R*R;});
  });
  if(strokes.length!==before){ redoStack=[]; redraw(); }
}
function placeText(anchor){
  var x=anchor.x,y=anchor.y,lw=22*textScale,lh=34*textScale,gap=6*textScale;
  pendingText.split('').forEach(function(ch){
    glyphStrokes(ch).forEach(function(stroke){
      strokes.push({w:2, p:stroke.map(function(pt){return {x:x+pt[0]*(lw/3),y:y+pt[1]*(lh/5)};})});
    });
    x+=lw+gap;
  });
  redoStack=[]; redraw();
}

 C.addEventListener('pointerdown', function(e){
  activePointers.set(e.pointerId,{x:e.clientX,y:e.clientY});
  if(activePointers.size===1){
    e.preventDefault();
    var lp=toLocal(e.clientX,e.clientY);
    if(pendingText){ placeText(lp); pendingText=null; PH.style.display='none'; document.getElementById('textSizeBar').style.display='none'; return; }
    var now=Date.now();
    if(now-lastTap<300){
      if(lastStroke && lastStroke.p.length<=2){ var idx=strokes.indexOf(lastStroke); if(idx>-1) strokes.splice(idx,1); }
      resetZoom(); lastTap=0; redraw(); return;
    }
    lastTap=now;
    if(mode==='erase'){ eraseAt(lp); return; }
    cur={w:curWidth,p:[{x:lp.x,y:lp.y}]};
    strokes.push(cur); redoStack=[];
  } else if(activePointers.size===2){
    if(cur){ var idx2=strokes.indexOf(cur); if(idx2>-1) strokes.splice(idx2,1); cur=null; redraw(); }
    var pts=Array.from(activePointers.values());
    pinch={d0:dist(pts[0],pts[1]),mid0:mid(pts[0],pts[1]),scale0:scale,pan0:{x:panX,y:panY}};
  }
});
C.addEventListener('pointermove', function(e){
  if(!activePointers.has(e.pointerId)) return;
  activePointers.set(e.pointerId,{x:e.clientX,y:e.clientY});
  if(activePointers.size===1 && cur){
    e.preventDefault();
    var lp=toLocal(e.clientX,e.clientY);
    cur.p.push({x:lp.x,y:lp.y});
    redraw();
  } else if(activePointers.size===1 && mode==='erase'){
    eraseAt(toLocal(e.clientX,e.clientY));
  } else if(activePointers.size===2 && pinch){
    e.preventDefault();
    var pts=Array.from(activePointers.values());
    var d1=dist(pts[0],pts[1]),mid1=mid(pts[0],pts[1]);
    scale=Math.min(4,Math.max(1,pinch.scale0*(d1/pinch.d0)));
    panX=pinch.pan0.x+(mid1.x-pinch.mid0.x);
    panY=pinch.pan0.y+(mid1.y-pinch.mid0.y);
    applyTransform();
  }
});
function endPointer(e){
  if(cur) lastStroke=cur;
  activePointers.delete(e.pointerId);
  if(activePointers.size<2) pinch=null;
  if(activePointers.size===0) cur=null;
}
C.addEventListener('pointerup', endPointer);
C.addEventListener('pointercancel', endPointer);

/* ---------- ferramentas: caneta (segurar=espessura), borracha, desfazer/refazer, limpar ---------- */
var penBtn=document.getElementById('pen'), eraserBtn=document.getElementById('eraser'), holdTimer=null;
function setToolUI(){ penBtn.classList.toggle('on',mode==='pen'); eraserBtn.classList.toggle('on',mode==='erase'); }
penBtn.addEventListener('pointerdown', function(){
  mode='pen'; setToolUI();
  holdTimer=setTimeout(function(){ TB.style.display='flex'; },380);
});
['pointerup','pointerleave','pointercancel'].forEach(function(ev){
  penBtn.addEventListener(ev, function(){ clearTimeout(holdTimer); TB.style.display='none'; });
});
eraserBtn.onclick=function(){ mode='erase'; setToolUI(); };
document.getElementById('thickSlider').oninput=function(){
  curWidth=+this.value;
  document.getElementById('thickVal').textContent=curWidth+'px';
  var d=document.getElementById('thickPreview'); d.style.width=(curWidth*2)+'px'; d.style.height=(curWidth*2)+'px';
};
document.getElementById('txt').onclick=function(){
  var txt=prompt('Texto para desenhar:');
  if(!txt) return;
  pendingText=txt.toUpperCase();
  PH.style.display='flex';
  document.getElementById('textSizeBar').style.display='flex';
};
document.getElementById('textSize').oninput=function(){ textScale=+this.value; };
document.getElementById('undo').onclick=function(){ if(strokes.length){ redoStack.push(strokes.pop()); redraw(); } };
document.getElementById('redo').onclick=function(){ if(redoStack.length){ strokes.push(redoStack.pop()); redraw(); } };
document.getElementById('clr').onclick=function(){ strokes=[];redoStack=[];redraw(); };

/* ---------- imagem -> SVG (tudo no navegador, sem site externo) ---------- */
// g = {w, h, d: Uint8Array com tons de cinza (0 = preto ... 255 = branco)}

function f1(v){ return Math.round(v*10)/10; }

function suavizar(p, w, fechado){
  var n=p.length; if(n<2*w+2) return p;
  var o=[];
  for(var k=0;k<n;k++){
    if(!fechado && (k<w || k>=n-w)){ o.push(p[k]); continue; }
    var sx=0, sy=0;
    for(var j=-w;j<=w;j++){ var q=p[(k+j+n)%n]; sx+=q[0]; sy+=q[1]; }
    o.push([sx/(2*w+1), sy/(2*w+1)]);
  }
  return o;
}

function dePath(p, fechado){
  var s='M'+f1(p[0][0])+' '+f1(p[0][1]);
  for(var i=1;i<p.length;i++) s+=' L'+f1(p[i][0])+' '+f1(p[i][1]);
  return s+(fechado?' Z':'');
}

// Marching squares: f = campo (Float32Array w*h), "dentro" = f>0. Retorna lacos fechados [[x,y],...]
function msContornos(f, w, h){
  var n=2*w*h, a1=new Int32Array(n).fill(-1), a2=new Int32Array(n).fill(-1);
  function lig(a,b){ if(a1[a]<0) a1[a]=b; else a2[a]=b; }
  function seg(a,b){ lig(a,b); lig(b,a); }
  for(var y=0;y<h-1;y++){
    for(var x=0;x<w-1;x++){
      var i=y*w+x;
      var tl=f[i]>0, tr=f[i+1]>0, br=f[i+w+1]>0, bl=f[i+w]>0;
      var c=(tl?8:0)|(tr?4:0)|(br?2:0)|(bl?1:0);
      if(c===0||c===15) continue;
      var T=2*i, B=2*(i+w), L=2*i+1, R=2*(i+1)+1;
      switch(c){
        case 1: case 14: seg(L,B); break;
        case 2: case 13: seg(B,R); break;
        case 3: case 12: seg(L,R); break;
        case 4: case 11: seg(T,R); break;
        case 6: case 9:  seg(T,B); break;
        case 7: case 8:  seg(T,L); break;
        case 5:
          if((f[i]+f[i+1]+f[i+w+1]+f[i+w])>0){ seg(T,L); seg(B,R); } else { seg(T,R); seg(L,B); }
          break;
        case 10:
          if((f[i]+f[i+1]+f[i+w+1]+f[i+w])>0){ seg(T,R); seg(L,B); } else { seg(T,L); seg(B,R); }
          break;
      }
    }
  }
  function pt(e){
    var k=e>>1, yy=(k/w)|0, xx=k-yy*w, a, b;
    if((e&1)===0){ a=f[k]; b=f[k+1]; return [xx+a/(a-b), yy]; }
    a=f[k]; b=f[k+w]; return [xx, yy+a/(a-b)];
  }
  var vis=new Uint8Array(n), lacos=[];
  for(var s=0;s<n;s++){
    if(a1[s]<0 || vis[s]) continue;
    var cur=s, prev=-1, p=[];
    for(;;){
      vis[cur]=1; p.push(pt(cur));
      var nx=a1[cur]; if(nx===prev || nx<0) nx=a2[cur];
      if(nx<0 || vis[nx]) break;
      prev=cur; cur=nx;
    }
    if(p.length>=4) lacos.push(p);
  }
  return lacos;
}

function contornosParaPaths(lacos, eps){
  var out=[];
  lacos.forEach(function(p){
    var mnx=1e9,mxx=-1e9,mny=1e9,mxy=-1e9;
    p.forEach(function(q){ if(q[0]<mnx)mnx=q[0]; if(q[0]>mxx)mxx=q[0]; if(q[1]<mny)mny=q[1]; if(q[1]>mxy)mxy=q[1]; });
    if(Math.max(mxx-mnx, mxy-mny)<4) return;              // ruido
    var q=suavizar(p,1,true); q.push(q[0]);
    q=simplificar(q,eps); q.pop();
    if(q.length>=3) out.push(dePath(q,true));
  });
  return out;
}

// Zhang-Suen: afina b (1 = tinta) ate sobrar uma linha de 1 pixel
function afinar(b, W, H){
  var mudou=true, del=[];
  while(mudou){
    mudou=false;
    for(var passo=0;passo<2;passo++){
      del.length=0;
      for(var y=1;y<H-1;y++){
        for(var x=1;x<W-1;x++){
          var i=y*W+x; if(!b[i]) continue;
          var p2=b[i-W], p3=b[i-W+1], p4=b[i+1], p5=b[i+W+1], p6=b[i+W], p7=b[i+W-1], p8=b[i-1], p9=b[i-W-1];
          var B=p2+p3+p4+p5+p6+p7+p8+p9; if(B<2||B>6) continue;
          var A=((1-p2)&p3)+((1-p3)&p4)+((1-p4)&p5)+((1-p5)&p6)+((1-p6)&p7)+((1-p7)&p8)+((1-p8)&p9)+((1-p9)&p2);
          if(A!==1) continue;
          if(passo===0){ if(p2*p4*p6!==0 || p4*p6*p8!==0) continue; }
          else         { if(p2*p4*p8!==0 || p2*p6*p8!==0) continue; }
          del.push(i);
        }
      }
      if(del.length){ mudou=true; for(var k=0;k<del.length;k++) b[del[k]]=0; }
    }
  }
}

// Poda de esporas: remove pontas curtas (<= N px) sem encurtar as linhas de verdade
function podar(b, W, H, N){
  var orig=b.slice(), x1=b.slice();
  function grau(a,i){ return a[i-W-1]+a[i-W]+a[i-W+1]+a[i-1]+a[i+1]+a[i+W-1]+a[i+W]+a[i+W+1]; }
  for(var r=0;r<N;r++){
    var rem=[];
    for(var y=1;y<H-1;y++) for(var x=1;x<W-1;x++){ var i=y*W+x; if(x1[i] && grau(x1,i)<=1) rem.push(i); }
    if(!rem.length) break;
    for(var k=0;k<rem.length;k++) x1[rem[k]]=0;
  }
  var x3=new Uint8Array(b.length);
  for(var y2=1;y2<H-1;y2++) for(var x2=1;x2<W-1;x2++){ var j=y2*W+x2; if(x1[j] && grau(x1,j)===1) x3[j]=1; }
  for(var r2=0;r2<N;r2++){
    var nov=[];
    for(var y3=1;y3<H-1;y3++) for(var x3_=1;x3_<W-1;x3_++){
      var m=y3*W+x3_; if(x3[m] || !orig[m]) continue;
      if(x3[m-W-1]||x3[m-W]||x3[m-W+1]||x3[m-1]||x3[m+1]||x3[m+W-1]||x3[m+W]||x3[m+W+1]) nov.push(m);
    }
    for(var k2=0;k2<nov.length;k2++) x3[nov[k2]]=1;
  }
  for(var t=0;t<b.length;t++) b[t]=(x1[t]||x3[t])?1:0;
}

// Percorre o esqueleto e devolve tracos [{p:[[x,y],...], fechado}]
function rastrear(b, W, H){
  var vis=new Uint8Array(b.length), out=[];
  var viz=[-W,1,W,-1,-W+1,W+1,W-1,-W-1];          // 4-conexos primeiro, depois diagonais
  function grau(i){ var c=0; for(var k=0;k<8;k++) c+=b[i+viz[k]]; return c; }
  function andar(cam){
    var cur=cam[cam.length-1];
    for(;;){
      var dx0=0, dy0=0;
      if(cam.length>=2){ var pa=cam[cam.length-2]; dx0=(cur%W)-(pa%W); dy0=((cur/W)|0)-((pa/W)|0); }
      var melhor=-1, ms=-1e9;
      for(var k=0;k<8;k++){
        var n=cur+viz[k]; if(!b[n]||vis[n]) continue;
        var dx=(n%W)-(cur%W), dy=((n/W)|0)-((cur/W)|0);
        var sc=dx*dx0+dy*dy0-(k>=4?0.5:0);
        if(sc>ms){ ms=sc; melhor=n; }
      }
      if(melhor<0) break;
      vis[melhor]=1; cam.push(melhor); cur=melhor;
    }
    return cam;
  }
  function guarda(cam, fechado){
    if(cam.length<5) return;
    out.push({p:cam.map(function(i){ return [i%W, (i/W)|0]; }), fechado:!!fechado});
  }
  var i, k;
  for(i=W+1;i<b.length-W-1;i++){                   // 1) a partir das pontas livres
    if(b[i] && !vis[i] && grau(i)===1){ vis[i]=1; guarda(andar([i]),false); }
  }
  var achou=true;
  while(achou){                                    // 2) ramos que saem de juncoes
    achou=false;
    for(i=W+1;i<b.length-W-1;i++){
      if(!b[i] || vis[i]) continue;
      var viz0=-1;
      for(k=0;k<8;k++){ var n=i+viz[k]; if(b[n] && vis[n]){ viz0=n; break; } }
      if(viz0>=0){ vis[i]=1; guarda(andar([viz0,i]),false); achou=true; }
    }
  }
  for(i=W+1;i<b.length-W-1;i++){                   // 3) lacos isolados
    if(b[i] && !vis[i]){
      vis[i]=1; var c=andar([i]);
      var a=c[0], z=c[c.length-1];
      var perto=Math.abs((a%W)-(z%W))<=1 && Math.abs(((a/W)|0)-((z/W)|0))<=1;
      guarda(c, perto && c.length>8);
    }
  }
  return out;
}

// Erosao/dilatacao com janela quadrada (2r+1), separavel
function caixa(b, W, H, r, erodir){
  var t=new Uint8Array(b.length), o=new Uint8Array(b.length), x, y, d, v, q;
  for(y=0;y<H;y++) for(x=0;x<W;x++){
    v=erodir?1:0;
    for(d=-r;d<=r;d++){
      q=(x+d<0||x+d>=W)?0:b[y*W+x+d];
      if(erodir){ if(!q){ v=0; break; } } else { if(q){ v=1; break; } }
    }
    t[y*W+x]=v;
  }
  for(y=0;y<H;y++) for(x=0;x<W;x++){
    v=erodir?1:0;
    for(d=-r;d<=r;d++){
      q=(y+d<0||y+d>=H)?0:t[(y+d)*W+x];
      if(erodir){ if(!q){ v=0; break; } } else { if(q){ v=1; break; } }
    }
    o[y*W+x]=v;
  }
  return o;
}

// modo: 'auto', 'cont' (contorno das formas) ou 'linha' (linha central de tracos finos)
// retorna o texto do SVG ou null se nao achar nada
function imagemParaSvg(g, modo, lim, inverter){
  var w=g.w, h=g.h, W=w+2, H=h+2, d=g.d, x, y, i;
  var campo=new Float32Array(W*H).fill(lim-255);      // moldura de papel branco ao redor
  for(y=0;y<h;y++) for(x=0;x<w;x++){
    var v=d[y*w+x]; campo[(y+1)*W+x+1]=lim-(inverter?255-v:v);   // >0 = tinta
  }
  var b=new Uint8Array(W*H);
  for(i=0;i<b.length;i++) b[i]=campo[i]>0?1:0;

  // manchas grossas (areas cheias, pupilas, nariz) = tinta que sobrevive a uma abertura de raio 4
  var grossa=null;
  if(modo!=='cont') grossa=caixa(caixa(b,W,H,4,true),W,H,4,false);
  if(modo==='auto'){
    var sb=0, sg=0;
    for(i=0;i<b.length;i++){ sb+=b[i]; sg+=grossa[i]; }
    modo=(sb>0 && sg/sb>0.6)?'cont':'linha';          // maioria da tinta e area cheia -> contorno
  }

  var paths=[];
  if(modo==='cont'){
    paths=contornosParaPaths(msContornos(campo,W,H), 0.6);
  } else {
    var cresce2=caixa(grossa,W,H,2,false), cresce4=caixa(grossa,W,H,4,false);
    var mancha=new Float32Array(W*H).fill(-1);
    for(i=0;i<mancha.length;i++) if(cresce2[i]) mancha[i]=campo[i];
    paths=contornosParaPaths(msContornos(mancha,W,H), 0.7);
    var fina=new Uint8Array(W*H);
    for(i=0;i<fina.length;i++) fina[i]=(b[i] && !cresce4[i])?1:0;
    afinar(fina,W,H);
    podar(fina,W,H,6);
    rastrear(fina,W,H).forEach(function(t){
      var q=suavizar(t.p,2,t.fechado);
      if(t.fechado) q.push(q[0]);
      q=simplificar(q,0.9);
      if(t.fechado) q.pop();
      if(q.length>=2) paths.push(dePath(q,t.fechado));
    });
  }
  if(!paths.length) return null;
  var esp=Math.max(1,Math.round(Math.max(w,h)/300*10)/10);
  return '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 '+W+' '+H+'">'+
         '<g fill="none" stroke="#111" stroke-width="'+esp+'" stroke-linecap="round" stroke-linejoin="round">'+
         paths.map(function(p){ return '<path d="'+p+'"/>'; }).join('')+'</g></svg>';
}

/* ---------- upload de SVG ou imagem, com previa ---------- */
var svgText=null, svgRemoveBtn=document.getElementById('svgRemove');
var IB=document.getElementById('imgBar'), LIM=document.getElementById('limiar'),
    LIMV=document.getElementById('limVal'), INV=document.getElementById('inv');
var rasterImg=null, rasterURL=null, previaURL=null, modoImg='auto', tmrImg=null;

function rasterParaGrade(img, maxDim){
  var iw=img.naturalWidth||img.width, ih=img.naturalHeight||img.height;
  var k=Math.min(1,maxDim/Math.max(iw,ih));
  var w=Math.max(1,Math.round(iw*k)), h=Math.max(1,Math.round(ih*k));
  var cv=document.createElement('canvas'); cv.width=w; cv.height=h;
  var cx=cv.getContext('2d'); cx.fillStyle='#fff'; cx.fillRect(0,0,w,h);   // transparencia vira papel branco
  cx.drawImage(img,0,0,w,h);
  var px=cx.getImageData(0,0,w,h).data, d=new Uint8Array(w*h);
  for(var i=0,j=0;j<d.length;i+=4,j++) d[j]=(px[i]*299+px[i+1]*587+px[i+2]*114)/1000;
  return {w:w,h:h,d:d};
}

function mostrarPrevia(url){
  SVGP.src=url; SVGP.style.display='block'; H.style.display='none'; svgRemoveBtn.style.display='flex';
}

function revetorizar(atraso){
  if(!rasterImg) return;
  S.textContent='Convertendo imagem...';
  clearTimeout(tmrImg);
  tmrImg=setTimeout(function(){
    var r=null;
    try{ r=imagemParaSvg(rasterParaGrade(rasterImg,480),modoImg,+LIM.value,INV.checked); }
    catch(err){ S.textContent='Falha ao converter a imagem'; svgText=null; return; }
    if(!r){
      svgText=null; mostrarPrevia(rasterURL);
      S.textContent='Nada encontrado com esse limiar. Ajuste o controle.';
      return;
    }
    svgText=r;
    if(previaURL) URL.revokeObjectURL(previaURL);
    previaURL=URL.createObjectURL(new Blob([r],{type:'image/svg+xml'}));
    mostrarPrevia(previaURL);
    var n=(r.match(/<path/g)||[]).length;
    S.textContent = n>400 ? 'Muitos detalhes: ajuste o limiar ou use outro modo' : '';
  }, atraso);
}

function carregarRaster(f){
  var url=URL.createObjectURL(f), im=new Image();
  im.onload=function(){
    if(rasterURL) URL.revokeObjectURL(rasterURL);
    rasterImg=im; rasterURL=url; svgText=null;
    IB.style.display='flex'; revetorizar(20);
  };
  im.onerror=function(){ URL.revokeObjectURL(url); S.textContent='Nao foi possivel abrir essa imagem'; };
  im.src=url;
}

document.getElementById('file').onchange=function(e){
  var f=e.target.files[0]; if(!f) return;
  var ehSvg=f.type==='image/svg+xml' || /\.svg$/i.test(f.name);
  if(!ehSvg){ carregarRaster(f); return; }
  rasterImg=null; IB.style.display='none'; S.textContent='';
  SVGP.src=URL.createObjectURL(f); SVGP.style.display='block'; H.style.display='none';
  svgRemoveBtn.style.display='flex';
  var reader=new FileReader();
  reader.onload=function(ev){ svgText=ev.target.result; };
  reader.readAsText(f);
};
H.onclick=function(){ document.getElementById('file').click(); };
svgRemoveBtn.onclick=function(e){
  e.stopPropagation();
  svgText=null; rasterImg=null; IB.style.display='none'; S.textContent='';
  SVGP.src=''; SVGP.style.display='none';
  svgRemoveBtn.style.display='none'; H.style.display='flex';
  document.getElementById('file').value='';
};
[].forEach.call(IB.querySelectorAll('.seg button'),function(b){
  b.onclick=function(){
    [].forEach.call(IB.querySelectorAll('.seg button'),function(x){x.classList.remove('on')});
    b.classList.add('on'); modoImg=b.dataset.m; revetorizar(20);
  };
});
LIM.oninput=function(){ LIMV.textContent=LIM.value; revetorizar(150); };
INV.onchange=function(){ revetorizar(20); };

/* ---------- troca de abas ---------- */
[].forEach.call(document.querySelectorAll('.tabs button'),function(b){
  b.onclick=function(){
    [].forEach.call(document.querySelectorAll('.tabs button'),function(x){x.classList.remove('on')});
    b.classList.add('on');tab=b.dataset.t;
    pendingText=null; PH.style.display='none';
    document.getElementById('textSizeBar').style.display='none';
    H.style.display = (tab==='svg' && !svgText && !rasterImg) ? 'flex':'none';
    SVGP.style.display = (tab==='svg' && (svgText||rasterImg)) ? 'block':'none';
    svgRemoveBtn.style.display = (tab==='svg' && (svgText||rasterImg)) ? 'flex':'none';
    IB.style.display = (tab==='svg' && rasterImg) ? 'flex':'none';
    C.style.display = tab==='draw'?'block':'none';
    G.style.display = tab==='tpl'?'grid':'none';
    T.style.display = tab==='draw'?'flex':'none';
    TB.style.display='none';
    A.className = tab==='draw'?'white':'';
    LG.textContent = tab==='draw'
      ? 'Area util A4 \u00b7 210 \u00d7 297 mm \u2014 pince p/ zoom, 2 toques reseta'
      : 'Area util A4 \u00b7 210 \u00d7 297 mm';
    if(tab==='draw') initCanvas();
  };
});

/* ---------- utilitarios de envio ---------- */
function decimar(pts, min){            // remove pontos muito proximos (mm)
  if(pts.length<3) return pts;
  var out=[pts[0]], ult=pts[0];
  for(var i=1;i<pts.length-1;i++){
    var dx=pts[i][0]-ult[0], dy=pts[i][1]-ult[1];
    if(dx*dx+dy*dy>=min*min){ out.push(pts[i]); ult=pts[i]; }
  }
  out.push(pts[pts.length-1]);
  return out;
}

function simplificar(pts, eps){        // Douglas-Peucker (eps em mm)
  var n=pts.length; if(n<3) return pts;
  var keep=new Uint8Array(n); keep[0]=keep[n-1]=1;
  var pilha=[[0,n-1]];
  while(pilha.length){
    var par=pilha.pop(), i=par[0], j=par[1];
    var ax=pts[i][0], ay=pts[i][1], dx=pts[j][0]-ax, dy=pts[j][1]-ay;
    var L=Math.sqrt(dx*dx+dy*dy), maior=-1, idx=-1;
    for(var k=i+1;k<j;k++){
      var d = L===0 ? Math.hypot(pts[k][0]-ax,pts[k][1]-ay)
                    : Math.abs(dx*(pts[k][1]-ay)-dy*(pts[k][0]-ax))/L;
      if(d>maior){ maior=d; idx=k; }
    }
    if(maior>eps){ keep[idx]=1; pilha.push([i,idx],[idx,j]); }
  }
  var out=[]; for(var m=0;m<n;m++) if(keep[m]) out.push(pts[m]);
  return out;
}

// SVG (texto) -> [{w, p:[[x,y],...]}] em mm, centralizado e ajustado a A4
function svgToStrokes(texto){
  var MARGEM=10, A4W=210, A4H=297;
  if(!/xmlns\s*=/.test(texto)) texto=texto.replace(/<svg/i,'<svg xmlns="http://www.w3.org/2000/svg"');
  var doc=new DOMParser().parseFromString(texto,'image/svg+xml');
  var raiz=doc.documentElement;
  if(!raiz||raiz.nodeName.toLowerCase()!=='svg'||doc.querySelector('parsererror')) return null;

  // seguranca: o arquivo vem de um visitante
  [].forEach.call(raiz.querySelectorAll('script,foreignObject'),function(n){n.remove();});
  [].forEach.call(raiz.querySelectorAll('*'),function(n){
    [].slice.call(n.attributes).forEach(function(a){ if(/^on/i.test(a.name)) n.removeAttribute(a.name); });
  });

  var holder=document.createElement('div');
  holder.style.cssText='position:absolute;left:-9999px;top:0;width:1000px;height:1000px;visibility:hidden';
  var live=document.importNode(raiz,true);
  holder.appendChild(live);
  document.body.appendChild(holder);

  var tracos=[];
  try{
    var bb=live.getBBox();
    if(!(bb.width>0||bb.height>0)) return null;
    live.setAttribute('width',1000); live.setAttribute('height',1000);
    live.setAttribute('viewBox',bb.x+' '+bb.y+' '+(bb.width||bb.height)+' '+(bb.height||bb.width));

    var pt=live.createSVGPoint();
    var els=[].slice.call(live.querySelectorAll('path,line,polyline,polygon,rect,circle,ellipse'));
    els.forEach(function(el){
      if(el.closest('defs,clipPath,mask,symbol,pattern,marker')) return;
      var partes=[el];
      if(el.tagName.toLowerCase()==='path'){      // separa subcaminhos (M absoluto)
        var ds=(el.getAttribute('d')||'').split(/(?=M)/).filter(function(x){return x.trim();});
        if(ds.length>1){
          partes=ds.map(function(d){
            var c=el.cloneNode(false); c.setAttribute('d',d); el.parentNode.appendChild(c); return c;
          });
        }
      }
      partes.forEach(function(p){
        var len=p.getTotalLength(); if(!(len>0)) return;
        var m=p.getScreenCTM(); if(!m) return;
        var sc=Math.sqrt(Math.abs(m.a*m.d-m.b*m.c));
        var n=Math.max(2,Math.min(3000,Math.ceil(len*sc/2)));
        var pts=[];
        for(var i=0;i<=n;i++){
          var q=p.getPointAtLength(len*i/n);
          pt.x=q.x; pt.y=q.y;
          var r=pt.matrixTransform(m);
          pts.push([r.x,r.y]);
        }
        tracos.push(pts);
      });
    });
  } finally { holder.remove(); }

  if(!tracos.length) return null;
  var minX=1e9,minY=1e9,maxX=-1e9,maxY=-1e9;
  tracos.forEach(function(t){ t.forEach(function(q){
    if(q[0]<minX)minX=q[0]; if(q[0]>maxX)maxX=q[0];
    if(q[1]<minY)minY=q[1]; if(q[1]>maxY)maxY=q[1];
  });});
  var w=(maxX-minX)||1, h=(maxY-minY)||1;
  var k=Math.min((A4W-2*MARGEM)/w,(A4H-2*MARGEM)/h);
  var offX=(A4W-w*k)/2, offY=(A4H-h*k)/2;
  return tracos.map(function(t){
    var p=t.map(function(q){
      return [+((q[0]-minX)*k+offX).toFixed(1), +((q[1]-minY)*k+offY).toFixed(1)];
    });
    return {w:2, p:simplificar(p,0.12)};
  });
}

function falha(msg){ var e=new Error(msg); e.srv=true; return e; }

// unico ponto de envio: tudo vai para /api/draw
function enviarTracos(tracos){
  var corpo=JSON.stringify(tracos);
  if(corpo.length>110000){ S.textContent='Desenho detalhado demais para a placa. Simplifique a imagem.'; return; }
  S.textContent='Enviando...';
  fetch('/api/draw',{method:'POST',headers:{'Content-Type':'application/json'},body:corpo})
    .then(function(r){
      if(r.status===409) throw falha('A maquina esta ocupada. Aguarde a plotagem atual terminar.');
      if(!r.ok) throw falha('Erro ao enviar ('+r.status+')');
      return r.text();
    })
    .then(showThanks)
    .catch(function(e){ S.textContent = e.srv ? e.message : 'Falha na conexao'; });
}

/* ---------- envio ---------- */
document.getElementById('send').onclick=function(){
  if(tab==='draw'){
    if(!strokes.length){ S.textContent='Desenhe algo primeiro'; return; }
    var sc=210/C.width;
    enviarTracos(strokes.map(function(s){
      var p=s.p.map(function(q){ return [+(q.x*sc).toFixed(1), +(q.y*sc).toFixed(1)]; });
      return {w:s.w, p:simplificar(p,0.15)};
    }));
  } else if(tab==='tpl'){
    var sel=G.querySelector('.on');
    if(!sel){ S.textContent='Selecione um modelo'; return; }
    var st=svgToStrokes(TPL[+sel.dataset.i].svgStr);
    if(!st){ S.textContent='Nao foi possivel gerar o modelo'; return; }
    enviarTracos(st);
  } else {
    if(!svgText){ S.textContent='Escolha um arquivo SVG ou uma imagem'; return; }
    var st2=svgToStrokes(svgText);
    if(!st2||!st2.length){ S.textContent='Nao foi possivel ler o SVG'; return; }
    enviarTracos(st2);
  }
};

/* ---------- tela de obrigado + log ---------- */
var poll=null,lastPct=-1;
function addLog(msg){
  var li=document.createElement('li');li.textContent=msg;
  document.getElementById('log').appendChild(li); li.scrollIntoView();
}
function showThanks(){
  MAIN.style.display='none';THANKS.style.display='flex';
  var cancelBtn=document.getElementById('cancelBtn');
  cancelBtn.disabled=false;
  cancelBtn.style.display='block';

  document.getElementById('log').innerHTML='';
  document.getElementById('pfill').style.width='0%';
  document.getElementById('pct').textContent='0%';
  addLog('Trabalho recebido pela placa'); lastPct=-1;
poll = setInterval(function () {
  fetch('/api/status')
    .then(function (r) {
      if (!r.ok) throw new Error('HTTP ' + r.status);
      return r.json();
    })
    .then(function (d) {
      document.getElementById('pfill').style.width =
        d.pct + '%';

      document.getElementById('pct').textContent =
        d.pct + '%';

      if (d.erro) {
        clearInterval(poll);
        addLog('ERRO GRBL: ' + d.erro);
        document.getElementById('pct').textContent = 'Falha';
        return;
      }

      if (d.pct !== lastPct) {
        addLog('Progresso: ' + d.pct + '%');
        lastPct = d.pct;
      }

      if (!d.busy) {
        clearInterval(poll);

        if (d.pct === 100) {
          addLog('Plotagem concluída');
        } else {
          addLog('Trabalho interrompido antes de terminar');
        }
      }
    })
    .catch(function (e) {
      console.error('Erro consultando status:', e);
    });
}, 2000);
}
document.getElementById('cancelBtn').onclick=function(){
  if(!confirm('Cancelar o desenho agora? A maquina sera interrompida e precisara de novo homing.')) return;
  var b=this;
  b.disabled=true;
  b.textContent='CANCELANDO...';
  fetch('/api/cancel',{method:'POST'})
    .then(function(r){
      if(!r.ok) throw new Error('HTTP '+r.status);
      if(poll) clearInterval(poll);
      addLog('Desenho cancelado pelo usuario');
      document.getElementById('pct').textContent='Cancelado';
      b.style.display='none';
    })
    .catch(function(){
      b.disabled=false;
      b.textContent='⏹ Cancelar desenho';
      alert('Nao foi possivel cancelar. Verifique a conexao com o ESP32.');
    });
};

document.getElementById('newBtn').onclick=function(){
  if(poll) clearInterval(poll);
  strokes=[];redoStack=[];svgText=null;rasterImg=null;IB.style.display='none';
  SVGP.src=''; SVGP.style.display='none'; svgRemoveBtn.style.display='none';
  document.getElementById('file').value='';
  THANKS.style.display='none';MAIN.style.display='block';
  document.getElementById('cancelBtn').style.display='block';
  document.getElementById('cancelBtn').disabled=false;
  document.getElementById('cancelBtn').textContent='⏹ Cancelar desenho';
  S.textContent='';
};
</script>
</body>
</html>)rawliteral";