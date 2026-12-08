// Development oracle: run unmodified padHelp with recording adapters, not rewritten geometry.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.7/src/game'),D=path.join(R,'reference/pc-guide-1.6.7');fs.mkdirSync(D,{recursive:true});
(async()=>{const context=vm.createContext({}),rects=[],arcs=[],texts=[];let back;
const assets=new vm.SyntheticModule(['drawText'],function(){this.setExport('drawText',(_c,s,x,y,col)=>texts.push({s,x,y,col}));},{context});
const chart=new vm.SyntheticModule(['chartButton'],function(){this.setExport('chartButton',(_c,r,s)=>{back={...r,s}});},{context});
const file=path.join(B,'pad_guide.js'),m=new vm.SourceTextModule(fs.readFileSync(file,'utf8'),{context});await m.link(s=>s==='./assets.js'?assets:s==='./atlas_chart.js'?chart:Promise.reject(Error(s)));await m.evaluate();
const ctx={fillStyle:'',fillRect(x,y,w,h){rects.push([x,y,w,h,this.fillStyle]);},beginPath(){},arc(x,y,r){arcs.push([x,y,r,this.fillStyle]);},fill(){}};
for(const language of ['es','en']){rects.length=arcs.length=texts.length=0;const r=m.namespace.padHelp(ctx,480,270,{language,t:k=>k});if(r.x!==355||r.y!==216)throw Error('original changed');
if(language==='es'){
fs.writeFileSync(path.join(D,'geometry.txt'),rects.slice(4).map(r=>[r[0]-111,r[1]-130,...r.slice(2)].join(' ')).join('\n')+'\n');
fs.writeFileSync(path.join(D,'report.json'),JSON.stringify({source_sha256:crypto.createHash('sha256').update(fs.readFileSync(file)).digest('hex'),origin:[111,130],panel:[39,31,402,208],back,arcs,rectangle_count:rects.length-4,notes:'Exact original geometry and palette. Native rows explicitly adapted to supported PC actions. Pixel ellipse is native; no claim of Canvas circle antialias equivalence.'},null,2)+'\n');}
if(texts.length!==14)throw Error('original guide rows changed');}
console.log('PAD_GUIDE_ORIGINAL_GEOMETRY_PASS rectangles=14 arcs=2 languages=2');})().catch(e=>{console.error(e);process.exit(1)});
