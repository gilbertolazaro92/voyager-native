#!/usr/bin/env python3
"""178 original orbital and LR01 local navigation, immutable semantics and real Host SDL."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('localnav178-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(runtime),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1800:],p.stderr[-2800:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000178-original-local-nav.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 # Presentation only: owners, formats, command dispatch and Atlas literal177.
 for n in ('src/main.cpp','src/state.hpp','src/frontend.hpp','src/journey.hpp','src/journey_controller.hpp','src/journey_slots.hpp','src/record_copy.hpp','src/save_exchange.hpp','src/journey_text.hpp','src/journey_scene.hpp','src/journey_atlas.hpp','src/journey_recovery_book.hpp','src/journey_recovery_index.hpp','src/journey_book.hpp','src/journey_gear_book.hpp','src/field_book_ui.hpp','src/field_book_data.hpp','tests/recovery156_tests.cpp','tests/recovery156_sdl_tests.cpp','tests/orbit149_tests.cpp','tests/orbit149_sdl_tests.cpp','tests/notebooks177_sdl_tests.cpp','tests/pause176_sdl_tests.cpp'):
  assert(R/n).read_bytes()==subprocess.check_output(['git','show','ronda-177:'+n],cwd=R),n
 assert 'navText.draw(JourneyVisual::codepoints(s),x,y,{x,y,w+1,11}' in (R/'src/journey_host.hpp').read_text(),'lastglyph/accent-safe host clip'
 original=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
 if not(original/'src/game/starmap_ui.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 intake=json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text());expected={r['path']:r['new_sha256']for r in intake['files']}
 for n in ('src/game/starmap_ui.js','src/game/atlas_chart.js','src/game/return_panel.js','src/game/return_art.js','src/game/panel_ink.js'):
  assert sha(original/n)==expected[n],n
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/n)for n in ('src/game/starmap_ui.js','src/game/atlas_chart.js','src/game/return_panel.js','src/game/return_art.js','src/game/panel_ink.js')},indent=2)+'\n')
 oracle=S/'oracle';run('original-oracle',['node',R/'tools/localnav178-oracle.mjs',original,oracle],'LOCALNAV178_ORIGINAL_ORACLE_PASS')
 run('cpu-build',['g++',*flags,R/'tests/localnav178_tests.cpp','-o',S/'cpu','-lz'])
 run('cpu',[S/'cpu',oracle,S/'cpu-cases'],'LOCALNAV178_CPU_PASS')
 assert (oracle/'journey_local_nav_art178.hpp').read_bytes()==(R/'src/journey_local_nav_art178.hpp').read_bytes(),'original key primitive asset exact'
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 for name,src,marker in [('sdl','localnav178_sdl_tests.cpp','LOCALNAV178_SDL_PASS'),('regression177','notebooks177_sdl_tests.cpp','NOTEBOOKS177_SDL_PASS'),('regression176','pause176_sdl_tests.cpp','PAUSE176_SDL_PASS')]:
  run(name+'-build',['g++',*flags,*sdl,R/'tests'/src,'-o',S/name,*libs]);run(name,['xvfb-run','-a',S/name,S/(name+'-cases')],marker)
 assert manifest==inputs();(S/'binaries.json').write_text(json.dumps({n:sha(S/n)for n in ('sdl','regression176')}));print('LOCALNAV178_FOCUSED_PASS')
elif mode=='smoke':
 old=base/'localnav178-focused';assert json.loads((old/'inputs.json').read_text())==inputs();bins=json.loads((old/'binaries.json').read_text())
 for n,h in bins.items():assert sha(old/n)==h
 run('smoke',['xvfb-run','-a',old/'sdl',S/'cases','--smoke'],'LOCALNAV178_SMOKE_CASES_PASS');print('LOCALNAV178_SMOKE_PASS')
else:raise ValueError(mode)
