#!/usr/bin/env python3
"""Original ORBE1750 geometry + read-only projection and integrated GL/input173."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('trade173-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(runtime),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1800:],p.stderr[-2800:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000173-original-trade.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 for n in ('src/main.cpp','src/state.hpp','src/frontend.hpp','src/journey.hpp','src/journey_controller.hpp','src/inventory.hpp','src/inventory_data.hpp','src/ground_surface_view.hpp','src/surface_flight_owner.hpp','src/return_flight.hpp','src/journey_text.hpp','src/journey_hud.hpp','src/pack_ui.hpp','src/journey_pack.hpp','src/journey_pack_layout.hpp','src/yard_economy.hpp','src/yard_session.hpp'):
  assert(R/n).read_bytes()==subprocess.check_output(['git','show','ronda-172:'+n],cwd=R),n
 old=subprocess.check_output(['git','show','ronda-172:tests/pack172_sdl_tests.cpp'],cwd=R,text=True)
 assert(R/'tests/pack172_sdl_tests.cpp').read_text().replace('#ifndef VY172_SDL_ENTRY\n#define VY172_SDL_ENTRY main\n#endif\nint VY172_SDL_ENTRY(', 'int main(')==old
 original=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
 if not (original/'src/game/supply_ui.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 # Every source used by the oracle must still match the verified complete intake.
 intake=json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())
 expected={r['path']:r['new_sha256']for r in intake['files']}
 files=['supply_ui.js','port_counter.js','orbe_metals.js','exchange_panel.js','supply_logic.js']
 for n in files:assert sha(original/'src/game'/n)==expected['src/game/'+n],n
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/'src/game'/n)for n in files},indent=2)+'\n')
 js=S/'oracle.mjs';js.write_text('import fs from "node:fs";import vm from "node:vm";const dir='+json.dumps(str(original/'src/game'))+';const dest='+json.dumps(str(S))+';\n'+'''
// Full original render functions; explicit presentation dependencies are stubbed.
// No native rectangles/quotes seed this independent geometry oracle.
let cost=fs.readFileSync(dir+'/supply_logic.js','utf8').match(/export const EXCHANGE_COST = Object.freeze\\((\\{[^;]+?\\})\\);/)[1];
const costs=vm.runInNewContext('('+cost+')');let geometry=[];
for(const [kind,file,fn] of [['shop','supply_ui','supplyPanel'],['recycle','exchange_panel','exchangePanel'],['orbeOre','port_counter','lotPanel'],['orbeMetals','orbe_metals','metalCounterPanel']]){
 let ctx={EXCHANGE_COST:costs,EXCHANGE_ITEMS:[],drawText(){},textWidth(s){return String(s).length*6-1;},block(){},plate(c,r){if(!geometry.some(k=>k.startsWith(kind+'/panel ')))geometry.push(kind+'/panel '+[r.x,r.y,r.w,r.h].join(' '));},sign(){},shorten(s){return s;},itemIcon(){return null;},caseArt(){},shopQuote(){return {avail:50,why:''};},KIT_PRICE:20,atOrbe(){return true;},spendable(){return 12;},exchangeQuote(inv,id){return {free:12,lots:12,cost:costs[id],remainder:0};},ITEMS:Object.fromEntries([...Object.keys(costs),'copper','iron'].map(id=>[id,{es:id}])),};
 let code=fs.readFileSync(dir+'/'+file+'.js','utf8').replace(/^import[\\s\\S]*?;/gm,'').replace(/export /g,'');vm.createContext(ctx);vm.runInContext(code+';globalThis.render='+fn+';',ctx);
 let d={kind,rects:[],row:0,item:'copper'},s={supplyModal:d,yard:{saleTime:0},workshop:{credits:40},inventario:{count(){return 12;},room(){return 64;}},game:{i18n:{language:'es',t(k){return k;}}}};
 const button=(c,list,key,x,y,w,h)=>list.push({key,x,y,w,h});ctx.render({drawImage(){}},480,270,s,d,button);
 let rects=kind==='shop'?s.supplyModal.rects:d.rects;
 // supplyPanel owns the shared original button implementation.
 for(const r of rects)geometry.push(kind+'/'+r.key+' '+[r.x,r.y,r.w,r.h].join(' '));
}
fs.writeFileSync(dest+'/geometry.tsv',geometry.join('\\n')+'\\n');console.log('TRADE173_ORIGINAL_ORACLE_PASS rows='+geometry.length+' materials='+Object.keys(costs).length);
''')
 run('original-oracle',['node',js],'TRADE173_ORIGINAL_ORACLE_PASS')
 run('cpu-build',['g++',*flags,R/'tests/trade173_tests.cpp','-o',S/'cpu','-lz'])
 run('cpu',[S/'cpu',S/'geometry.tsv',S/'cpu-cases'],'TRADE173_CPU_PASS')
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 run('sdl-build',['g++',*flags,*sdl,R/'tests/trade173_sdl_tests.cpp','-o',S/'sdl',*libs])
 run('sdl',['xvfb-run','-a',S/'sdl',S/'cases'],'TRADE173_SDL_PASS')
 assert manifest==inputs();(S/'binary.sha256').write_text(sha(S/'sdl'));print('TRADE173_FOCUSED_PASS')
elif mode=='smoke':
 old=base/'trade173-focused';assert json.loads((old/'inputs.json').read_text())==inputs();assert sha(old/'sdl')==(old/'binary.sha256').read_text()
 run('smoke',['xvfb-run','-a',old/'sdl',S/'cases','--smoke'],'TRADE173_SMOKE_CASES_PASS');print('TRADE173_SMOKE_PASS')
else:raise ValueError(mode)
