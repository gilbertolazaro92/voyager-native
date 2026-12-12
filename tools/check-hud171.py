#!/usr/bin/env python3
"""171 focused presentation QA, original1750 ink oracle, real SDL and save/load smoke."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib,re
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('hud171-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(runtime),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1800:],p.stderr[-2500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000171-original-hud.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 for n in ('src/main.cpp','src/state.hpp','src/frontend.hpp','src/journey.hpp','src/journey_controller.hpp','src/ground_surface_view.hpp','src/surface_flight_owner.hpp','src/return_flight.hpp','src/journey_text.hpp'):
  assert(R/n).read_bytes()==subprocess.check_output(['git','show','ronda-170:'+n],cwd=R),n
 assert(R/'tests/name167_sdl_tests.cpp').read_bytes()==subprocess.check_output(['git','show','ronda-170:tests/name167_sdl_tests.cpp'],cwd=R)
 original=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
 if not (original/'src/game/panel_ink.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 hashes={'panel_ink':'e6d1463fcb069d847a4e08044d2d13e4a9148d99539c6a689c0550cd747474ee','equipment_ink':'09399cf415a98e3cf4705ab5eed9dd2dd028eae6dc0285934f35ac3809b308ee','assets':'e7bf594ba6a772dc5edf03f6398f59a63af869a19a43ce2568124a652e6cfcc8','hud':'cd64d643f825975e76011d6211a6b4cd7ac185c7c22539a3c166edd46ac38602'}
 for n,h in hashes.items():assert sha(original/('src/game/'+n+'.js'))==h,n
 source=(original/'src/game/panel_ink.js').read_text();target=(R/'src/journey_ink.hpp').read_text()
 for icon in ('location','heart','shield','jet','ship','gas','bag','menu','sound'):
  rows=json.loads(re.search(r'\b'+icon+r': (\[[^\n]+\])',source)[1]);bits=''.join('1'if c=='+'else'0'for row in rows for c in row)
  assert 'if(id=="'+icon+'")bits="'+bits+'";' in target,icon

 js=S/'oracle.mjs';js.write_text('import {cut,plate,gauge,actionKey,U} from '+json.dumps((original/'src/game/panel_ink.js').as_uri())+''';
for(let op=0;op<4;op++)for(let n=0;n<9;n++){
 let a=[],c={fillStyle:'',fillRect(x,y,w,h){a.push([x,y,w,h,parseInt(this.fillStyle.slice(1)+'ff',16)])}};
 if(op===0)cut(c,3,4,20+n,12+n,U.mint,n%4);
 if(op===1)plate(c,{x:3,y:4,w:20+n,h:12+n});
 if(op===2)gauge(c,3,4,20+n,(n-1)/6,U.mint,5);
 if(op===3){actionKey(c,{x:3,y:4,w:60+n,h:20+n},{name:''},!!(n%2));a=a.slice(0,n%2?14:12);}
 console.log(a.length+' '+a.flat().join(' '));
}
''')
 oracle=run('original-ink',['node','--experimental-default-type=module',js]);(S/'ink.tsv').write_text(oracle)
 run('cpu-build',['g++',*flags,R/'tests/hud171_tests.cpp','-o',S/'cpu'])
 run('cpu',[S/'cpu',S/'ink.tsv'],'HUD171_CPU_PASS')
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 run('sdl-build',['g++',*flags,*sdl,R/'tests/hud171_sdl_tests.cpp','-o',S/'sdl',*libs])
 run('sdl',['xvfb-run','-a',S/'sdl',S/'cases'],'HUD171_SDL_PASS')
 assert manifest==inputs();(S/'binary.sha256').write_text(sha(S/'sdl'))
 print('HUD171_FOCUSED_PASS')
elif mode=='smoke':
 old=base/'hud171-focused';assert json.loads((old/'inputs.json').read_text())==inputs();assert sha(old/'sdl')==(old/'binary.sha256').read_text()
 run('smoke',['xvfb-run','-a',old/'sdl',S/'cases','--smoke'],'HUD171_SMOKE_CASES_PASS')
 print('HUD171_SMOKE_PASS')
else:raise ValueError(mode)
