// Original1.6.11 ScrewUnit oracle. Whole field_combat source evaluated; non-tool deps denied.
const fs=require('fs'),path=require('path'),vm=require('vm'),crypto=require('crypto'),zlib=require('zlib');
const R=path.resolve(__dirname,'..'),B=path.join(R,'reference/original-1.6.11/src/game'),D=path.join(R,'reference/screw-unit-1.6.11');fs.mkdirSync(D,{recursive:true});
const file=path.join(B,'field_combat.js'),source=fs.readFileSync(file,'utf8'),ctx=vm.createContext({console}),cache=new Map(),imports=new Map();
for(const m of source.matchAll(/import\s*\{([^}]+)\}\s*from\s*["']([^"']+)["']/g)){let p=path.resolve(B,m[2]);imports.set(p,m[1].split(',').map(n=>n.trim().split(/\s+as\s+/)[0]));}
function load(p){if(cache.has(p))return cache.get(p);let m;if(p===file||path.basename(p)==='util.js')m=new vm.SourceTextModule(fs.readFileSync(p,'utf8'),{context:ctx,identifier:p});else m=new vm.SyntheticModule(imports.get(p)||[],function(){for(const n of imports.get(p)||[])this.setExport(n,n==='TILE'?16:()=>{throw Error('outside tool contract '+p+':'+n)})},{context:ctx,identifier:p});cache.set(p,m);return m;}
(async()=>{const root=load(file);await root.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));await root.evaluate();const{ScrewUnit,shotLimit}=root.namespace,rows=[],counts={};let ticks=0,fits=0,fires=0;
 const put=(op,input,result)=>{rows.push(JSON.stringify({op,input,result}));counts[op]=(counts[op]||0)+1;},cap=u=>({save:u.save(),cap:u.cap,appearance:u.appearance,bars:u.bars,waitRelease:u.waitRelease,flash:u.flash,angle:u.angle,padAim:u.padAim});
 const raw=[null,false,true,0,-1,.5,1,1e-9,.18,.180000001,2,7,8,9,10,14,63,64,65,1e100,'8',{},[],9007199254740991];
 for(let k=0;k<8192;k++){let i={data:{v:k%3,mode:k%5?'fuego':'broca',heat:raw[k%raw.length],lock:raw[(k>>3)%raw.length],delay:raw[(k>>6)%raw.length]},limit:raw[(k>>4)%raw.length]};let u=new ScrewUnit(i.data,i.limit);put('construct',i,{limit:shotLimit(i.limit),state:cap(u)});}
 for(let k=0;k<256;k++){
  const i={data:{mode:'fuego',heat:k%15,lock:k%4===0?1.5:0,delay:(k%3)*.06},limit:[8,10,12,14,64][k%5],ops:[]},result=[],u=new ScrewUnit(i.data,i.limit);
  for(let t=0;t<320;t++){
   let op=t===0||t%71===0?{kind:'release'}:t%61===0?{kind:'interrupt'}:t%53===0?{kind:'toggle'}:t%47===0?{kind:'fit',limit:[8,10,12,14,64,3,.5,'14',null][(k+t)%9]}:{kind:'step',dt:[0,1/60,.18,.18000001,.065,1e-9,1.999999999,2,3.4][(k+t)%9],held:t%59<51};let out=null;
   if(op.kind==='release')u.waitRelease=false;else if(op.kind==='interrupt')u.interrupt();else if(op.kind==='toggle')u.toggle();else if(op.kind==='fit'){out=u.fit(op.limit);++fits;}else{out=u.step(op.dt,op.held);++ticks;if(out)++fires;}
   i.ops.push(op);result.push({out,state:cap(u)});
  }put('trace',i,result);
 }
 // Exact live copy vs original save/reconstruction while a locked unit gets a larger cap.
 for(let n=8;n<=14;n+=2)for(let next=8;next<=14;next+=2){let input={limit:n,next,data:{mode:'fuego',heat:n,lock:1.75,delay:.12}},u=new ScrewUnit(input.data,n);u.fit(next);let live=cap(u),restored=cap(new ScrewUnit(u.save(),next));put('fitSave',input,{live,restored});}
 let text=rows.join('\n')+'\n',gz=zlib.gzipSync(text,{level:9}),sha=x=>crypto.createHash('sha256').update(x).digest('hex');fs.writeFileSync(path.join(D,'vectors.jsonl.gz'),gz);let manifest={authority:'Unmodified original1.6.11 field_combat.ScrewUnit/shotLimit + util; whole source evaluated, other dependencies denied except numeric TILE16 for unused ZONE constant. No ballistics/World/UI/combat scene.',counts,rows:rows.length,ticks,fits,fires,source:{'field_combat.js':sha(fs.readFileSync(file)),'util.js':sha(fs.readFileSync(path.join(B,'util.js')))},files:{'vectors.jsonl.gz':sha(gz)}};fs.writeFileSync(path.join(D,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');console.log(JSON.stringify(manifest));
})().catch(e=>{console.error(e);process.exit(1)});
