#!/usr/bin/env python3
"""188 presentation-only secondary forms; frozen handlers and actual isolated IO."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('secondary188-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None,cwd=R):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1700:],p.stderr[-2800:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout

def inputs():return {str(p.relative_to(R)):sha(p) for folder in ('src','tests') for p in(R/folder).glob('*') if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000188-secondary-interface.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 allowed={'src/frontend.hpp','src/slots_ui.hpp','src/transfer_ui.hpp','src/startup_console.hpp','src/build_identity.hpp'}
 for folder in ('src','tests'):
  for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-187',folder],cwd=R,text=True).splitlines():
   if n not in allowed:assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-187:'+n],cwd=R),n
 old=lambda n:subprocess.check_output(['git','show','ronda-187:'+n],cwd=R,text=True)
 def mask(s,start,end):
  a=s.index(start);b=s.index(end,a);return s[:a]+'PRESENTATION_ONLY\n'+s[b:]
 def front(s):
  s=s.replace('#include "secondary_ui.hpp"\n','');s=mask(s,'  Box rect(int i) const {','  template <class App> bool event(');return mask(s,'  Canvas title(bool frozen = false) {','  void drawCanvas(')
 assert front(old('src/frontend.hpp'))==front((R/'src/frontend.hpp').read_text()),'Frontend actions/event/IO changed'
 n='src/transfer_ui.hpp';a=old(n);b=(R/n).read_text().replace('#include "startup_console.hpp"\n','');b=b.replace('  // Fixed reading areas; keep full error/path in the form model.\n','');assert a[:a.index('  void notice(')]==b[:b.index('  void notice(')],'Transfer path edits/targets changed'
 n='src/startup_console.hpp';b=(R/n).read_text();b=b.replace('  if(id=="resume")bits="1100000111100011111101111111111111011110001100000";\n','').replace('  if(id=="contact")bits="1111111110001110101011001001100000110000011111111";\n','');assert old(n)==b,'shared console changed beyond two original symbols'
 n='src/slots_ui.hpp';a=old(n);b=(R/n).read_text();assert a[:a.index('inline void drawSlotPicker')]==b[:b.index('// Bounded by UI glyph count, never by bytes. Legacy picker metadata only;')],'Slots constants/UI font changed'
 for n,h in json.loads((R/'assets/RUNTIME-SHA256.json').read_text()).items():assert sha(R/'assets'/n)==h,n
 original=Path('/home/user/.cache/voyager-original187')
 if not(original/'src/game/scene_title.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 expected={r['path']:r['new_sha256'] for r in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 sources=['src/game/'+n+'.js' for n in ('scene_title','slots_ui','panel_ink','equipment_ink','texts','saves','save_file','world')]
 for n in sources:assert sha(original/n)==expected[n],n
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/n) for n in sources},indent=2)+'\n')
 oracle=S/'oracle';r=run('original-oracle',['node','--experimental-vm-modules','--no-warnings',R/'tools/secondary188-oracle.mjs',original,oracle],'SECONDARY188_ORIGINAL_ORACLE_PASS rows=12');assert 'SECONDARY188_EXCHANGE_FIXTURES1750_PASS policy=10' in r
 run('cpu-build',['g++',*flags,R/'tests/secondary188_tests.cpp','-o',S/'cpu','-lz']);run('cpu',[S/'cpu',oracle],'SECONDARY188_CPU_PASS')
 # Historical exchange suite remains byte-literal. Only missing fixtures are fresh1750 in scratch cwd.
 run('exchange-build',['g++',*flags,R/'tests/exchange_tests.cpp','-o',S/'exchange','-lz']);run('exchange',[S/'exchange'],'native exchange/bank checks',oracle)
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 run('app-build',['g++',*flags,*sdl,R/'tests/secondary188_sdl_tests.cpp','-o',S/'app',*libs]);run('app',['xvfb-run','-a',S/'app',S/'app-cases'],'SECONDARY188_SDL_PASS')
 # Literal119/185 assertions; only entry names and version predicate185 adapted in scratch.
 src=(R/'tests/title119_app_tests.cpp').read_text();needle='int main(int argc,char**argv)';assert src.count(needle)==1;src=src.replace(needle,'int entry119_regression(int argc,char**argv)')
 reg=(R/'tests/entry185_sdl_tests.cpp').read_text();needle='std::string(build::version)=="0.185.0"';assert reg.count(needle)==1;reg=reg.replace(needle,'std::string(build::version)=="0.188.0"')
 combined=S/'reg185.cpp';combined.write_text(src+'\n#define ENTRY185_COMBINED\n'+reg)
 run('reg185-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),combined,'-o',S/'reg185',*libs]);r=run('reg185',['xvfb-run','-a',S/'reg185',S/'reg185-cases'],'ENTRY185_SDL_PASS');assert 'TITLE119_APP_PASS' in r
 # Shared action helper: execute previous panels + literal historical pointer test.
 src=(R/'tests/pack_pointer_game_tests.cpp').read_text();needle='int main(int argc, char **argv)';assert src.count(needle)==1;src=src.replace(needle,'int pointer187_regression(int argc, char **argv)');needle='<< " bits=" << sizeof(void *) * 8 << " GL_ERRORS=0\\n";';assert src.count(needle)==1;src=src.replace(needle,needle+'\n    return 0;')
 combined=S/'reg187.cpp';combined.write_text(src+'\n#define CLASSIC187_COMBINED\n#include "'+str(R/'tests/classic187_sdl_tests.cpp')+'"\n')
 run('reg187-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),combined,'-o',S/'reg187',*libs]);r=run('reg187',['xvfb-run','-a',S/'reg187',S/'reg187-cases'],'CLASSIC187_SDL_PASS');assert 'PASS pack pointer App' in r
 assert manifest==inputs();(S/'binaries.json').write_text(json.dumps({n:sha(S/n) for n in ('app','reg185','reg187')},indent=2)+'\n');run('diff-check',['git','diff','--check'])
elif mode=='smoke':
 old=base/'secondary188-focused';assert json.loads((old/'inputs.json').read_text())==inputs()
 for n,h in json.loads((old/'binaries.json').read_text()).items():assert sha(old/n)==h
 run('smoke',['xvfb-run','-a',old/'app',S/'cases','--smoke'],'SECONDARY188_SMOKE_CASES_PASS')
else:raise ValueError(mode)
print('SECONDARY188_'+mode.upper()+'_PASS')
