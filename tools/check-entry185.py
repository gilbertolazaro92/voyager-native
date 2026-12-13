#!/usr/bin/env python3
"""185 entry render/hit geometry only; actual App + full owner regressions, no deliverable ELF."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib,shutil
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('entry185-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(runtime),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None,cwd=R):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2200:],p.stderr[-2800:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout

def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000185-entry-interface.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 allowed={'src/frontend.hpp','src/settings_ui.hpp','src/build_identity.hpp'}
 old=lambda n:subprocess.check_output(['git','show','ronda-184:'+n],cwd=R).decode()
 for folder in ('src','tests'):
  for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-184',folder],cwd=R,text=True).splitlines():
   if n not in allowed:assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-184:'+n],cwd=R),n
 # Freeze ALL Frontend action/event/IO/teardown bodies, not merely the save owner.
 def mask(s,start,end):
  a=s.index(start);b=s.index(end,a);return s[:a]+'PRESENTATION_ONLY\n'+s[b:]
 def front(s):
  s=s.replace('#include "startup_console.hpp"\n','')
  s=mask(s,'  Box rect(int i) const {','  template <class App> bool event(')
  return mask(s,'  Canvas title(bool frozen = false) {','  void drawCanvas(')
 assert front(old('src/frontend.hpp'))==front((R/'src/frontend.hpp').read_text()),'Frontend ownership/input/IO changed'
 def settings(s):
  s=s.replace('#include "build_identity.hpp"\n','').replace('#include "startup_console.hpp"\n','')
  # Only introductory rendering comment and button/render bodies differ.
  s=s[s.index('enum class SettingsPage'):]
  return mask(s,'  void button(Canvas &c,','  void slider(Canvas &c,')
 assert settings(old('src/settings_ui.hpp'))==settings((R/'src/settings_ui.hpp').read_text()),'Settings controls/values changed'
 for n,h in json.loads((R/'assets/RUNTIME-SHA256.json').read_text()).items():assert sha(R/'assets'/n)==h,n
 original=Path('/home/user/.cache/voyager-1.7.50-original180/voyager')
 if not(original/'src/game/flight_console.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 intake=json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text());expected={r['path']:r['new_sha256']for r in intake['files']}
 sources=['src/game/'+n+'.js'for n in ('flight_console','panel_ink','equipment_ink','assets')]+['src/core/'+n+'.js'for n in ('mixer','effects','foley_bank')]
 for n in sources:assert sha(original/n)==expected[n],n
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/n)for n in sources},indent=2)+'\n')
 oracle=S/'oracle';run('original-oracle',['node','--experimental-vm-modules','--no-warnings',R/'tools/entry185-oracle.mjs',original,oracle],'ENTRY185_ORIGINAL_ORACLE_PASS rows=1599')
 run('cpu-build',['g++',*flags,R/'tests/entry185_tests.cpp','-o',S/'cpu','-lz']);run('cpu',[S/'cpu',oracle],'ENTRY185_CPU_PASS')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 # Historical settings source and assertions unchanged. Original167 goldens are
 # absent: fresh verified1750 vectors are explicitly supplied in isolated scratch.
 cwd=S/'settings-vectors1750';(cwd/'reference').mkdir(parents=True)
 for n in ('settings-golden.txt','wind-golden.f32'):shutil.copy2(oracle/n,cwd/'reference'/n)
 run('settings-build',['g++',*flags,*sdl,R/'tests/settings_tests.cpp','-o',S/'settings',*libs]);run('settings',[S/'settings'],'settings/audio/view checks',cwd)
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 # Compile 119's unchanged assertions and physical route in the same TU. Only
 # rename its entry symbol; saves, comparisons, checks and source remain literal.
 src=(R/'tests/title119_app_tests.cpp').read_text();needle='int main(int argc,char**argv)';assert src.count(needle)==1
 combined=S/'combined.cpp';combined.write_text(src.replace(needle,'int entry119_regression(int argc,char**argv)')+'\n#define ENTRY185_COMBINED\n#include "'+str(R/'tests/entry185_sdl_tests.cpp')+'"\n')
 run('app-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),combined,'-o',S/'app',*libs]);result=run('app',['xvfb-run','-a',S/'app',S/'app-cases'],'ENTRY185_SDL_PASS');assert 'TITLE119_APP_PASS' in result
 src=(R/'tests/hud184_sdl_tests.cpp').read_text();needle='std::string(build::version)=="0.184.0"';assert src.count(needle)==1
 adapter=S/'regression184.cpp';adapter.write_text(src.replace(needle,'std::string(build::version)=="0.185.0"'))
 run('hud184-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),adapter,'-o',S/'hud184',*libs]);run('hud184',['xvfb-run','-a',S/'hud184',S/'hud184-cases'],'HUD184_SDL_PASS')
 assert manifest==inputs();(S/'binaries.json').write_text(json.dumps({n:sha(S/n)for n in ('app','hud184')}));print('ENTRY185_FOCUSED_PASS')
elif mode=='smoke':
 old=base/'entry185-focused';assert json.loads((old/'inputs.json').read_text())==inputs()
 for n,h in json.loads((old/'binaries.json').read_text()).items():assert sha(old/n)==h
 run('smoke',['xvfb-run','-a',old/'app',S/'cases','--smoke'],'ENTRY185_SMOKE_CASES_PASS');print('ENTRY185_SMOKE_PASS')
else:raise ValueError(mode)
