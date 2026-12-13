#!/usr/bin/env python3
"""186 presentation scope: literal owner fence, original oracle, CPU ABI/san and real App."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('classic186-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2200:],p.stderr[-2800:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout

def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='focused':
 plan=json.loads((R/'rounds/000186-classic-hud.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 for folder in ('src','tests'):
  for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-185',folder],cwd=R,text=True).splitlines():
   if n not in ('src/main.cpp','src/build_identity.hpp'):assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-185:'+n],cwd=R),n
 def mask(s,start,end):
  a=s.index(start);b=s.index(end,a);return s[:a]+'PRESENTATION_ONLY\n'+s[b:]
 def main(s):
  s=s.replace('#include "classic_hud.hpp"\n','')
  s=mask(s,'  static startup::Box pauseBox(','  void pauseAction(')
  s=mask(s,'  void drawReturnHUD(){','  void growTrees(')
  return mask(s,'  void render(double fps)','\n};\n')
 old=subprocess.check_output(['git','show','ronda-185:src/main.cpp'],cwd=R,text=True)
 assert main(old)==main((R/'src/main.cpp').read_text()),'App outside named read-only draw + pause geometry changed'
 for n,h in json.loads((R/'assets/RUNTIME-SHA256.json').read_text()).items():assert sha(R/'assets'/n)==h,n
 original=Path('/home/user/.cache/voyager-1.7.50-original180/voyager')
 if not(original/'src/game/hud.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 expected={r['path']:r['new_sha256']for r in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 sources=['src/game/'+n+'.js'for n in ('hud','panel_ink','equipment_ink')]
 for n in sources:assert sha(original/n)==expected[n],n
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/n)for n in sources},indent=2)+'\n')
 run('original-oracle',['node',R/'tools/classic186-oracle.mjs',original,S/'oracle'],'CLASSIC186_ORIGINAL_ORACLE_PASS rows=44')
 (S/'inputs.json').write_text(json.dumps(inputs(),indent=2)+'\n')
 run('diff-check',['git','diff','--check'])
elif mode in ('native','i686','sanitizers'):
 assert json.loads((base/'classic186-focused/inputs.json').read_text())==inputs()
 if mode=='i686':flags+=['-m32','-march=i686','-msse2','-mfpmath=sse']
 if mode=='sanitizers':
  flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie'];E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
 run('cpu-build',['g++',*flags,R/'tests/classic186_tests.cpp','-o',S/'cpu','-lz'])
 assert (S/'cpu').read_bytes()[:5]==(b'\x7fELF\x01'if mode=='i686'else b'\x7fELF\x02')
 run('cpu',[S/'cpu',base/'classic186-focused/oracle'],'CLASSIC186_CPU_PASS')
elif mode=='sdl':
 assert json.loads((base/'classic186-focused/inputs.json').read_text())==inputs()
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 src=(R/'tests/pc_guide_game_tests.cpp').read_text();assert src.count('int main()')==1;src=src.replace('int main()','int guide186_regression()');needle='<< " bits=" << sizeof(void *) * 8 << " GL_ERRORS=0\\n";';assert src.count(needle)==1;src=src.replace(needle,needle+'\n    return 0;')
 combined=S/'combined.cpp';combined.write_text(src+'\n#define CLASSIC186_COMBINED\n#include "'+str(R/'tests/classic186_sdl_tests.cpp')+'"\n')
 run('app-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),combined,'-o',S/'app',*libs]);r=run('app',['xvfb-run','-a',S/'app',S/'app-cases'],'CLASSIC186_SDL_PASS');assert 'PC_GUIDE_APP_PASS' in r
 # Previous entry/title checks remain literal apart from the expected version
 # in185 and entry-symbol renames. No185 checker owner baseline is rewritten.
 src=(R/'tests/title119_app_tests.cpp').read_text();needle='int main(int argc,char**argv)';assert src.count(needle)==1;src=src.replace(needle,'int entry119_regression(int argc,char**argv)')
 prev=(R/'tests/entry185_sdl_tests.cpp').read_text();needle='std::string(build::version)=="0.185.0"';assert prev.count(needle)==1;prev=prev.replace(needle,'std::string(build::version)=="0.186.0"');adapter=S/'entry185.cpp';adapter.write_text(prev)
 previous=S/'previous.cpp';previous.write_text(src+'\n#define ENTRY185_COMBINED\n#include "'+str(adapter)+'"\n');run('entry185-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),previous,'-o',S/'entry185',*libs]);r=run('entry185',['xvfb-run','-a',S/'entry185',S/'entry185-cases'],'ENTRY185_SDL_PASS');assert 'TITLE119_APP_PASS' in r
 assert json.loads((base/'classic186-focused/inputs.json').read_text())==inputs()
 (S/'binaries.json').write_text(json.dumps({n:sha(S/n)for n in ('app','entry185')},indent=2)+'\n')
elif mode=='smoke':
 assert json.loads((base/'classic186-focused/inputs.json').read_text())==inputs();old=base/'classic186-sdl'
 for n,h in json.loads((old/'binaries.json').read_text()).items():assert sha(old/n)==h
 run('smoke',['xvfb-run','-a',old/'app',S/'cases','--smoke'],'CLASSIC186_SMOKE_CASES_PASS')
else:raise ValueError(mode)
print('CLASSIC186_'+mode.upper()+'_PASS')
