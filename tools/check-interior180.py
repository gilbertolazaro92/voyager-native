#!/usr/bin/env python3
"""180 interior panels, original oracle, immutable mechanics and real Host SDL."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('interior180-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(runtime),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1800:],p.stderr[-2800:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000180-original-interior-panels.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 # Presentation only; all previous owners, input dispatch and historical tests stay literal179.
 for folder in ('src','tests'):
  changed={'src/journey_panel.hpp','src/journey_host.hpp','src/build_identity.hpp','tests/name167_tests.cpp'}
  tracked=subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-179',folder],cwd=R,text=True).splitlines()
  for n in tracked:
   if n not in changed:assert(R/n).read_bytes()==subprocess.check_output(['git','show','ronda-179:'+n],cwd=R),n
 n='tests/name167_tests.cpp';v=(R/n).read_text();assert v.count('#ifndef VY167_NO_MAIN\n')==1
 assert v.replace('#ifndef VY167_NO_MAIN\n','').removesuffix('\n#endif\n')==subprocess.check_output(['git','show','ronda-179:'+n],cwd=R,text=True),n
 original=Path('/home/user/.cache/voyager-1.7.50-original180/voyager')
 if not(original/'src/game/supply_ui.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 intake=json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text());expected={r['path']:r['new_sha256']for r in intake['files']}
 for n in tuple('src/game/'+n+'.js' for n in ('supply_ui','vestige_panel','guardian_gate','watch_art','panel_ink','yard_hull')):
  assert sha(original/n)==expected[n],n
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/n)for n in tuple('src/game/'+n+'.js' for n in ('supply_ui','vestige_panel','guardian_gate','watch_art','panel_ink','yard_hull'))},indent=2)+'\n')
 oracle=S/'oracle';run('original-oracle',['node',R/'tools/interior180-oracle.mjs',original,oracle],'INTERIOR180_ORIGINAL_ORACLE_PASS')
 assert (oracle/'journey_interior_art180.hpp').read_bytes()==(R/'src/journey_interior_art180.hpp').read_bytes()
 run('cpu-build',['g++',*flags,R/'tests/interior180_tests.cpp','-o',S/'cpu','-lz'])
 run('cpu',[S/'cpu',oracle,S/'cpu-cases'],'INTERIOR180_CPU_PASS')
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 jobs=[('sdl',R/'tests/interior180_sdl_tests.cpp','INTERIOR180_SDL_PASS'),('regression177',R/'tests/notebooks177_sdl_tests.cpp','NOTEBOOKS177_SDL_PASS'),('regression176',R/'tests/pause176_sdl_tests.cpp','PAUSE176_SDL_PASS')]
 # 179 has a hardcoded round identity. Adapt ONLY expected identity in scratch;
 # its behavior assertions and repository source remain unchanged.
 old=R/'tests/navigation179_sdl_tests.cpp';v=old.read_text();needle='std::string(build::version)=="0.179.0"';assert v.count(needle)==1
 adapter=S/'regression179.cpp';adapter.write_text(v.replace(needle,'std::string(build::version)=="0.180.0"'))
 jobs.insert(1,('regression179',adapter,'NAVIGATION179_SDL_PASS'))
 for name,src,marker in jobs:
  run(name+'-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),src,'-o',S/name,*libs]);run(name,['xvfb-run','-a',S/name,S/(name+'-cases')],marker)
 assert manifest==inputs();(S/'binaries.json').write_text(json.dumps({n:sha(S/n)for n in ('sdl','regression179','regression177','regression176')}));print('INTERIOR180_FOCUSED_PASS')
elif mode=='smoke':
 old=base/'interior180-focused';assert json.loads((old/'inputs.json').read_text())==inputs();bins=json.loads((old/'binaries.json').read_text())
 for n,h in bins.items():assert sha(old/n)==h
 run('smoke',['xvfb-run','-a',old/'sdl',S/'cases','--smoke'],'INTERIOR180_SMOKE_CASES_PASS');print('INTERIOR180_SMOKE_PASS')
else:raise ValueError(mode)
