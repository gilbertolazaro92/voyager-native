#!/usr/bin/env python3
"""187 native panels: frozen owners, original geometry/reading, actual App regressions."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('classic187-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2200:],p.stderr[-2800:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout

def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000187-classic-panels.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 allowed={'src/pack_ui.hpp','src/field_book_ui.hpp','src/return_ui.hpp','src/build_identity.hpp'}
 for folder in ('src','tests'):
  for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-186',folder],cwd=R,text=True).splitlines():
   if n not in allowed:assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-186:'+n],cwd=R),n
 def mask(s,start,end):
  a=s.index(start);b=s.index(end,a);return s[:a]+'PRESENTATION_ONLY\n'+s[b:]
 def keep(n,s):
  for h in ['startup_console.hpp','classic_return_layout.hpp','journey_local_nav_art178.hpp']:s=s.replace('#include "'+h+'"\n','')
  if n=='src/pack_ui.hpp':return mask(s,'  Canvas render(','\n};')
  if n=='src/field_book_ui.hpp':
   s=mask(s,'  static std::vector<std::string> words(','  void close()')
   return mask(s,'  Canvas render(','  static Box hudRect()')
  return mask(s,'    using U','\n    return out;\n  }')
 for n in allowed-{'src/build_identity.hpp'}:
  old=subprocess.check_output(['git','show','ronda-186:'+n],cwd=R,text=True)
  assert keep(n,old)==keep(n,(R/n).read_text()),'non-render owner/input/action changed: '+n
 for n,h in json.loads((R/'assets/RUNTIME-SHA256.json').read_text()).items():assert sha(R/'assets'/n)==h,n
 original=Path('/home/user/.cache/voyager-original187')
 if not(original/'src/game/return_panel.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 expected={r['path']:r['new_sha256']for r in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 sources=['src/game/'+n+'.js'for n in ('inventory','inv_ui','cabinet_ui','panel_ink','return_panel','return_art')]
 for n in sources:assert sha(original/n)==expected[n],n
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/n)for n in sources},indent=2)+'\n')
 run('original-oracle',['node',R/'tools/classic187-oracle.mjs',original,S/'oracle'],'CLASSIC187_ORIGINAL_ORACLE_PASS rows=84')
 run('cpu-build',['g++',*flags,R/'tests/classic187_tests.cpp','-o',S/'cpu','-lz']);run('cpu',[S/'cpu',S/'oracle'],'CLASSIC187_CPU_PASS')
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 # Literal historical pointer assertions, entry symbol renamed; main's implicit
 # return0 becomes explicit when embedded in this same translation unit.
 src=(R/'tests/pack_pointer_game_tests.cpp').read_text();needle='int main(int argc, char **argv)';assert src.count(needle)==1;src=src.replace(needle,'int pointer187_regression(int argc, char **argv)');needle='<< " bits=" << sizeof(void *) * 8 << " GL_ERRORS=0\\n";';assert src.count(needle)==1;src=src.replace(needle,needle+'\n    return 0;')
 combined=S/'combined.cpp';combined.write_text(src+'\n#define CLASSIC187_COMBINED\n#include "'+str(R/'tests/classic187_sdl_tests.cpp')+'"\n')
 run('app-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),combined,'-o',S/'app',*libs]);r=run('app',['xvfb-run','-a',S/'app',S/'app-cases'],'CLASSIC187_SDL_PASS');assert 'PASS pack pointer App' in r
 src=(R/'tests/classic186_sdl_tests.cpp').read_text();needle='std::string(build::version)=="0.186.0"';assert src.count(needle)==1;src=src.replace(needle,'std::string(build::version)=="0.187.0"');adapter=S/'reg186.cpp';adapter.write_text(src)
 run('reg186-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),adapter,'-o',S/'reg186',*libs]);run('reg186',['xvfb-run','-a',S/'reg186',S/'reg186-cases'],'CLASSIC186_SDL_PASS')
 # BookUI is also consumed by the full Host library and by gear guide wrapping.
 # Run177 literally, without an old owner-baseline checker or identity changes.
 run('reg177-build',['g++',*flags,*sdl,R/'tests/notebooks177_sdl_tests.cpp','-o',S/'reg177',*libs]);run('reg177',['xvfb-run','-a',S/'reg177',S/'reg177-cases'],'NOTEBOOKS177_SDL_PASS')
 assert manifest==inputs();(S/'binaries.json').write_text(json.dumps({n:sha(S/n)for n in ('app','reg186','reg177')},indent=2)+'\n')
 run('diff-check',['git','diff','--check'])
elif mode=='smoke':
 old=base/'classic187-focused';assert json.loads((old/'inputs.json').read_text())==inputs()
 for n,h in json.loads((old/'binaries.json').read_text()).items():assert sha(old/n)==h
 run('smoke',['xvfb-run','-a',old/'app',S/'cases','--smoke'],'CLASSIC187_SMOKE_CASES_PASS')
else:raise ValueError(mode)
print('CLASSIC187_'+mode.upper()+'_PASS')
