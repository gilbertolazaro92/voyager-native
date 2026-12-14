#!/usr/bin/env python3
"""209 optional-index OOM fallback; original206 output/loot plus207 index regression."""
from pathlib import Path
import os,sys,subprocess,json,hashlib,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();assert mode in ('focused','smoke') and not base.is_relative_to(R)
S=base/('flora209-'+mode);S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def inputs():return {str(p.relative_to(R)):sha(p) for folder in ('src','tests','assets','tools','reference') for p in (R/folder).rglob('*') if p.is_file() and '__pycache__' not in p.parts}
frozen=inputs();E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1',VOYAGER_DIAGNOSTICS='0' if mode=='focused' else '1',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=1800);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-3500:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,name;assert marker is None or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384','-I'+str(S),'-I'+str(R/'src'),'-I'+str(R/'tests')]
def build(name,source,extra=(),graphics=False):
 out=S/name;libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz'] if graphics else ['-lz'];sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split() if graphics else [];run(name+'-build',['g++',*flags,*extra,*sdl,source,'-o',out,*libs]);return out
if mode=='focused':
 old=lambda tag,n:subprocess.check_output(['git','show',tag+':src/'+n],cwd=R,text=True)
 allowed={'src/journey_visual.hpp','src/ecology.hpp','src/vegetation_tool.hpp','src/flora_spatial_index.hpp','src/build_identity.hpp'}
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-208','--','src','tests','assets'],cwd=R,text=True).splitlines():
  if n not in allowed:assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-208:'+n],cwd=R),n
 for name,source in [('ecology','ecology.hpp'),('tool','vegetation_tool.hpp')]:
  (S/('reference-'+name+'207.hpp')).write_text(old('ronda-206',source).replace('namespace vy::ecology','namespace vy::reference207ecology'))
 visual=old('ronda-206','journey_visual.hpp');begin=visual.index(' template<class Rect>void habitatImage(');end=visual.index(' ship::CabinCompositor',begin)
 (S/'reference-visual207.hpp').write_text('#pragma once\n#include "journey_visual.hpp"\nnamespace vy::expedition {struct ReferenceVisual207:JourneyVisual {\n'+visual[begin:end]+'\n};}\n')
 src=(R/'tests/flora207_tests.cpp').read_text();assert src.count('int main(int argc,char**)')==1;src=src.replace('int main(int argc,char**)','int unused207RegressionMain209(int argc,char**)');combined=S/'combined.cpp';combined.write_text(src+'\n#include "'+str(R/'tests/flora209_tests.cpp')+'"\n')
 for name,extra in [('cpu',[]),('i686',['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']),('san',['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie'])]:run(name,[build(name,combined,extra)],'FLORA209_CPU_PASS')
 ref=old('ronda-208','journey_host.hpp');ref=ref[:ref.index('inline std::string readJourneyNative')].replace('JourneyHost','ReferenceHost208')+'\n} // namespace vy::expedition\n';(S/'reference-host208.hpp').write_text(ref)
 exe=build('sdl',R/'tests/diagnostics208_sdl_tests.cpp',graphics=True);run('sdl',['xvfb-run','-a',exe,S/'cases'],'DIAGNOSTICS208_SDL_PASS');(S/'sdl-sha256.txt').write_text(sha(exe)+'\n')
 (S/'oracle-provenance.json').write_text(json.dumps({'baseline':'a5874bfc8d2ab069419f9f2c7c80d887d2c181b4','literal206':'081b58112130db1267d67e8f206603d9c7dace2d','helpers207_sha256':sha(R/'tests/flora207_tests.cpp'),'test_scope':'index207 and render207 unchanged functions, new209 fallback contract; harvest207 old exception-expectation intentionally NOT claimed'},indent=2)+'\n')
else:
 prior=base/'flora209-focused';assert frozen==json.loads((prior/'inputs.json').read_text());exe=prior/'sdl';assert sha(exe)==(prior/'sdl-sha256.txt').read_text().strip();run('host-save-resume-env',['xvfb-run','-a',exe,S/'cases','smoke'],'DIAGNOSTICS208_HOST_SMOKE_PASS')
assert frozen==inputs(),'QA altered source/reference';(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n');print('FLORA209_'+mode.upper()+'_PASS',flush=True)
