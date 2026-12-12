#!/usr/bin/env python3
"""172 read-only inventory composition: original geometry/icons, SDL and joint save/load."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('pack172-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(runtime),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1500:],p.stderr[-2500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000172-original-inventory.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 for n in ('src/main.cpp','src/state.hpp','src/frontend.hpp','src/journey.hpp','src/journey_controller.hpp','src/inventory.hpp','src/inventory_data.hpp','src/ground_surface_view.hpp','src/surface_flight_owner.hpp','src/return_flight.hpp','src/journey_text.hpp','src/journey_hud.hpp','src/pack_ui.hpp'):
  assert(R/n).read_bytes()==subprocess.check_output(['git','show','ronda-171:'+n],cwd=R),n
 original_test=subprocess.check_output(['git','show','ronda-171:tests/hud171_sdl_tests.cpp'],cwd=R,text=True)
 assert(R/'tests/hud171_sdl_tests.cpp').read_text().replace('#ifndef VY171_SDL_ENTRY\n#define VY171_SDL_ENTRY main\n#endif\nint VY171_SDL_ENTRY(', 'int main(')==original_test
 original=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
 if not (original/'src/game/inv_ui.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 for n,h in {'inv_ui':'9529f96ef63f8e425561a74369ff26598644abef84229479c13895bff0b66a77','pack_icons':'f7ca5c50e354e533a300fd94a5871112cc5155949cf9a2c59765150e8959dabe','assets':'e7bf594ba6a772dc5edf03f6398f59a63af869a19a43ce2568124a652e6cfcc8'}.items():assert sha(original/('src/game/'+n+'.js'))==h,n
 js=S/'oracle.mjs';js.write_text('import fs from "node:fs";import vm from "node:vm";import {itemIcon} from '+json.dumps((original/'src/game/pack_icons.js').as_uri())+';\nconst source='+json.dumps(str(original/'src/game/inv_ui.js'))+';const dest='+json.dumps(str(S))+';\n'+'''
// Full unmodified renderInventory body; explicit presentation-only imports are
// stubbed, not game mechanics. No native output seeds this independent oracle.
let code=fs.readFileSync(source,'utf8').replace(/^import .*$/gm,'').replace(/export function /g,'function ');
let ctx={drawText(){},textWidth(s){return s.length?s.length*6-1:0;},ITEMS:{},STACK:64,packInventory(s){return s.inventory;},packActions(){return ['send','fav','match','install'];},packAmount(){return 1;},canPackAction(){return true;},reserveReading(){return {};},cargoLink(){return {kind:'near',deposit:true,withdraw:true,distance:1};},RELAY_TILES:10,itemIcon(){return null;}};
vm.createContext(ctx);vm.runInContext(code+';globalThis.render=renderInventory;',ctx);let geometry=[];
for(let mode=0;mode<3;mode++){
 let hold=mode>0,page=mode===2?1:0;
 let s={pack:{bank:hold?'ship':'eva',page,area:'grid',action:0},inventory:{slots:Array(hold?32:16).fill(null),usados(){return 0;}},game:{i18n:{language:'es',t(){return 'EQUIPO';}},controls:{usingPad:false,sampler:{mode:'keys'}}},packPointer:{hold:null},invIndex:page*16,time:0};
 let c={fillStyle:'',fillRect(){},drawImage(){}},ui=ctx.render(c,480,270,s);
 geometry.push(mode+'/panel '+[ui.panel.x,ui.panel.y,ui.panel.w,ui.panel.h].join(' '));
 for(let r of ui.targets)if(r.key.startsWith('slot:')||['close','tab:eva','tab:ship','page','q:all','q:half','q:one','send','fav','match','install'].includes(r.key))geometry.push(mode+'/'+r.key+' '+[r.x,r.y,r.w,r.h].join(' '));
}
fs.writeFileSync(dest+'/geometry.tsv',geometry.join('\\n')+'\\n');
// Execute original itemIcon with a minimal pixel canvas, retaining its actual
// pattern, palette, offset and bounds. No original module is edited.
globalThis.document={createElement(){let a={width:0,height:0,pixels:Array(144).fill(0)};a.getContext=()=>({fillStyle:'',fillRect(x,y,w,h){for(let j=y;j<y+h;j++)for(let i=x;i<x+w;i++)if(i>=0&&i<a.width&&j>=0&&j<a.height)a.pixels[j*a.width+i]=parseInt(this.fillStyle.slice(1)+'ff',16);}});return a;}};
let ids=['shrikeModule','reactorCore','termoxita','scrap','iolite','habkit','dirt','stone','wood','fiber','crystal','seeds','copper','iron','gold','alloy','fuel','bio','vesperita'];
fs.writeFileSync(dest+'/icons.tsv',ids.map(id=>id+' '+itemIcon(id).pixels.join(' ')).join('\\n')+'\\n');
console.log('PACK172_ORIGINAL_ORACLE_PASS rows='+geometry.length+' icons='+ids.length);
''')
 run('original-oracle',['node','--experimental-default-type=module',js],'PACK172_ORIGINAL_ORACLE_PASS')
 run('cpu-build',['g++',*flags,R/'tests/pack172_tests.cpp','-o',S/'cpu'])
 run('cpu',[S/'cpu',S/'geometry.tsv',S/'icons.tsv'],'PACK172_CPU_PASS')
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 run('sdl-build',['g++',*flags,*sdl,R/'tests/pack172_sdl_tests.cpp','-o',S/'sdl',*libs])
 run('sdl',['xvfb-run','-a',S/'sdl',S/'cases'],'PACK172_SDL_PASS')
 assert manifest==inputs();(S/'binary.sha256').write_text(sha(S/'sdl'))
 print('PACK172_FOCUSED_PASS')
elif mode=='smoke':
 old=base/'pack172-focused';assert json.loads((old/'inputs.json').read_text())==inputs();assert sha(old/'sdl')==(old/'binary.sha256').read_text()
 run('smoke',['xvfb-run','-a',old/'sdl',S/'cases','--smoke'],'PACK172_SMOKE_CASES_PASS')
 print('PACK172_SMOKE_PASS')
else:raise ValueError(mode)
