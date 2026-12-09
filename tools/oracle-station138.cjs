//138 Execute original S0 hull/sky/pose functions, extracted verbatim. Canvas only;
// S0 lettering is deliberately excluded from geometry hash (not installed assets).
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Never overwrite corpus');
const sources={},read=n=>{const s=fs.readFileSync(path.join(B,n),'utf8');sources[n]=crypto.createHash('sha256').update(s).digest('hex');return s;};
const util=read('src/game/util.js'),hull=read('src/game/yard_hull.js'),scene=read('src/game/yard_scene.js'),motion=read('src/game/live_motion.js');
function slice(s,a,b){const i=s.indexOf(a),j=s.indexOf(b,i);if(i<0||j<0)throw Error('Missing extraction boundaries');return s.slice(i,j);}
function canvas(w,h){const out={w,h,data:new Uint8ClampedArray(w*h*4)};const ctx={fillStyle:'#000000',fillRect(x,y,w,h){x=Math.round(x);y=Math.round(y);w=Math.round(w);h=Math.round(h);let c=parseInt(this.fillStyle.slice(1),16);for(let yy=Math.max(0,y);yy<Math.min(out.h,y+h);yy++)for(let xx=Math.max(0,x);xx<Math.min(out.w,x+w);xx++){let k=(yy*out.w+xx)*4;out.data[k]=c>>>16;out.data[k+1]=(c>>>8)&255;out.data[k+2]=c&255;out.data[k+3]=255;}},createImageData(w,h){return {data:new Uint8ClampedArray(w*h*4)};},putImageData(b){out.data.set(b.data);}};out.getContext=()=>ctx;return out;}
let code=slice(util,'export function makeRng','/** Hash entero').replace('export ','')+'\nconst clamp=(x,a,b)=>Math.max(a,Math.min(b,x)),lerp=(a,b,t)=>a+(b-a)*t;\n';
code+=slice(hull,'export const METAL','const hulls =').replaceAll('export ','');
code+='const hulls=new WeakMap();\n'+slice(hull,'export function hullPlate','export function hullIcon').replace('export ','');
code+=slice(scene,'const skies =','export function yardWorld'); // includes unused exterior (never called)
code+=slice(motion,'const smooth =','export function deckApproach').replaceAll('export ','')+'\n'+slice(motion,'export function deckApproach','export function motionPaused').replace('export ','');
code+='\nthis.api={hullPlate,sky,poseAt,portAttitude,deckApproach};';
// R=block and ease are declared in original yard_scene imports/header, preserve expressions.
const ctx=vm.createContext({makeCanvas:canvas,drawText(){},block(c,x,y,w,h,col){if(w<=0||h<=0)return;c.fillStyle=col;c.fillRect(Math.round(x),Math.round(y),Math.round(w),Math.round(h));}});
code=code.replace('const skies =','const ease=(x)=>{x=clamp(x,0,1);return x*x*(3-2*x);};\nconst skies =');vm.runInContext(code,ctx);const a=ctx.api;
function hash(data){let h=2166136261;for(const b of data)h=Math.imul(h^b,16777619)>>>0;return h;}
fs.mkdirSync(D,{recursive:true});const rows=[],poses=[];
for(const seed of [0,1,41,1479,4294967295])for(let variant=0;variant<4;variant++){
 const v={mast:12+variant*4,crane:16+variant*3,tanks:2+variant,solar:3+variant,bridge:variant%3,sun:variant-1},d={seed,hull:v};const im=a.hullPlate(d),sky=a.sky(d,674,445);rows.push([seed,...Object.values(v),hash(im.data),hash(sky.data)].join('\t'));if(seed===41&&variant===0)fs.writeFileSync(path.join(D,'sky.bin'),sky.data);
}
for(const [w,h]of [[674,445],[280,150],[120,80],[1920,1080]])for(const stage of ['hold','capture','release'])for(const u of [0,.1,.52,.66,.69,.84,.9,.995,1]){
 const p=a.poseAt(w,h,null,u),b=a.portAttitude(stage,u),d=a.deckApproach({sx:350,u});poses.push([w,h,stage,u,...Object.values(p),b.tilt,b.gear,b.compression,b.rcs,b.engine,+b.lights,d.x,d.y,d.scale].join('\t'));
}
for(const [n,r]of Object.entries({hull:rows,poses}))fs.writeFileSync(path.join(D,n+'.tsv'),r.join('\n')+'\n');
fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({guide:'1.7.37',scope:'Verbatim original ordinary hullPlate/helpers (S0 label excluded), sky complete RGBA hash plus sample, poseAt/portAttitude/deckApproach. No F0, browser, NPC radio, interior art or whole yardWorld.',source_sha256:sources,extracted_sha256:crypto.createHash('sha256').update(code).digest('hex'),rows:{hull:rows.length,poses:poses.length}},null,2)+'\n');console.log('STATION138_ORIGINAL137_ORACLE_PASS',rows.length,poses.length);
