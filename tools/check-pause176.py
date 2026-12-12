#!/usr/bin/env python3
"""176 original pause/recovery/close: original JS, CPU, Host/SDL and literal175/174."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('pause176-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(runtime),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1800:],p.stderr[-2800:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000176-original-pause.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 # Owners/archive/slot operations and historical assertions are literal175.
 for n in ('tests/hud171_sdl_tests.cpp','tests/pack172_sdl_tests.cpp','tests/desk175_sdl_tests.cpp','src/main.cpp','src/state.hpp','src/frontend.hpp','src/journey.hpp','src/journey_controller.hpp','src/journey_slots.hpp','src/record_copy.hpp','src/save_exchange.hpp','src/journey_text.hpp','src/journey_bench.hpp','tests/bench174_sdl_tests.cpp','tests/trade173_sdl_tests.cpp','tests/fresh117_sdl_tests.cpp'):
  assert(R/n).read_bytes()==subprocess.check_output(['git','show','ronda-175:'+n],cwd=R),n
 # The transactional actions and close policy are retained byte-for-byte.
 def historical(n):return subprocess.check_output(['git','show','ronda-175:'+n],cwd=R).decode()
 host=(R/'src/journey_host.hpp').read_text();old=historical('src/journey_host.hpp')
 for start,end in [(' void finishClose(', '\npublic:'),(' void requestQuit(){','\n void event(')]:
  assert host[host.index(start):host.index(end,host.index(start))]==old[old.index(start):old.index(end,old.index(start))],start
 scene=(R/'src/journey_scene.hpp').read_text();old=historical('src/journey_scene.hpp');start=scene.index('  if(view.pauseSheet()){');end=scene.index('  if(view.tradeOpen||view.bench.open()){',start)
 assert scene[:start]+scene[end:]==old,'only pause input routing is new, all commands unchanged'
 original=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
 if not(original/'src/game/hud.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 intake=json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text());expected={r['path']:r['new_sha256']for r in intake['files']}
 for n in ('src/game/hud.js','src/game/slots_ui.js','src/game/panel_ink.js','src/game/equipment_ink.js'):
  assert sha(original/n)==expected[n],n
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/n)for n in ('src/game/hud.js','src/game/slots_ui.js','src/game/panel_ink.js','src/game/equipment_ink.js')},indent=2)+'\n')
 oracle=S/'oracle';run('original-oracle',['node',R/'tools/pause176-oracle.mjs',original,oracle],'PAUSE176_ORIGINAL_ORACLE_PASS')
 run('cpu-build',['g++',*flags,R/'tests/pause176_tests.cpp','-o',S/'cpu','-lz'])
 run('cpu',[S/'cpu',oracle],'PAUSE176_CPU_PASS')
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 for name,src,marker in [('sdl','pause176_sdl_tests.cpp','PAUSE176_SDL_PASS'),('regression175','desk175_sdl_tests.cpp','DESK175_SDL_PASS'),('regression174','bench174_sdl_tests.cpp','BENCH174_SDL_PASS')]:
  run(name+'-build',['g++',*flags,*sdl,R/'tests'/src,'-o',S/name,*libs]);run(name,['xvfb-run','-a',S/name,S/(name+'-cases')],marker)
 assert manifest==inputs();(S/'binaries.json').write_text(json.dumps({n:sha(S/n)for n in ('sdl','regression174')}));print('PAUSE176_FOCUSED_PASS')
elif mode=='smoke':
 old=base/'pause176-focused';assert json.loads((old/'inputs.json').read_text())==inputs();bins=json.loads((old/'binaries.json').read_text())
 for n,h in bins.items():assert sha(old/n)==h
 run('smoke',['xvfb-run','-a',old/'sdl',S/'cases','--smoke'],'PAUSE176_SMOKE_CASES_PASS');print('PAUSE176_SMOKE_PASS')
else:raise ValueError(mode)
