const canvas = document.querySelector("#arena");
const ctx = canvas.getContext("2d");
const energyEl = document.querySelector("#energy");
const energyBar = document.querySelector("#energyBar");
const playerHpEl = document.querySelector("#playerHp");
const enemyHpEl = document.querySelector("#enemyHp");
const stateEl = document.querySelector("#matchState");
const hintEl = document.querySelector("#hint");
const unitButtons = [...document.querySelectorAll(".unit-card")];

const TYPES = {
  lion: {name:"Lion solaire", cost:3, hp:115, damage:15, speed:25, range:34, rate:1.05, color:"#f3b957", dark:"#9d5c30", symbol:"♌", size:19},
  tiger: {name:"Tigre foudre", cost:4, hp:72, damage:23, speed:42, range:30, rate:.72, color:"#f28b49", dark:"#653c31", symbol:"虎", size:17},
  serpent: {name:"Vipère d'ambre", cost:2, hp:52, damage:11, speed:19, range:115, rate:1.25, color:"#69c4a0", dark:"#285d50", symbol:"蛇", size:15}
};
const lanes = [0.28,0.5,0.72];
let units, energy, playerHp, enemyHp, selected, last, elapsed, ended, spawnTimer, animationId;

function resize(){
  const rect=canvas.getBoundingClientRect(), dpr=Math.min(devicePixelRatio||1,2);
  canvas.width=Math.round(rect.width*dpr); canvas.height=Math.round(rect.height*dpr);
  ctx.setTransform(dpr,0,0,dpr,0,0);
  draw();
}
function reset(){
  units=[]; energy=5; playerHp=100; enemyHp=100; selected="lion"; elapsed=0; ended=false; spawnTimer=3; last=performance.now();
  unitButtons.forEach(b=>b.classList.toggle("selected",b.dataset.unit===selected));
  updateHud(); hintEl.textContent="Choisis une créature, puis touche une voie.";
  cancelAnimationFrame(animationId); animationId=requestAnimationFrame(loop);
}
function updateHud(){
  energyEl.textContent=energy.toFixed(1).replace(".0","");
  energyBar.style.width=(energy*10)+"%";
  playerHpEl.textContent=Math.max(0,Math.ceil(playerHp));
  enemyHpEl.textContent=Math.max(0,Math.ceil(enemyHp));
}
function summon(type,lane,side="player"){
  const t=TYPES[type];
  units.push({type,side,lane,x:side==="player"?fortX(false)+26:fortX(true)-26,hp:t.hp,maxHp:t.hp,attack:0,phase:Math.random()*6});
}
function fortX(enemy){return enemy?canvas.clientWidth-34:34}
function laneY(lane){return canvas.clientHeight*lanes[lane]}
function loop(now){
  const dt=Math.min((now-last)/1000,.05); last=now; elapsed+=dt;
  if(!ended){
    energy=Math.min(10,energy+dt*.42);
    spawnTimer-=dt;
    if(spawnTimer<=0){const lane=Math.floor(Math.random()*3);const type=["lion","tiger","serpent"][Math.floor(Math.random()*3)];summon(type,lane,"enemy");spawnTimer=4.3+Math.random()*2.2;}
    updateUnits(dt);
    if(playerHp<=0||enemyHp<=0){ended=true;stateEl.textContent=playerHp<=0?"FORTERESSE DÉTRUITE":"VICTOIRE !";hintEl.textContent=playerHp<=0?"La forteresse est tombée. Recommence pour retenter.":"Tu as remporté cette bataille !";}
    updateHud();
  }
  draw(); animationId=requestAnimationFrame(loop);
}
function updateUnits(dt){
  for(const u of units){
    const t=TYPES[u.type], direction=u.side==="player"?1:-1;
    const enemies=units.filter(v=>v.side!==u.side&&v.lane===u.lane&&Math.abs(v.x-u.x)<t.range+TYPES[v.type].size);
    const target=enemies.sort((a,b)=>Math.abs(a.x-u.x)-Math.abs(b.x-u.x))[0];
    const enemyFort=u.side==="player"?fortX(true)-24:fortX(false)+24;
    if(target){
      u.attack-=dt;
      if(u.attack<=0){target.hp-=t.damage;u.attack=t.rate;}
    }else if(Math.abs(enemyFort-u.x)<t.range+15){
      u.attack-=dt;
      if(u.attack<=0){if(u.side==="player")enemyHp-=t.damage;else playerHp-=t.damage;u.attack=t.rate;}
    }else{u.x+=direction*t.speed*dt;}
    u.phase+=dt*5;
  }
  units=units.filter(u=>u.hp>0&&u.x>10&&u.x<canvas.clientWidth-10);
}
function draw(){
  const w=canvas.clientWidth,h=canvas.clientHeight;if(!w||!h)return;
  const g=ctx.createLinearGradient(0,0,0,h);g.addColorStop(0,"#24434a");g.addColorStop(1,"#142c32");ctx.fillStyle=g;ctx.fillRect(0,0,w,h);
  // distant hills and sky glow
  ctx.fillStyle="#36534b";ctx.beginPath();ctx.moveTo(0,h*.22);ctx.quadraticCurveTo(w*.2,h*.03,w*.42,h*.2);ctx.quadraticCurveTo(w*.7,h*.02,w,h*.18);ctx.lineTo(w,0);ctx.lineTo(0,0);ctx.fill();
  ctx.fillStyle="#b5a16a";ctx.globalAlpha=.12;ctx.beginPath();ctx.arc(w*.5,h*.48,h*.38,0,Math.PI*2);ctx.fill();ctx.globalAlpha=1;
  for(let i=0;i<3;i++){const y=laneY(i);ctx.fillStyle=i===1?"#9a855b":"#887650";ctx.globalAlpha=.27;ctx.fillRect(0,y-h*.105,w,h*.21);ctx.globalAlpha=1;ctx.strokeStyle="#d5c18a55";ctx.setLineDash([5,8]);ctx.beginPath();ctx.moveTo(0,y);ctx.lineTo(w,y);ctx.stroke();ctx.setLineDash([]);}
  drawFort(false);drawFort(true);
  for(const u of units)drawUnit(u);
}
function drawFort(enemy){
  const x=fortX(enemy),h=canvas.clientHeight,y=h*.5;
  ctx.save();ctx.translate(x,y);ctx.fillStyle=enemy?"#763d42":"#315c68";ctx.strokeStyle=enemy?"#e78a78":"#7dd4c2";ctx.lineWidth=2;
  ctx.fillRect(-17,-h*.25,34,h*.5);ctx.strokeRect(-17,-h*.25,34,h*.5);
  for(let i=-1;i<=1;i++){ctx.fillRect(i*13-7,-h*.25-9,14,12);}
  ctx.fillStyle="#e8d6a5";ctx.fillRect(-5,-h*.1,10,h*.1);ctx.fillStyle="#f1c36b";ctx.beginPath();ctx.moveTo(0,-h*.25-23);ctx.lineTo(0,-h*.25-8);ctx.stroke();
  ctx.restore();
}
function drawUnit(u){
  const t=TYPES[u.type],y=laneY(u.lane)+Math.sin(u.phase)*2.2,r=t.size;
  ctx.save();ctx.translate(u.x,y);
  ctx.fillStyle="#07111a66";ctx.beginPath();ctx.ellipse(0,r+5,r*1.2,5,0,0,Math.PI*2);ctx.fill();
  ctx.fillStyle=u.side==="player"?t.color:t.dark;ctx.strokeStyle=u.side==="player"?"#ffe4a1":"#f4a29a";ctx.lineWidth=1.5;
  ctx.beginPath();ctx.arc(0,0,r,0,Math.PI*2);ctx.fill();ctx.stroke();
  ctx.fillStyle="#17212b";ctx.font="bold "+Math.round(r*1.25)+"px system-ui";ctx.textAlign="center";ctx.textBaseline="middle";ctx.fillText(t.symbol,0,1);
  ctx.fillStyle="#18212a";ctx.fillRect(-r,-r-8,r*2,3);ctx.fillStyle="#7fe0a7";ctx.fillRect(-r,-r-8,r*2*Math.max(0,u.hp/u.maxHp),3);
  ctx.restore();
}
unitButtons.forEach(b=>b.addEventListener("click",()=>{selected=b.dataset.unit;unitButtons.forEach(x=>x.classList.toggle("selected",x===b));hintEl.textContent=TYPES[selected].name+" sélectionné. Touche une voie pour l'invoquer.";}));
canvas.addEventListener("pointerdown",e=>{
  if(ended)return;
  const rect=canvas.getBoundingClientRect(),y=e.clientY-rect.top;
  const lane=lanes.reduce((best,v,i)=>Math.abs(y-v*canvas.clientHeight)<Math.abs(y-lanes[best]*canvas.clientHeight)?i:best,0);
  const t=TYPES[selected];
  if(energy<t.cost){hintEl.textContent="Énergie insuffisante. Attends sa recharge.";return;}
  energy-=t.cost;summon(selected,lane);updateHud();hintEl.textContent=t.name+" invoqué sur la voie "+(lane+1)+".";
});
document.querySelector("#restart").addEventListener("click",reset);
window.addEventListener("resize",resize);
resize();reset();