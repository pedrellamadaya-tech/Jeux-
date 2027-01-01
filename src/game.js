const canvas = document.querySelector("#battle");
const ctx = canvas.getContext("2d");
const $ = (s) => document.querySelector(s);
const ui = {
  allyHp: $("#allyHp"), foeHp: $("#foeHp"), allyBar: $("#allyBar"),
  foeBar: $("#foeBar"), energy: $("#energy"), energyBar: $("#energyBar"),
  hint: $("#hint"), message: $("#message"), pause: $("#pause")
};

const TYPES = {
  lion: { name:"Lion solaire", cost:3, hp:190, damage:24, speed:38, range:42, rate:1.05, size:21, color:"#d99a42", dark:"#744323", role:"melee" },
  tiger: { name:"Tigre foudre", cost:4, hp:112, damage:32, speed:62, range:38, rate:.72, size:18, color:"#e98238", dark:"#65321f", role:"melee" },
  serpent: { name:"Vipère d'ambre", cost:2, hp:82, damage:18, speed:30, range:142, rate:1.3, size:16, color:"#71b879", dark:"#315b3d", role:"ranged" },
  dragon: { name:"Wyverne braise", cost:5, hp:145, damage:42, speed:42, range:170, rate:1.55, size:24, color:"#c9533d", dark:"#63302b", role:"ranged" }
};

let W=0,H=0,dpr=1,units=[],effects=[],projectiles=[],energy=8;
let allyHp=15000,allyMaxHp=15000,foeHp=13000,selected="lion",last=0,paused=false,ended=false,raf=0,spawn=2.4,clock=0,nextId=1;
const rand=(a,b)=>a+Math.random()*(b-a);
const clamp=(v,a,b)=>Math.max(a,Math.min(b,v));
const depthY=(d)=>H*(.29+d*.61);

