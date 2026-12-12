#!/usr/bin/env python3
"""174 original1750 geometry/art + advisory projection + real Host/GL regression."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('bench174-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(runtime),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1800:],p.stderr[-2800:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000174-original-engineering.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 for n in ('src/main.cpp','src/state.hpp','src/frontend.hpp','src/journey.hpp','src/journey_controller.hpp','src/inventory.hpp','src/inventory_data.hpp','src/ground_surface_view.hpp','src/surface_flight_owner.hpp','src/return_flight.hpp','src/journey_text.hpp','src/journey_hud.hpp','src/pack_ui.hpp','src/journey_pack.hpp','src/journey_pack_layout.hpp','src/journey_trade.hpp','src/journey_trade_layout.hpp','src/yard_economy.hpp','src/yard_session.hpp','src/workshop.hpp','src/reactor.hpp','src/journey_engineering_panel.hpp','src/journey_service_art.hpp'):
  assert(R/n).read_bytes()==subprocess.check_output(['git','show','ronda-173:'+n],cwd=R),n
 old=subprocess.check_output(['git','show','ronda-173:tests/trade173_sdl_tests.cpp'],cwd=R,text=True)
 assert(R/'tests/trade173_sdl_tests.cpp').read_text().replace('#ifndef VY173_SDL_ENTRY\n#define VY173_SDL_ENTRY main\n#endif\nint VY173_SDL_ENTRY(', 'int main(')==old
 original=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
 if not(original/'src/game/workshop_panel.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 intake=json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text());expected={r['path']:r['new_sha256']for r in intake['files']}
 # Includes transitive imports (model/economics/art); verified original intake, not native seeds.
 for n,h in expected.items():
  p=original/n
  if p.is_file():assert sha(p)==h,n
 files=['workshop_panel.js','gear_panel.js','reactor_art.js','mill_art.js','upgrade_art.js','alcaudon_panel.js','eva_upgrades.js','env_gear.js','eva_model.js','assets.js','texts.js']
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/'src/game'/n)for n in files},indent=2)+'\n')
 oracle=S/'oracle';run('original-oracle',['node','--experimental-default-type=module',R/'tools/bench174-oracle.mjs',original/'src/game',oracle],'BENCH174_ORIGINAL_ORACLE_PASS')
 assert(oracle/'journey_bench_art174.hpp').read_bytes()==(R/'src/journey_bench_art174.hpp').read_bytes()
 run('cpu-build',['g++',*flags,R/'tests/bench174_tests.cpp','-o',S/'cpu','-lz'])
 run('cpu',[S/'cpu',oracle/'geometry.tsv',oracle/'sprites.tsv',S/'cpu-cases'],'BENCH174_CPU_PASS')
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 run('sdl-build',['g++',*flags,*sdl,R/'tests/bench174_sdl_tests.cpp','-o',S/'sdl',*libs])
 run('sdl',['xvfb-run','-a',S/'sdl',S/'cases'],'BENCH174_SDL_PASS')
 assert manifest==inputs();(S/'binary.sha256').write_text(sha(S/'sdl'));print('BENCH174_FOCUSED_PASS')
elif mode=='smoke':
 old=base/'bench174-focused';assert json.loads((old/'inputs.json').read_text())==inputs();assert sha(old/'sdl')==(old/'binary.sha256').read_text()
 run('smoke',['xvfb-run','-a',old/'sdl',S/'cases','--smoke'],'BENCH174_SMOKE_CASES_PASS');print('BENCH174_SMOKE_PASS')
else:raise ValueError(mode)
