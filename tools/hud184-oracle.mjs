// Differential oracle: executes original1750 functions, no native layouts/results imported.
import fs from 'node:fs';import vm from 'node:vm';
const [root,out]=process.argv.slice(2);fs.mkdirSync(out,{recursive:true});
const read=n=>fs.readFileSync(root+'/src/game/'+n+'.js','utf8');
const ink=read('panel_ink'),hud=read('hud');
const fn=(s,name)=>{let a=s.indexOf('export function '+name+'(');if(a<0)a=s.indexOf('function '+name+'(');let b=s.indexOf('\nexport function ',a+1);return s.slice(a,b<0?undefined:b).replace(/^export /,'');};
let rects=[],texts=[];let c={fillStyle:'',fillRect(x,y,w,h){rects.push([x,y,w,h,parseInt(this.fillStyle.slice(1)+'ff',16)]);}};
const ctx={M:4,TILE:16,textWidth:s=>s.length?s.length*6-1:0,clamp:(x,a,b)=>Math.max(a,Math.min(b,x)),wrap:(x,n)=>((x%n)+n)%n,rect:(x,y,w,h)=>({x,y,w,h}),drawText(c,s,x,y,color){texts.push([s,x,y,parseInt(color.slice(1)+'ff',16)]);},U:{amber:'#ffd582'}};
vm.createContext(ctx);vm.runInContext(['block','cut','shorten','words'].map(n=>fn(ink,n)).join('\n'),ctx);
vm.runInContext(hud.slice(hud.indexOf('function notice('),hud.indexOf('export class Hud')),ctx);
vm.runInContext(read('environment_ink').replace(/^import[^;]*;/gm,'').replace(/export /g,''),ctx);
const environment=read('environment');vm.runInContext(environment.slice(environment.indexOf('export function hasRoof')).replace(/export /g,''),ctx);
vm.runInContext(hud.slice(hud.indexOf('export class Hud'),hud.indexOf('\nexport function phaseLabel')).replace('export ',''),ctx);vm.runInContext('globalThis.H=Hud',ctx);
const corpus=['Guardado confirmado','Publicado, durabilidad incierta: reintenta guardar','Registro recuperado; entrada revocada','Accion rechazada: revisar permisos/estado','FRÍO Y RADIACIÓN: ÁREA A CUBIERTO','A-D / STICK: CAMINAR. ESPACIO / A: SALTAR. W: JET. C / RB / CLICK: HERRAMIENTA. Q / B: CAMBIAR. E / X: EMBARCAR CERCA DE NAVE. F5 / Y GUARDA.','corto  doble    espacio','x'.repeat(80),'','Alpha beta gamma delta epsilon '.repeat(5)];
let lines=[];
for(const text of corpus)for(const w of [43,65,150,460])lines.push(JSON.stringify({kind:'words',text,width:w,lines:ctx.words(text,w)}));
const boxes=[[],[{x:4,y:4,w:132,h:24},{x:352,y:4,w:124,h:24},{x:4,y:29,w:132,h:21},{x:4,y:52,w:132,h:23},{x:352,y:69,w:124,h:13},{x:4,y:256,w:472,h:11}], [{x:4,y:4,w:472,h:200}], [{x:140,y:4,w:198,h:13},{x:4,y:30,w:80,h:13},{x:340,y:16,w:136,h:22}], [{x:0,y:0,w:480,h:270}]];
for(const text of corpus)for(const w of [320,480,640])for(const h of [180,270])for(const occupied of boxes)lines.push(JSON.stringify({kind:'notice',text,w,h,occupied,result:ctx.notice(text,w,h,occupied)}));
for(const text of corpus){let max=460,ls=ctx.textWidth(text)<=max?[text]:text.split(/\s{2,}/).flatMap(t=>ctx.words(t,max));if(!text)ls=[];let tw=ls.length?Math.max(...ls.map(ctx.textWidth))+12:0,th=ls.length?ls.length*9+5:0;lines.push(JSON.stringify({kind:'hint',text,result:ls.length?{x:Math.round((480-tw)/2),y:253-th,w:tw,h:th,lines:ls}:null}));}
for(const [key,label]of [['exposed','Expuesto'],['covered','A cubierto'],['sealed','Sellado']]){rects=[];texts=[];let result=ctx.exposureBadge(c,key,{t:()=>label},4,77);lines.push(JSON.stringify({kind:'badge',key,rects,texts,result}));}
for(const phase of ['outside','closing','opening','ready','boarding','disembark'])for(const x of [-1,0,8,15.999,16,63.999,64])for(const head of [31.978,31.98,32,64])for(const hole of [-1,0,3])for(const ice of [false,true]){
 const planet={widthTiles:4,heightMap:[1,1,1,1],tileAt:(c,r)=>c!==hole&&r===1,sheet:{cols:new Map(ice?[[0,{lid:4}],[3,{lid:7}]]:[])}};let eva={x,y:head+20,w:14,h:20};let ship={phase,aboard:['closing','opening','ready'].includes(phase)};let result=ctx.exposureAt({planet,player:eva,ship});lines.push(JSON.stringify({kind:'cover',phase,x,head,hole,ice,result}));
}
for(const s of [{yard:{}},{inside:{site:0,orbital:false,room:'lock'},hab:{}},{inside:{site:{},room:'lab'}},{inside:{orbital:true,room:'collar'}},{inside:{orbital:false,room:'bunk'},hab:{}}])lines.push(JSON.stringify({kind:'inside',scene:s,result:ctx.exposureAt(s)}));
const queue=new ctx.H(480,270);for(let i=0;i<5;i++){queue.toast('MSG '+i);lines.push(JSON.stringify({kind:'queue',push:'MSG '+i,items:queue.toasts.map(t=>({text:t.text,life:t.life}))}));}
for(const dt of [.025,.5,.9,.7,.45,.025]){queue.update(dt);lines.push(JSON.stringify({kind:'queue',dt,items:queue.toasts.map(t=>({text:t.text,life:t.life}))}));}
fs.writeFileSync(out+'/hud184.jsonl',lines.join('\n')+'\n');console.log('HUD184_ORIGINAL_ORACLE_PASS rows='+lines.length);