function resize(){
  const r=canvas.getBoundingClientRect(); dpr=Math.min(window.devicePixelRatio||1,2);
  W=r.width; H=r.height; canvas.width=Math.round(W*dpr); canvas.height=Math.round(H*dpr);
  ctx.setTransform(dpr,0,0,dpr,0,0); draw();
}
function addUnit(type,side,depth){
  const t=TYPES[type];
  units.push({id:nextId++,type,side,depth,x:side==="ally"?W*.105:W*.895,hp:t.hp,max:t.hp,
    cooldown:rand(.15,.65),phase:rand(0,6),walk:rand(0,6),attack:0,hit:0,flash:0,
    dead:false,knock:0,seed:rand(0,100),target:null,dustTimer:rand(.02,.16)});
}
function updateHud(){
  ui.allyHp.textContent=Math.ceil(allyHp)+" / "+allyMaxHp; ui.foeHp.textContent=Math.ceil(foeHp)+" / 13000";
  ui.allyBar.style.width=clamp(allyHp/allyMaxHp*100,0,100)+"%";
  ui.foeBar.style.width=clamp(foeHp/13000*100,0,100)+"%";
  ui.energy.textContent=Math.floor(energy); ui.energyBar.style.width=(energy/10*100)+"%";
}
function reset(){
  units=[];effects=[];projectiles=[];energy=8;kills=0;rewarded=false;$("#resultOverlay").hidden=true;allyHp=15000;allyMaxHp=15000;foeHp=13000;ended=false;paused=false;
  spawn=2.4;clock=0;selected="lion";ui.pause.textContent="Ⅱ";
  document.querySelectorAll(".card").forEach(b=>b.classList.toggle("selected",b.dataset.unit===selected));
  addUnit("tiger","foe",.38);addUnit("lion","foe",.67);
  addUnit("dragon","ally",.44);addUnit("serpent","ally",.73);
  ui.message.textContent="LES ARMÉES AVANCENT";ui.hint.textContent="Choisis une créature puis touche le terrain pour l'invoquer.";
  updateHud();cancelAnimationFrame(raf);last=performance.now();raf=requestAnimationFrame(loop);
}
function loop(now){
  const dt=Math.min((now-last)/1000,.04);last=now;
  if(!paused&&!ended){
    clock+=dt;energy=Math.min(10,energy+dt*(.58+(energyLevel-1)*.12));spawn-=dt;
    if(spawn<=0){const pool=["lion","tiger","serpent","dragon"];addUnit(pool[Math.floor(Math.random()*pool.length)],"foe",rand(.35,.82));spawn=rand(4.1,6.2);}
    simulate(dt);
    if(allyHp<=0||foeHp<=0){ended=true;const won=foeHp<=0;ui.message.textContent=won?"VICTOIRE !":"FORTERESSE ALLIÉE DÉTRUITE";$("#resultTitle").textContent=won?"VICTOIRE":"DÉFAITE";$("#kills").textContent=kills;$("#lifeLeft").textContent=Math.max(0,Math.round(allyHp/allyMaxHp*100))+"%";$("#resultOverlay").hidden=false;if(won&&!rewarded){coins+=187;$("#coins").textContent=coins;rewarded=true;}}
  }
  draw();updateHud();raf=requestAnimationFrame(loop);
}
function nearestEnemy(u){
  let best=null,bestDist=Infinity;
  for(const v of units){
    if(v.side===u.side||v.hp<=0)continue;
    const dx=Math.abs(v.x-u.x),dy=Math.abs(v.depth-u.depth);
    const score=dx+dy*W*.48;
    if(score<bestDist){best=v;bestDist=score;}
  }
  return best;
}
function simulate(dt){
  for(const u of units){
    const t=TYPES[u.type],dir=u.side==="ally"?1:-1;
    u.phase+=dt*5;u.walk+=dt*(u.attack>0?2:8);u.cooldown-=dt;u.dustTimer-=dt;
    u.attack=Math.max(0,u.attack-dt);u.hit=Math.max(0,u.hit-dt);u.flash=Math.max(0,u.flash-dt);u.knock=Math.max(0,u.knock-dt);
    if(u.knock>0){u.x+=-dir*38*dt;continue;}
    const enemy=nearestEnemy(u);u.target=enemy?enemy.id:null;
    const fortX=u.side==="ally"?W*.93:W*.07;
    let targetX=fortX,targetDepth=u.depth,targetRange=t.range+22,isFort=true;
    if(enemy){
      targetX=enemy.x;targetDepth=enemy.depth;targetRange=t.range+TYPES[enemy.type].size+8;isFort=false;
    }
    const dx=targetX-u.x,dy=(targetDepth-u.depth)*H*.55;
    const distance=Math.hypot(dx,dy);
    if(distance>targetRange){
      const len=Math.max(1,distance);u.x+=(dx/len)*t.speed*dt;u.depth=clamp(u.depth+(dy/len)*dt*.55,.31,.89);
      if(u.dustTimer<=0){effects.push({x:u.x-dir*9,y:depthY(u.depth)+8,life:.34,max:.34,color:"#e7c18a",kind:"dust"});u.dustTimer=.13;}
    }else if(u.cooldown<=0){
      u.attack=.32;u.cooldown=t.rate;
      if(isFort){
        const damage=t.damage*(u.type==="dragon"?9:7);
        if(u.side==="ally")foeHp-=damage;else allyHp-=damage;
        effects.push({x:fortX,y:depthY(u.depth)-24,life:.42,max:.42,color:"#ffc36b",kind:"impact"});
      }else if(t.role==="ranged"){
        projectiles.push({x:u.x+ (u.side==="ally"?1:-1)*14,y:depthY(u.depth)-15,target:enemy,damage:t.damage,speed:260,color:t.color,life:2});
      }else{
        enemy.hp-=t.damage;enemy.flash=.16;enemy.knock=.12;
        effects.push({x:enemy.x,y:depthY(enemy.depth)-14,life:.28,max:.28,color:t.color,kind:"slash"});
      }
    }
  }
  for(const p of projectiles){
    if(!p.target||p.target.hp<=0){p.life=0;continue;}
    const tx=p.target.x,ty=depthY(p.target.depth)-15,dx=tx-p.x,dy=ty-p.y,d=Math.hypot(dx,dy);
    if(d<13){p.target.hp-=p.damage;p.target.flash=.18;p.target.knock=.1;p.life=0;effects.push({x:tx,y:ty,life:.35,max:.35,color:p.color,kind:"impact"});}
    else{p.x+=dx/d*p.speed*dt;p.y+=dy/d*p.speed*dt;p.life-=dt;}
  }
  projectiles=projectiles.filter(p=>p.life>0);
  for(const u of units){if(u.hp<=0&&!u.dead){u.dead=true;if(u.side==="foe")kills++;effects.push({x:u.x,y:depthY(u.depth)-8,life:.5,max:.5,color:TYPES[u.type].color,kind:"death"});}}
  units=units.filter(u=>u.hp>0&&u.x>W*.025&&u.x<W*.975);
  for(const e of effects)e.life-=dt;effects=effects.filter(e=>e.life>0);
}
function poly(points,fill,stroke){
  ctx.beginPath();points.forEach((p,i)=>i?ctx.lineTo(p[0],p[1]):ctx.moveTo(p[0],p[1]));
  ctx.closePath();ctx.fillStyle=fill;ctx.fill();if(stroke){ctx.strokeStyle=stroke;ctx.lineWidth=1.2;ctx.stroke();}
}
function rock(x,y,s){
  poly([[x-s,y],[x-s*.7,y-s*.6],[x-s*.15,y-s*.85],[x+s*.6,y-s*.45],[x+s,y]],"#6d4b2c");
  poly([[x-s*.7,y-s*.6],[x-s*.15,y-s*.85],[x+s*.2,y-s*.35],[x-s*.3,y-s*.22]],"#a77b48");
}
function shrub(x,y,s){
  ctx.strokeStyle="#594923";ctx.lineWidth=2;ctx.beginPath();ctx.moveTo(x,y);ctx.lineTo(x-s*.2,y-s);ctx.moveTo(x,y);ctx.lineTo(x+s*.3,y-s*.8);ctx.stroke();
  ctx.fillStyle="#66713a";ctx.beginPath();ctx.ellipse(x-s*.2,y-s*.85,s*.23,s*.12,-.5,0,Math.PI*2);ctx.ellipse(x+s*.3,y-s*.7,s*.2,s*.1,.5,0,Math.PI*2);ctx.fill();
}
function draw(){
  if(!W||!H)return;
  const sky=ctx.createLinearGradient(0,0,0,H);sky.addColorStop(0,"#d5a45d");sky.addColorStop(.28,"#b77b3f");sky.addColorStop(.3,"#c18b4d");sky.addColorStop(1,"#d4a15d");
  ctx.fillStyle=sky;ctx.fillRect(0,0,W,H);
  ctx.fillStyle="#8b5c35";ctx.beginPath();ctx.moveTo(0,H*.31);ctx.quadraticCurveTo(W*.1,H*.14,W*.23,H*.27);ctx.quadraticCurveTo(W*.36,H*.12,W*.49,H*.28);ctx.quadraticCurveTo(W*.68,H*.1,W*.82,H*.26);ctx.quadraticCurveTo(W*.91,H*.15,W,H*.29);ctx.lineTo(W,H*.42);ctx.lineTo(0,H*.42);ctx.fill();
  for(let i=0;i<18;i++)rock(i*173%Math.max(1,W),H*(.27+(i%4)*.035),12+(i%4)*4);
  const ground=ctx.createLinearGradient(0,H*.28,0,H);ground.addColorStop(0,"#b47b3f");ground.addColorStop(.5,"#d3a15c");ground.addColorStop(1,"#a86d37");
  ctx.fillStyle=ground;ctx.fillRect(0,H*.29,W,H*.71);
  for(let i=0;i<90;i++){const x=i*97%W,y=H*(.34+(i*37%60)/100),r=i%3+.5;ctx.fillStyle=i%2?"#79502e55":"#f0c47a55";ctx.beginPath();ctx.ellipse(x,y,r*2,r*.6,0,0,Math.PI*2);ctx.fill();}
  for(let i=0;i<13;i++)shrub((i*139+40)%W,H*(.37+(i%5)*.11),9+(i%5)*2);
  drawFort("ally");drawFort("foe");
  units.sort((a,b)=>a.depth-b.depth);for(const u of units)drawBeast(u);
  for(const p of projectiles){ctx.save();ctx.shadowBlur=14;ctx.shadowColor=p.color;ctx.fillStyle=p.color;ctx.beginPath();ctx.arc(p.x,p.y,5,0,Math.PI*2);ctx.fill();ctx.restore();}
  for(const e of effects){
    const k=1-e.life/e.max;ctx.save();ctx.globalAlpha=clamp(e.life/e.max,0,1);
    if(e.kind==="dust"){ctx.fillStyle=e.color;ctx.beginPath();ctx.ellipse(e.x,e.y,3+k*9,2+k*4,0,0,Math.PI*2);ctx.fill();}
    else if(e.kind==="death"){ctx.strokeStyle=e.color;ctx.lineWidth=3;ctx.beginPath();ctx.arc(e.x,e.y,5+k*24,0,Math.PI*2);ctx.stroke();}
    else{ctx.strokeStyle=e.color;ctx.lineWidth=3;ctx.beginPath();ctx.arc(e.x,e.y,5+k*19,0,Math.PI*2);ctx.stroke();ctx.fillStyle=e.color;ctx.beginPath();ctx.arc(e.x,e.y,3+k*5,0,Math.PI*2);ctx.fill();}
    ctx.restore();
  }
  if(paused){ctx.fillStyle="#120c0acc";ctx.fillRect(0,0,W,H);ctx.fillStyle="#fff0d1";ctx.font="bold 24px system-ui";ctx.textAlign="center";ctx.fillText("PAUSE",W/2,H/2);}
}
function drawFort(side){
  const left=side==="ally",x=left?W*.045:W*.955,y=H*.53,sgn=left?1:-1;ctx.save();ctx.translate(x,y);ctx.scale(sgn,1);
  ctx.fillStyle="#503b2b";ctx.fillRect(-4,-H*.18,30,H*.18);
  poly([[0,-H*.18],[4,-H*.3],[26,-H*.3],[30,-H*.18]],"#b99a6b","#503a28");
  ctx.fillStyle=left?"#47788b":"#8b4543";ctx.fillRect(7,-H*.29,13,H*.11);
  ctx.fillStyle="#d4b477";for(let i=0;i<3;i++)ctx.fillRect(i*10-3,-H*.34,8,9);
  ctx.strokeStyle="#39251c";ctx.lineWidth=3;ctx.beginPath();ctx.moveTo(12,-H*.34);ctx.lineTo(12,-H*.48);ctx.stroke();
  poly([[12,-H*.48],[29,-H*.44],[12,-H*.4]],left?"#6eb9c9":"#d56b52");ctx.restore();
}
function drawBeast(u){
  const t=TYPES[u.type],x=u.x,y=depthY(u.depth)+Math.sin(u.phase)*2,scale=.62+u.depth*.52,r=t.size*scale,dir=u.side==="ally"?1:-1;
  const step=Math.sin(u.walk)*4,bodyBob=Math.abs(Math.sin(u.walk))*2.2,attackLunge=u.attack>0?Math.sin((u.attack/.32)*Math.PI)*11:0;
  ctx.save();ctx.translate(x+dir*attackLunge,y-bodyBob);ctx.scale(dir*scale,scale);
  ctx.fillStyle="#4b2d1c66";ctx.beginPath();ctx.ellipse(0,15,r*1.55,6,0,0,Math.PI*2);ctx.fill();
  const body=u.flash>0?"#fff2c9":(u.side==="ally"?t.color:t.dark);ctx.strokeStyle="#37241d";ctx.lineWidth=1.5;
  if(u.type==="serpent"){
    ctx.strokeStyle=body;ctx.lineWidth=10;ctx.beginPath();ctx.moveTo(-r*1.6,5);ctx.quadraticCurveTo(-r,15+Math.sin(u.walk)*3,r*.2,5);ctx.quadraticCurveTo(r*1.2,-7,r*1.5,0);ctx.stroke();
    ctx.fillStyle=body;ctx.beginPath();ctx.arc(r*1.5,-1,7,0,Math.PI*2);ctx.fill();ctx.fillStyle="#f8e3a3";ctx.fillRect(r*1.8,-3,4,2);
  }else{
    ctx.fillStyle=body;ctx.beginPath();ctx.ellipse(0,1,r*1.35,r*.65,0,0,Math.PI*2);ctx.fill();ctx.stroke();
    ctx.strokeStyle=t.dark;ctx.lineWidth=3;ctx.beginPath();ctx.moveTo(-r*1.05,0);ctx.quadraticCurveTo(-r*1.8,-r*.1,-r*1.65+Math.sin(u.walk*.7)*5,-r*.65);ctx.stroke();
    for(let leg=0;leg<4;leg++){const front=leg>=2,phase=u.walk+(leg%2?Math.PI:0)+(front?0:Math.PI),swing=Math.sin(phase)*6,lift=Math.max(0,Math.cos(phase))*3,hip=front?r*.72:-r*.72;ctx.strokeStyle=t.dark;ctx.lineWidth=5;ctx.lineCap="round";ctx.beginPath();ctx.moveTo(hip,3);ctx.lineTo(hip+swing*.5,9-lift);ctx.lineTo(hip+swing,15-lift);ctx.stroke();}
    for(const k of [-1,1])for(const j of [-1,1]){const lift=Math.sin(u.walk+(j<0?Math.PI:0))*4;ctx.strokeStyle=t.dark;ctx.lineWidth=4;ctx.beginPath();ctx.moveTo(k*r*.75,5);ctx.lineTo(k*r*.75+step*j,14+lift);ctx.stroke();}
    ctx.beginPath();ctx.arc(r*.95,-r*.28,r*.43,0,Math.PI*2);ctx.fill();
    ctx.fillStyle="#f4dfb0";ctx.beginPath();ctx.arc(r*1.08,-r*.34,1.7,0,Math.PI*2);ctx.fill();
    if(u.type==="lion"){ctx.fillStyle="#9b5a2e";ctx.beginPath();ctx.arc(r*1.02,-r*.28,r*.53,0,Math.PI*2);ctx.fill();ctx.fillStyle=body;ctx.beginPath();ctx.arc(r*1.1,-r*.3,r*.32,0,Math.PI*2);ctx.fill();}
    if(u.type==="tiger"){ctx.strokeStyle="#3b241c";ctx.lineWidth=2;for(let k=-1;k<=1;k++){ctx.beginPath();ctx.moveTo(k*r*.5,-r*.35);ctx.lineTo(k*r*.5+3,r*.25);ctx.stroke();}}
    if(u.type==="dragon"){
      const flap=Math.sin(u.phase*2.7)*r*.65;ctx.fillStyle="#77352e";poly([[-r*.3,-4],[-r*1.3,-r*1.4-flap],[-r*.1,-r*.7],[r*.2,-r*.2]],"#873d32");
      poly([[r*.2,-r*.2],[r*1.2,-r*1.5+flap],[r*.9,-r*.25]],"#a64b39");
      ctx.fillStyle="#e56c42";ctx.beginPath();ctx.moveTo(r*1.3,-r*.3);ctx.lineTo(r*2.1,-r*.65);ctx.lineTo(r*1.5,-r*.05);ctx.fill();
    }
  }
  ctx.fillStyle="#241b16";ctx.fillRect(-r,-r*1.15,r*2,3);ctx.fillStyle="#7ee18a";ctx.fillRect(-r,-r*1.15,r*2*clamp(u.hp/u.max,0,1),3);
  ctx.restore();
}
document.querySelectorAll(".card").forEach(b=>b.addEventListener("click",()=>{
  selected=b.dataset.unit;document.querySelectorAll(".card").forEach(x=>x.classList.toggle("selected",x===b));
  ui.message.textContent=TYPES[selected].name.toUpperCase()+" SÉLECTIONNÉE";ui.hint.textContent="Touche le terrain pour invoquer "+TYPES[selected].name+".";
}));
canvas.addEventListener("pointerdown",e=>{
  if(paused||ended)return;const t=TYPES[selected];if(energy<t.cost){ui.hint.textContent="Énergie insuffisante : attends sa recharge.";return;}
  const rect=canvas.getBoundingClientRect(),depth=clamp((e.clientY-rect.top)/H,.34,.88);
  energy-=t.cost;addUnit(selected,"ally",depth);ui.hint.textContent=t.name+" rejoint le combat !";ui.message.textContent="COMBAT EN COURS";
});
ui.pause.addEventListener("click",()=>{paused=!paused;ui.pause.textContent=paused?"▶":"Ⅱ";ui.message.textContent=paused?"BATAILLE EN PAUSE":"COMBAT EN COURS";});
$("#restart").addEventListener("click",reset);$("#resultMore").addEventListener("click",()=>{$("#resultOverlay").hidden=true;});$("#resultNext").addEventListener("click",()=>{stage++;$(".stage b").textContent=String(stage).padStart(2,"0");reset();});window.addEventListener("resize",resize);

