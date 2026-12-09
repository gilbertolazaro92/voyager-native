//137 Verbatim original SceneGame lifetime and skyAlt expressions, no native oracle.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto');
const B=path.resolve(process.argv[2]),D=path.resolve(process.argv[3]);if(fs.existsSync(D))throw Error('Never overwrite oracle');
const file='src/game/scene_game.js',source=fs.readFileSync(path.join(B,file),'utf8');
function between(a,b){const x=source.indexOf(a),y=source.indexOf(b,x);if(x<0||y<x)throw Error('Missing original boundary');return source.slice(x,y);}
const update=between('  updateFlyers(dt) {','  /** Los materiales volando'),step=between('    const targetAlt = ship.aboard ? ship.altitude : 0;','    // Sólo este camino'),initial=between('    this.skyAlt = s.aboard || s.mooredWreck ? s.altitude : 0;','    this.orbitReached = !!save.orbitReached;');
const ctx=vm.createContext({}),cache=new Map();function load(p){p=path.resolve(p);if(!p.startsWith(B+path.sep))throw Error('Outside original');if(cache.has(p))return cache.get(p);const m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context:ctx,identifier:p});cache.set(p,m);return m;}
(async()=>{
 const root=new vm.SourceTextModule('import {stepBlockBursts} from "./harvest_fx.js";export {stepBlockBursts};',{context:ctx,identifier:path.join(B,'src/game/__feedback137__.js')});await root.link((n,m)=>load(path.resolve(path.dirname(m.identifier),n)));await root.evaluate();Object.assign(ctx,root.namespace);vm.runInContext('this.Original=class {'+update+' skyStep(ship,dt){'+step+'} skyInitial(s){'+initial+'}};',ctx);
 const arrivals=[],altitude=[];let id=0;
 for(const count of [0,1,2,8,24])for(const age of [0,.1,.419,.42])for(const dt of [0,.001,.025,.05,.42,1]){
  const s=new ctx.Original(),ages=Array.from({length:count},(_,k)=>k%2?.1:age),tones=[];Object.assign(s,{flyers:ages.map(t=>({t,dur:.42})),blockBursts:[],swing:0,game:{audio:{tone(...args){tones.push(args);}}}});s.updateFlyers(dt);const t=tones[0]||[0,0,'-',0,'-'];arrivals.push([id++,count,age,dt,s.flyers.length,tones.length,...t].join('\t'));
 }
 id=0;for(const phase of ['outside','ready'])for(const moor of [false,true])for(const base of [0,25,900,1150]){
  const s=new ctx.Original(),ship={aboard:phase==='ready'&&!moor,mooredWreck:moor,altitude:base};s.skyInitial(ship);altitude.push([id,-1,phase,+moor,base,0,s.skyAlt].join('\t'));
  for(let k=0;k<48;k++){const phase=k<12||k>=32?'ready':'outside',moor=k>=40;Object.assign(ship,{aboard:phase==='ready'&&!moor,mooredWreck:moor,altitude:base+Math.sin(k*.17)*100});const dt=[0,.001,.025,.05,.5,1][k%6];s.skyStep(ship,dt);altitude.push([id,k,phase,+moor,ship.altitude,dt,s.skyAlt].join('\t'));}id++;
 }
 fs.mkdirSync(D,{recursive:true});for(const [name,rows]of Object.entries({arrivals,altitude}))fs.writeFileSync(path.join(D,name+'.tsv'),rows.join('\n')+'\n');const sha=b=>crypto.createHash('sha256').update(b).digest('hex');fs.writeFileSync(path.join(D,'provenance.json'),JSON.stringify({guide:'1.7.37',scope:'Verbatim updateFlyers plus skyAlt initialization/smoothing expressions; controlled flyer ages and ship states, actual original stepBlockBursts import. No entire SceneGame initialization or WebAudio PCM.',source_sha256:Object.fromEntries([file,...[...cache.keys()].map(p=>path.relative(B,p))].sort().map(p=>[p,sha(fs.readFileSync(path.join(B,p)))])),expressions_sha256:{update:sha(update),step:sha(step),initial:sha(initial)},rows:{arrivals:arrivals.length,altitude:altitude.length}},null,2)+'\n');console.log('FEEDBACK137_ORIGINAL137_ORACLE_PASS',arrivals.length,altitude.length);
})().catch(e=>{console.error(e);process.exitCode=1});
