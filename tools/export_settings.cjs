// Build-time only: execute actual 1.6.7 mixer/graphics/foley functions as test oracles.
const fs=require('fs'),path=require('path'),vm=require('vm');
const root=path.resolve(__dirname,'../reference/original-1.6.7/src'),base=path.resolve(__dirname,'..'),ctx=vm.createContext({console}),cache=new Map();
function load(file){file=path.resolve(file);if(cache.has(file))return cache.get(file);const m=new vm.SourceTextModule(fs.readFileSync(file,'utf8'),{context:ctx,identifier:file});cache.set(file,m);return m;}
(async()=>{
 const M={};for(const n of ['mixer','effects','foley_bank']){const m=load(path.join(root,'core',n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status==='linked')await m.evaluate();M[n]=m.namespace;}
 const rows=['defaults '+Object.values(M.mixer.MIX_DEFAULTS).join(' ')];
 for(const v of [-100,-1,0,.1,.49,.5,1.5,24.4,24.5,25,99.5,100,101,10000])rows.push('percent '+v+' '+M.mixer.percent(v));
 const cases=['{}','null','broken','{"wind":-99,"master":50.5,"music":230}','{"wind":"50","ship":10.5,"field":null,"alien":0}'];
 for(let i=0;i<cases.length;i++)rows.push('load '+i+' '+Object.values(M.mixer.loadLevels({getItem(){return cases[i]}})).join(' '));
 for(const v of [-5,.74,.75,1,1.125,1.8,2.9]){
  const storage={getItem(){return '{}'},setItem(){}},stage={classList:{toggle(){}}};const g=new M.effects.GraphicsSettings(stage,{},storage);g.rememberZoom(v);rows.push('zoom '+v+' '+g.options.zoom);
 }
 fs.writeFileSync(path.join(base,'reference/settings-golden.txt'),rows.join('\n')+'\n');
 const pcm=M.foley_bank.synthFoley('windPass');const b=Buffer.alloc(pcm.length*4);pcm.forEach((v,i)=>b.writeFloatLE(v,i*4));fs.writeFileSync(path.join(base,'reference/wind-golden.f32'),b);
 console.log('Exported original mixer/graphics vectors and '+pcm.length+' mono wind samples at 22050 Hz.');
})().catch(e=>{console.error(e);process.exit(1)});
