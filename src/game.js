(() => {
"use strict";
const $ = (s) => document.querySelector(s);
const canvas = $("#battle");
const ctx = canvas.getContext("2d");
const W = 1200, H = 560;
let dpr = 1, scale = 1, offsetX = 0, offsetY = 0;
let last = 0, paused = false, ended = false, selected = "lion";
let energy = 8, coins = 1000, crystals = 2, stage = 1, kills = 0;
let allyHp = 3000, foeHp = 3000, allyMax = 3000, foeMax = 3000;
let spawnClock = 1.5, enemyClock = 3.5, time = 0, shake = 0;
const units = [], shots = [], particles = [];
const defs = {
 lion:{name:"LION",cost:3,hp:230,damage:28,speed:43,range:42,rate:1.05,kind:"melee",body:"#b87932",dark:"#54331e",mane:"#5a321b",size:1.05},
 tiger:{name:"TIGRE",cost:4,hp:155,damage:39,speed:68,range:45,rate:.85,kind:"melee",body:"#d77d28",dark:"#34231d",mane:"#e9a44d",size:1},
 serpent:{name:"VIPÈRE",cost:2,hp:105,damage:22,speed:38,range:165,rate:1.4,kind:"ranged",body:"#668d48",dark:"#263d2b",size:1},
 dragon:{name:"WYVERNE",cost:5,hp:185,damage:49,speed:47,range:190,rate:1.6,kind:"ranged",body:"#a84d35",dark:"#4c2630",size:1.25}
};
const rand=(a,b)=>a+Math.random()*(b-a);
function resize(){
 const r=canvas.getBoundingClientRect(); dpr=Math.min(devicePixelRatio||1,2);
 canvas.width=Math.max(1,Math.round(r.width*dpr));canvas.height=Math.max(1,Math.round(r.height*dpr));
 scale=Math.min(canvas.width/W,canvas.height/H);offsetX=(canvas.width-W*scale)/2;offsetY=(canvas.height-H*scale)/2;
}
new ResizeObserver(resize).observe(canvas);resize();
function path(points,fill,stroke="#000",lw=1){ctx.beginPath();points.forEach((p,i)=>i?ctx.lineTo(p[0],p[1]):ctx.moveTo(p[0],p[1]));ctx.closePath();ctx.fillStyle=fill;ctx.fill();if(stroke){ctx.strokeStyle=stroke;ctx.lineWidth=lw;ctx.stroke();}}
function ellipse(x,y,rx,ry,fill,stroke=null,lw=1){ctx.beginPath();ctx.ellipse(x,y,rx,ry,0,0,Math.PI*2);ctx.fillStyle=fill;ctx.fill();if(stroke){ctx.strokeStyle=stroke;ctx.lineWidth=lw;ctx.stroke();}}
function line(x1,y1,x2,y2,color,w=2){ctx.beginPath();ctx.moveTo(x1,y1);ctx.lineTo(x2,y2);ctx.strokeStyle=color;ctx.lineWidth=w;ctx.stroke();}
function rounded(x,y,w,h,r,fill,stroke=null,lw=1){ctx.beginPath();ctx.roundRect(x,y,w,h,r);ctx.fillStyle=fill;ctx.fill();if(stroke){ctx.strokeStyle=stroke;ctx.lineWidth=lw;ctx.stroke();}}
function drawSky(){
 const g=ctx.createLinearGradient(0,0,0,H);g.addColorStop(0,"#c4a16b");g.addColorStop(.45,"#e2b875");g.addColorStop(1,"#a65f31");ctx.fillStyle=g;ctx.fillRect(0,0,W,H);
 // far mesas
 path([[0,205],[80,125],[150,145],[235,88],[315,150],[420,115],[505,175],[610,105],[700,145],[790,83],[890,155],[1000,104],[1090,140],[1200,90],[1200,340],[0,340]],"#9a714b","#805b3c",2);
 path([[0,245],[130,180],[220,210],[340,150],[470,220],[610,165],[760,220],[880,165],[1010,225],[1120,170],[1200,200],[1200,370],[0,370]],"#b48754",null);
 // dunes
 const sand=ctx.createLinearGradient(0,180,0,H);sand.addColorStop(0,"#dca65e");sand.addColorStop(.55,"#c98743");sand.addColorStop(1,"#8f512b");ctx.fillStyle=sand;ctx.fillRect(0,220,W,H-220);
 ctx.beginPath();ctx.moveTo(0,320);ctx.bezierCurveTo(260,250,420,340,640,292);ctx.bezierCurveTo(860,245,1000,310,1200,270);ctx.lineTo(1200,560);ctx.lineTo(0,560);ctx.closePath();ctx.fillStyle="#d69a50";ctx.fill();
 ctx.beginPath();ctx.moveTo(0,410);ctx.bezierCurveTo(290,340,480,430,720,380);ctx.bezierCurveTo(950,340,1080,420,1200,370);ctx.lineTo(1200,560);ctx.lineTo(0,560);ctx.fillStyle="#c17a3b";ctx.fill();
 // sand strokes and scattered stones
 for(let i=0;i<95;i++){let x=(i*173)%W,y=245+((i*67)%300),len=8+((i*19)%30);ctx.strokeStyle=i%2?"#f1c07855":"#77432144";ctx.lineWidth=1+(i%3);ctx.beginPath();ctx.moveTo(x,y);ctx.lineTo(x+len,y-(i%5));ctx.stroke();}
 for(let i=0;i<28;i++){let x=(i*97+43)%W,y=280+((i*83)%250);ellipse(x,y,3+(i%7),2+(i%4),i%2?"#8b5b32":"#d9b16e","#684529",1);}
 // cacti
 cactus(310,275,.75);cactus(870,260,1.1);cactus(1045,325,.55);
 // dry shrubs
 for(const [x,y] of [[180,430],[700,470],[970,490],[490,300]]){ctx.strokeStyle="#927044";ctx.lineWidth=3;for(let j=0;j<5;j++){ctx.beginPath();ctx.moveTo(x,y);ctx.quadraticCurveTo(x+(j-2)*9,y-25,x+(j-2)*14,y-12-j*3);ctx.stroke();}}
}
function cactus(x,y,s){ctx.save();ctx.translate(x,y);ctx.scale(s,s);ctx.strokeStyle="#42713c";ctx.lineWidth=12;ctx.lineCap="round";ctx.beginPath();ctx.moveTo(0,0);ctx.lineTo(0,-74);ctx.moveTo(0,-43);ctx.lineTo(-18,-43);ctx.lineTo(-18,-62);ctx.moveTo(0,-31);ctx.lineTo(17,-31);ctx.lineTo(17,-52);ctx.stroke();ctx.strokeStyle="#92ad5b";ctx.lineWidth=2;ctx.beginPath();ctx.moveTo(-3,-5);ctx.lineTo(-3,-70);ctx.stroke();ctx.restore();}
function drawCastle(side){
 const left=side==="ally",x=left?0:1040,dir=left?1:-1;
 ctx.save();ctx.translate(x,0);
 // shadow
 ellipse(left?95:65,518,150,22,"#42281855");
 // wall mass
 const wall=ctx.createLinearGradient(0,0,170,0);wall.addColorStop(0,left?"#4b5558":"#3d424b");wall.addColorStop(.5,"#a3a19a");wall.addColorStop(1,"#4a5054");
 rounded(left?0:55,120,115,420,12,wall,"#33383b",5);
 // masonry rows
 for(let y=145;y<530;y+=32){line(left?0:55,y,left?115:170,y,"#30383b",3);for(let xx=left?5:60;xx<(left?110:165);xx+=37)line(xx+(Math.floor(y/32)%2)*16,y,xx+(Math.floor(y/32)%2)*16,y+30,"#50585b",2);}
 // tower
 rounded(left?18:75,40,94,170,8,"#7d8584","#343b3e",6);
 for(let i=0;i<5;i++){rounded((left?12:69)+i*20,26,17,27,2,"#8d9491","#343b3e",3);}
 // roof turret
 path([[left?12:69,42],[left?65:122,0],[left?118:175,42]],"#56636a","#28343b",5);
 // gate
 rounded(left?57:0,355,64,145,28,"#201a19","#b6a27b",5);
 rounded(left?67:10,367,44,128,20,"#473329","#201c1b",3);
 // blue/red banner
 path([[left?8:161,205],[left?43:126,219],[left?42:125,375],[left?8:161,354]],left?"#155e9a":"#8c2634","#d9b46e",3);
 for(let yy=235;yy<350;yy+=34){line(left?15:154,yy,left?35:134,yy+10,"#efc66b",4);}
 ctx.restore();
}
function drawBattlefield(){
 drawSky();
 // distant bones/rock detail
 path([[730,246],[760,220],[775,248],[797,219],[820,250],[850,230],[875,254],[850,265],[760,264]],"#d8c9a2","#8e8064",3);
 for(let i=0;i<4;i++)line(765+i*22,250,748+i*27,278,"#cfc09b",5);
 drawCastle("ally");drawCastle("foe");
 // ground plane perspective tracks
 for(let i=0;i<7;i++){let y=360+i*32;ctx.strokeStyle="#80502c33";ctx.lineWidth=2;ctx.beginPath();ctx.moveTo(180,y);ctx.quadraticCurveTo(600,y-35,1020,y+5);ctx.stroke();}
}
function beast(u){
 const bob=Math.sin(time*8+u.phase)*3, walk=Math.sin(time*11+u.phase), x=u.x,y=u.y+bob,dir=u.side==="ally"?1:-1;
 ctx.save();ctx.translate(x,y);ctx.scale(dir*u.size,u.size);
 ellipse(0,18,29,8,"#38231555");
 // tail
 ctx.strokeStyle=u.type==="serpent"?u.dark:u.body;ctx.lineWidth=u.type==="serpent"?9:7;ctx.lineCap="round";ctx.beginPath();
 if(u.type==="serpent"){ctx.moveTo(-20,2);ctx.bezierCurveTo(-45,12+walk*4,-52,-15+walk*5,-72,-3+walk*7);}else{ctx.moveTo(-22,-1);ctx.quadraticCurveTo(-39,-22+walk*3,-51,-8+walk*3);}ctx.stroke();
 if(u.type==="serpent"){
   for(let i=0;i<5;i++){let xx=-24-i*11,yy=Math.sin(time*5+u.phase+i*.7)*7;ellipse(xx,yy,13,8,u.body,u.dark,2);}
   ellipse(29,-4,17,12,u.body,u.dark,2);path([[37,-8],[51,-4],[38,1]],"#8cab61",u.dark,2);ellipse(42,-5,2,2,"#f9df69");
 }else{
   // legs articulated
   for(let i=0;i<4;i++){let lx=-18+(i%2)*27,front=i>=2,phase=walk*(i%2?1:-1),ly=4+(front?1:0);
     ctx.strokeStyle=u.dark;ctx.lineWidth=8;ctx.beginPath();ctx.moveTo(lx,ly);ctx.lineTo(lx+phase*5,ly+16);ctx.lineTo(lx+phase*8,ly+28);ctx.stroke();ellipse(lx+phase*8+4,ly+28,7,3,u.dark);}
   ellipse(0,-3,31,19,u.body,u.dark,3);
   if(u.type==="lion"){ellipse(24,-9,19,19,u.mane,u.dark,2);ellipse(32,-10,10,9,u.body,u.dark,2);}
   if(u.type==="tiger"){ellipse(25,-7,14,12,u.body,u.dark,2);for(let i=0;i<4;i++)line(-12+i*10,-18,-8+i*10,-7,"#3a241c",3);}
   if(u.type==="dragon"){ctx.save();ctx.rotate(Math.sin(time*8+u.phase)*.4);path([[-7,-12],[-38,-42],[-28,-7],[-43,3],[-6,4]],"#a34c37",u.dark,3);ctx.restore();path([[22,-10],[35,-28],[39,-8]],"#bd6242",u.dark,2);}
   // head ears muzzle eyes
   ellipse(28,-13,12,10,u.body,u.dark,2);ellipse(39,-10,7,5,"#d9a46a",u.dark,1);ellipse(31,-16,2.4,2.4,"#f7e9b5");ellipse(32,-16,1,1,"#16120e");
   if(u.type==="lion"){path([[23,-20],[21,-31],[31,-23]],u.mane,u.dark,1);}
   if(u.type==="dragon"){path([[26,-19],[32,-33],[36,-19]],"#e3a64b",u.dark,2);}
 }
 // health bar
 rounded(-25,-43,50,5,2,"#201a18");rounded(-25,-43,50*Math.max(0,u.hp/u.max),5,2,u.side==="ally"?"#69d76b":"#e5534f");
 ctx.restore();
}
function makeUnit(type,side,x,y){const d=defs[type];return{type,side,x,y,hp:d.hp,max:d.hp,damage:d.damage,speed:d.speed,range:d.range,rate:d.rate,kind:d.kind,body:d.body,dark:d.dark,mane:d.mane||d.dark,size:d.size,phase:rand(0,6),cool:rand(.1,.8),dead:false};}
function spawn(type,side){let x=side==="ally"?145:1050;let y=rand(365,505);units.push(makeUnit(type,side,x,y));}
function drawUnitCount(){const a=units.filter(u=>u.side==="ally"&&!u.dead).length,e=units.filter(u=>u.side==="foe"&&!u.dead).length;$(".live").innerHTML="<i></i> "+a+" ALLIÉS · "+e+" ENNEMIS";}
function particle(x,y,color,n=7){for(let i=0;i<n;i++)particles.push({x,y,vx:rand(-90,90),vy:rand(-110,20),life:rand(.25,.65),max:.65,color,r:rand(2,5)});}
function fire(u,target){const dx=target.x-u.x,dy=target.y-u.y;shots.push({x:u.x+(u.side==="ally"?22:-22),y:u.y-12,vx:dx/Math.hypot(dx,dy)*360,vy:dy/Math.hypot(dx,dy)*360,life:2,side:u.side,damage:u.damage,type:u.type});}
function update(dt){
 if(paused||ended)return;time+=dt;energy=Math.min(10,energy+dt*.48);spawnClock-=dt;enemyClock-=dt;
 if(enemyClock<=0){const types=["lion","tiger","serpent","dragon"];spawn(types[Math.floor(rand(0,types.length))],"foe");enemyClock=Math.max(2.8,6-stage*.12);}
 if(spawnClock<=0){spawnClock=1.2; if(units.filter(u=>u.side==="ally"&&!u.dead).length===0) $("#message").textContent="INVOQUE TES CRÉATURES";}
 for(const u of units){if(u.dead)continue;u.cool-=dt;let targets=units.filter(v=>!v.dead&&v.side!==u.side);let target=targets.sort((a,b)=>Math.abs(a.x-u.x)-Math.abs(b.x-u.x))[0];
   if(target){const dist=Math.hypot(target.x-u.x,(target.y-u.y)*.8);if(dist>u.range){u.x+=(u.side==="ally"?1:-1)*u.speed*dt;u.y+=(target.y-u.y)*dt*.35;}else if(u.cool<=0){if(u.kind==="ranged")fire(u,target);else{target.hp-=u.damage;particle((u.x+target.x)/2,u.y-8,"#f7d18a",4);shake=2;}u.cool=u.rate;}}
   else{const baseX=u.side==="ally"?1080:120; if(Math.abs(baseX-u.x)<u.range){if(u.cool<=0){if(u.side==="ally")foeHp=Math.max(0,foeHp-u.damage);else allyHp=Math.max(0,allyHp-u.damage);u.cool=u.rate;particle(baseX,u.y,"#ffcb6a",4);}}else u.x+=(u.side==="ally"?1:-1)*u.speed*dt;}
   if(u.hp<=0&&!u.dead){u.dead=true;if(u.side==="foe"){kills++;coins+=8;}particle(u.x,u.y,"#d9a66a",13);}
 }
 for(let i=shots.length-1;i>=0;i--){const s=shots[i];s.x+=s.vx*dt;s.y+=s.vy*dt;s.life-=dt;const t=units.find(u=>!u.dead&&u.side!==s.side&&Math.hypot(u.x-s.x,u.y-s.y)<25);if(t){t.hp-=s.damage;particle(s.x,s.y,s.type==="dragon"?"#ff8a39":"#b8e875",7);shots.splice(i,1);}else if(s.life<=0||s.x<0||s.x>W)shots.splice(i,1);}
 for(let i=particles.length-1;i>=0;i--){const p=particles[i];p.x+=p.vx*dt;p.y+=p.vy*dt;p.vy+=190*dt;p.life-=dt;if(p.life<=0)particles.splice(i,1);}
 units.splice(0,units.length,...units.filter(u=>!u.dead));
 allyHp=Math.max(0,allyHp);foeHp=Math.max(0,foeHp);
 if(allyHp<=0||foeHp<=0){ended=true;$("#resultTitle").textContent=foeHp<=0?"VICTOIRE":"DÉFAITE";$("#kills").textContent=kills;$("#lifeLeft").textContent=Math.round(allyHp/allyMax*100)+"%";$("#resultOverlay").hidden=false;if(foeHp<=0)coins+=187;}
 updateHud();
}
function updateHud(){
 $("#allyHp").textContent=Math.ceil(allyHp)+" / "+allyMax;$("#foeHp").textContent=Math.ceil(foeHp)+" / "+foeMax;
 $("#allyBar").style.width=(allyHp/allyMax*100)+"%";$("#foeBar").style.width=(foeHp/foeMax*100)+"%";
 $("#energy").textContent=Math.floor(energy);$(".mana em").style.width=(energy/10*100)+"%";$("#coins").textContent=coins;$("#homeCoins").textContent=coins;$("#homeCrystals").textContent=crystals;$("#homeStage").textContent=stage;
 drawUnitCount();
}
function draw(){
 ctx.setTransform(1,0,0,1,0,0);ctx.fillStyle="#24180f";ctx.fillRect(0,0,canvas.width,canvas.height);ctx.setTransform(scale,0,0,scale,offsetX,offsetY);
 drawBattlefield();
 // lane markers
 ctx.strokeStyle="#fff0c022";ctx.setLineDash([12,12]);ctx.beginPath();ctx.moveTo(140,420);ctx.lineTo(1060,420);ctx.stroke();ctx.setLineDash([]);
 units.sort((a,b)=>a.y-b.y).forEach(beast);
 for(const s of shots){ctx.save();ctx.translate(s.x,s.y);ctx.rotate(Math.atan2(s.vy,s.vx));ctx.shadowBlur=13;ctx.shadowColor=s.type==="dragon"?"#ff6b24":"#a9ed76";ctx.fillStyle=s.type==="dragon"?"#ff9b38":"#b7e86a";ctx.beginPath();ctx.ellipse(0,0,s.type==="dragon"?12:9,4,0,0,Math.PI*2);ctx.fill();ctx.restore();}
 for(const p of particles){ctx.globalAlpha=Math.max(0,p.life/p.max);ellipse(p.x,p.y,p.r,p.r,p.color);ctx.globalAlpha=1;}
 // dust behind advancing units
 for(const u of units){if(!u.dead&&Math.random()<.07)particle(u.x-(u.side==="ally"?18:-18),u.y+12,"#d7a66a",1);}
 if(paused){ctx.fillStyle="#090d12aa";ctx.fillRect(0,0,W,H);ctx.fillStyle="#fff0d0";ctx.font="bold 48px Georgia";ctx.textAlign="center";ctx.fillText("PAUSE",W/2,H/2);}
}
function frame(now){const dt=Math.min(.04,(now-last)/1000||0);last=now;update(dt);draw();requestAnimationFrame(frame);}
function reset(){units.length=0;shots.length=0;particles.length=0;energy=8;allyHp=allyMax;foeHp=foeMax;kills=0;ended=false;paused=false;time=0;enemyClock=2;$("#resultOverlay").hidden=true;$("#pause").textContent="Ⅱ";$("#message").textContent="TOUCHE UNE CARTE POUR INVOQUER";updateHud();}
$("#deck").addEventListener("click",e=>{const card=e.target.closest("[data-unit]");if(!card)return;selected=card.dataset.unit;document.querySelectorAll(".card").forEach(c=>c.classList.toggle("selected",c===card));$("#message").textContent="PRÊT : "+defs[selected].name+" · "+defs[selected].cost+" ÉNERGIE";});
canvas.addEventListener("pointerdown",e=>{if(paused||ended)return;const d=defs[selected];if(energy<d.cost){$("#message").textContent="ÉNERGIE INSUFFISANTE";return;}energy-=d.cost;const r=canvas.getBoundingClientRect();const x=(e.clientX-r.left)*canvas.width/r.width,y=(e.clientY-r.top)*canvas.height/r.height;const wx=(x-offsetX)/scale,wy=(y-offsetY)/scale;spawn(selected,"ally");const u=units[units.length-1];u.x=Math.max(130,Math.min(480,wx));u.y=Math.max(350,Math.min(515,wy));$("#message").textContent=defs[selected].name+" DÉPLOYÉ";updateHud();});
$("#pause").addEventListener("click",()=>{paused=!paused;$("#pause").textContent=paused?"▶":"Ⅱ";});
$("#restart").addEventListener("click",reset);
$("#resultMore").addEventListener("click",()=>{$("#resultOverlay").hidden=true;});
$("#resultNext").addEventListener("click",()=>{stage++;$(".stage b").textContent=String(stage).padStart(2,"0");reset();});
document.querySelectorAll("[data-screen]").forEach(b=>b.addEventListener("click",()=>{document.querySelectorAll("[data-screen]").forEach(x=>x.classList.toggle("active",x===b));document.querySelectorAll("[data-panel]").forEach(p=>p.hidden=p.dataset.panel!==b.dataset.screen);}));
document.querySelectorAll("[data-go]").forEach(b=>b.addEventListener("click",()=>{const n=b.dataset.go;document.querySelectorAll("[data-screen]").forEach(x=>x.classList.toggle("active",x.dataset.screen===n));document.querySelectorAll("[data-panel]").forEach(p=>p.hidden=p.dataset.panel!==n);}));
$("#startCampaign").addEventListener("click",()=>{reset();document.querySelector(".battle-frame").scrollIntoView({behavior:"smooth",block:"center"});});
document.querySelectorAll("[data-buy]").forEach(b=>b.addEventListener("click",()=>{const cost=Number(b.dataset.buy);if(coins<cost){$("#marketStatus").textContent="Pièces insuffisantes.";return;}coins-=cost;$("#marketStatus").textContent="Carte achetée ! Solde : "+coins+" pièces.";updateHud();}));
$("#upgradeFort").addEventListener("click",()=>{if(coins<1000){$("#upgradeStatus").textContent="Il faut 1000 pièces.";return;}coins-=1000;allyMax+=2000;allyHp+=2000;$("#upgradeStatus").textContent="Forteresse améliorée !";updateHud();});
$("#upgradeEnergy").addEventListener("click",()=>{if(crystals<10){$("#upgradeStatus").textContent="Il faut 10 cristaux.";return;}crystals-=10;$("#upgradeStatus").textContent="Production d'énergie améliorée.";updateHud();});
$("#evolveLion").addEventListener("click",()=>{$("#evolveLion").textContent="ÉVOLUTION DISPONIBLE APRÈS 3 CARTES";});
reset();spawn("lion","foe");requestAnimationFrame(frame);
})();