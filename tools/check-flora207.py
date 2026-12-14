#!/usr/bin/env python3
"""207 circular vegetation: pinned206 command/hit/loot oracles, CPU/32/SAN/Host."""
from pathlib import Path
import os,sys,subprocess,json,hashlib,time,zipfile
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();assert mode in ('focused','smoke') and not base.is_relative_to(R)
S=base/('flora207-'+mode);S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def inputs():return {str(p.relative_to(R)):sha(p) for folder in ('src','tests','assets','tools','reference') for p in (R/folder).rglob('*') if p.is_file() and '__pycache__' not in p.parts}
frozen=inputs();E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2800);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-3000:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,name;assert marker is None or marker in p.stdout,name
flags=['-std=c++17','-O2','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288','-I'+str(S),'-I'+str(R/'src'),'-I'+str(R/'tests')]
sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
def build(name,source,extra=(),graphics=False):
 out=S/name;run(name+'-build',['g++',*flags,*extra,*(sdl if graphics else []),source,'-o',out,*(libs if graphics else ['-lz'])]);return out
old=lambda n:subprocess.check_output(['git','show','081b58112130db1267d67e8f206603d9c7dace2d:src/'+n],cwd=R,text=True)
if mode=='focused':
 allowed={'src/journey_visual.hpp','src/ecology.hpp','src/vegetation_tool.hpp','src/surface_runtime.hpp','src/build_identity.hpp'}
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-206','--','src','tests','assets'],cwd=R,text=True).splitlines():
  if n not in allowed:assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-206:'+n],cwd=R),n
 (S/'reference-ecology207.hpp').write_text(old('ecology.hpp').replace('namespace vy::ecology','namespace vy::reference207ecology'))
 (S/'reference-tool207.hpp').write_text(old('vegetation_tool.hpp').replace('namespace vy::ecology','namespace vy::reference207ecology'))
 visual=old('journey_visual.hpp');begin=visual.index(' template<class Rect>void habitatImage(');end=visual.index(' ship::CabinCompositor',begin);methods=visual[begin:end]
 (S/'reference-visual207.hpp').write_text('#pragma once\n#include "journey_visual.hpp"\nnamespace vy::expedition {struct ReferenceVisual207:JourneyVisual {\n'+methods+'\n};}\n')
 (S/'oracle-provenance.json').write_text(json.dumps({'commit':'081b58112130db1267d67e8f206603d9c7dace2d','sha256':{n:hashlib.sha256(old(n).encode()).hexdigest() for n in ('ecology.hpp','vegetation_tool.hpp','journey_visual.hpp')},'transforms':'ecology namespace only; literal habitatImage overloads inherited unchanged helpers; Host type rename'},indent=2)+'\n')
 for name,extra in [('cpu',[]),('i686',['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']),('san',['-O1','-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie'])]:
  exe=build(name,R/'tests/flora207_tests.cpp',extra);run(name,[exe,*(['bench'] if name=='cpu' else [])],'FLORA207_CPU_PASS')
 host=old('journey_host.hpp');host=host[:host.index('inline std::string readJourneyNative')].replace('JourneyHost','ReferenceHost207').replace('JourneyVisual','ReferenceVisual207')+'\n} // namespace vy::expedition\n';(S/'reference-host207.hpp').write_text(host)
 fixture=(R/'tests/console182_sdl_tests.cpp').read_text();assert fixture.count('int main(int argc,char**argv)')==1;fixture=fixture.replace('int main(int argc,char**argv)','int unusedConsole182_207(int argc,char**argv)')
 combined=S/'combined.cpp';combined.write_text(fixture+'\n#include "reference-visual207.hpp"\n#include "reference-host207.hpp"\n#include "'+str(R/'tests/flora207_sdl_tests.cpp')+'"\n')
 run('sdl',['xvfb-run','-a',build('sdl',combined,graphics=True),S/'cases'],'FLORA207_SDL_PASS')
else:
 run('host-save-resume',['xvfb-run','-a',build('host',R/'tests/ui203_sdl_tests.cpp',['-O0'],True),S/'cases'],'UI203_SDL_HOST_PASS')
 zpath=R/'reference/frozen201-data-only.zip';assert sha(zpath)=='9bf411712ae3b04e89690520671fa3fd07f141596f24546b20bee9049b5e4f84'
 with zipfile.ZipFile(zpath) as z:
  for src,dst in [('selene.native','frozen201.native'),('selene.vyjourney','frozen201.journey')]:
   names=[n for n in z.namelist() if n.endswith('/demo/'+src)];assert len(names)==1;(S/dst).write_bytes(z.read(names[0]))
 run('cpu203',[build('cpu203',R/'tests/ui203_tests.cpp',['-O0']),'test',S/'cpu-cases'],'UI203_CPU_PASS')
assert frozen==inputs(),'QA altered source/reference';(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n');print('FLORA207_'+mode.upper()+'_PASS',flush=True)