let coins=1000,crystals=2,fortLevel=1,energyLevel=1,lionCards=3,kills=0,stage=1,rewarded=false;
document.querySelectorAll("[data-screen]").forEach(button=>button.addEventListener("click",()=>{
  const name=button.dataset.screen;
  document.querySelectorAll("[data-screen]").forEach(b=>b.classList.toggle("active",b===button));
  document.querySelectorAll("[data-panel]").forEach(panel=>{panel.hidden=panel.dataset.panel!==name;panel.classList.toggle("active",!panel.hidden);});
}));
document.querySelectorAll("[data-buy]").forEach(button=>button.addEventListener("click",()=>{
  const price=Number(button.dataset.buy);
  if(coins<price){$("#marketStatus").textContent="Pas assez de pièces pour cet achat.";return;}
  coins-=price;$("#coins").textContent=coins;button.textContent="ACHETÉ";button.disabled=true;
  $("#marketStatus").textContent="Carte ajoutée à ta collection de démonstration. Solde : "+coins+" pièces.";
}));
$("#upgradeFort").addEventListener("click",()=>{
  if(coins<1000){$("#upgradeStatus").textContent="Il faut 1 000 pièces pour améliorer la forteresse.";return;}
  coins-=1000;fortLevel++;allyMaxHp+=2000;allyHp+=2000;$("#upgradeStatus").textContent="Forteresse améliorée au niveau "+fortLevel+". (Test local)";updateHud();
});
$("#upgradeEnergy").addEventListener("click",()=>{
  if(crystals<10){$("#upgradeStatus").textContent="Il faut 10 cristaux. Solde actuel : "+crystals+".";return;}
  crystals-=10;energyLevel++;$("#upgradeStatus").textContent="Production d’énergie améliorée au niveau "+energyLevel+".";
});
$("#evolveLion").addEventListener("click",()=>{
  if(lionCards<3){$("#evolveLion").textContent="CARTES INSUFFISANTES";return;}
  lionCards-=3;TYPES.lion.damage+=8;TYPES.lion.hp+=45;$("#evolveLion").textContent="LION ÉVOLUÉ · ATTAQUE +8";
  $("#evolveLion").disabled=true;
});
resize();reset();
