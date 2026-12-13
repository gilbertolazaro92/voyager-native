#!/usr/bin/env python3
"""184 visor cover/hints/toasts; original oracle, immutable model and real Host SDL."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('hud184-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(runtime),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1800:],p.stderr[-2800:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000184-original-hud-messages.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 changed={'src/journey_hud.hpp','src/journey_host.hpp','src/journey_room_art.hpp','src/journey_habitat_art.hpp','src/build_identity.hpp'}
 for folder in ('src','tests'):
  for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-183',folder],cwd=R,text=True).splitlines():
   if n not in changed:assert(R/n).read_bytes()==subprocess.check_output(['git','show','ronda-183:'+n],cwd=R),n
 original=Path('/home/user/.cache/voyager-1.7.50-original180/voyager')
 if not(original/'src/game/hud.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 intake=json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text());expected={r['path']:r['new_sha256']for r in intake['files']}
 sources=('hud','environment','environment_ink','assets','panel_ink')
 for n in sources:assert sha(original/('src/game/'+n+'.js'))==expected['src/game/'+n+'.js'],n
 assert "return str.length * 6 * scale - scale;" in (original/'src/game/assets.js').read_text()
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/('src/game/'+n+'.js'))for n in sources},indent=2)+'\n')
 oracle=S/'oracle';run('original-oracle',['node',R/'tools/hud184-oracle.mjs',original,oracle],'HUD184_ORIGINAL_ORACLE_PASS rows=1377')
 run('cpu-build',['g++',*flags,R/'tests/hud184_tests.cpp','-o',S/'cpu','-lz']);run('cpu',[S/'cpu',oracle],'HUD184_CPU_PASS')
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 jobs=[('sdl',R/'tests/hud184_sdl_tests.cpp','HUD184_SDL_PASS')]
 for num,file,marker in [(183,'hud183_sdl_tests.cpp','HUD183_SDL_PASS'),(182,'console182_sdl_tests.cpp','CONSOLE182_SDL_PASS')]:
  v=(R/'tests'/file).read_text();needle='std::string(build::version)=="0.'+str(num)+'.0"';assert v.count(needle)==1
  adapter=S/('regression'+str(num)+'.cpp');adapter.write_text(v.replace(needle,'std::string(build::version)=="0.184.0"'));jobs.append(('regression'+str(num),adapter,marker))
 for name,src,marker in jobs:
  run(name+'-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),src,'-o',S/name,*libs]);run(name,['xvfb-run','-a',S/name,S/(name+'-cases')],marker)
 assert manifest==inputs();(S/'binaries.json').write_text(json.dumps({n:sha(S/n)for n in ('sdl','regression183','regression182')}));print('HUD184_FOCUSED_PASS')
elif mode=='smoke':
 old=base/'hud184-focused';assert json.loads((old/'inputs.json').read_text())==inputs()
 for n,h in json.loads((old/'binaries.json').read_text()).items():assert sha(old/n)==h
 run('smoke',['xvfb-run','-a',old/'sdl',S/'cases','--smoke'],'HUD184_SMOKE_CASES_PASS');print('HUD184_SMOKE_PASS')
else:raise ValueError(mode)
