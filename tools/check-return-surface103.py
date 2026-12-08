#!/usr/bin/env python3
"""103 ReturnFlight current surface adoption: sequential focused CPU/SDL QA.
No full-game/distribution build, absent-corpus regeneration or Journey4/EVA activation.
"""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time,shutil
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__);p.add_argument('mode',choices=['native','i686','sanitizers','extracted']);p.add_argument('--sdl-only',action='store_true');p.add_argument('--current-only',action='store_true');a=p.parse_args()
Q=R/'qa'/('validation103-'+a.mode+('-current'if a.current_only else '-sdl'if a.sdl_only else ''));Q.mkdir(parents=True,exist_ok=True)
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','-Werror=return-type','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if a.mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if a.mode=='sanitizers':flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'))
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest();inputs={str(p.relative_to(R)):sha(p)for folder in ['src','tests']for p in (R/folder).rglob('*')if p.is_file()};inputs['tools/check-return-surface103.py']=sha(Path(__file__));(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n');records=[]
def run(cmd,name,gui=False,cwd=R):
 actual=['xvfb-run','-a','-s','-screen 0 1280x1024x24 -noreset',*map(str,cmd)]if gui else list(map(str,cmd));t=time.monotonic();out=subprocess.run(actual,cwd=cwd,env=E,capture_output=True,text=True,timeout=1200)
 (Q/(name+'.log')).write_text(out.stdout);(Q/(name+'-stderr.log')).write_text(out.stderr);records.append(dict(name=name,command=actual,returncode=out.returncode,seconds=round(time.monotonic()-t,3)));(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,'rc='+str(out.returncode),' | '.join(x for x in out.stdout.splitlines()if 'PASS'in x),flush=True);assert out.returncode==0 and not out.stderr,(name,out.stdout[-3000:],out.stderr[-6000:]);return out.stdout
if not a.sdl_only:
 b=Q/'cpu';test='return_surface103_compat_tests.cpp'if a.current_only else 'return_surface103_tests.cpp';run(['g++',*flags,*(['-DVY103_CURRENT_VIEW']if a.current_only else []),R/'tests'/test,'-o',b,'-lz'],'cpu-build');out=run([b,*(['--small']if a.mode!='native'else [])],'cpu-run');assert ('RETURN_SURFACE103_COMPAT_PASS'if a.current_only else 'RETURN_SURFACE103_CPU_PASS')in out
 if a.mode=='i686':assert 'pointerBits=32'in out
 # Immediate common State regression only once; State itself has not changed.
 if a.mode=='native'and not a.current_only:
  b=Q/'state102';run(['g++',*flags,R/'tests/surface_state102_tests.cpp','-o',b,'-lz'],'state-build');assert 'SURFACE_STATE102_CPU_PASS'in run([b],'state-run')
if a.mode in ['native','sanitizers']:
 sf=[('-O0'if f=='-O1'else f)for f in flags];cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 original=(R/'tests/journey96_tests.cpp').read_text();marker=' auto saved=bytes82(*h);';assert marker in original
 original=original.replace(marker,marker+'put88(evidence/"final.vyjourney",saved);')
 checks='''
 #ifdef VY103_SURFACE_ASSERTIONS
 {const auto&journey=h->scene().controller().journey();auto s=journey.returning().surface();const auto&v=journey.returning().resources().state();
 ck(&journey.evaStock()==&s.evaStock()&&&journey.holdStock()==&s.holdStock(),"103 SDL reads current State bags, not old Native");
 ck(s.evaStock().slots==v.eva.slots&&s.holdStock().slots==v.cargo.slots,"103 SDL current receipt and State committed jointly");
 ck(p.health==s.vital().health&&p.shield==s.shield().value&&p.jetFuel==s.passenger().fuel,"103 SDL panel uses same adopted live vital view");
 ck(s.access().phase==journey.returning().trajectory().ship().phase&&s.passenger().x==journey.returning().trajectory().passenger().x,"103 SDL adopted access and passenger match decoded/landed physics");
 ck(s.world().tiles==journey.returning().trajectory().world().tiles,"103 SDL same retained edited terrain");
 auto before103=bytes82(*h);h->draw();ck(bytes82(*h)==before103&&glGetError()==GL_NO_ERROR,"103 SDL surface-backed render is pure");}
 #endif
 '''
 original=original.replace(' auto p=h->scene().panel();',' auto p=h->scene().panel();'+checks)
 # Adapter lives in qa; its support includes must point at the original tests.
 adapted=original.replace('#include "journey88_sdl_support.hpp"','#include "../tests/journey88_sdl_support.hpp"').replace('#include "return96_support.hpp"','#include "../tests/return96_support.hpp"')
 adapter=R/'qa/return-surface103-sdl.cpp';adapter.write_text(adapted)
 E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1';b=Q/'sdl';evidence=Q/'sdl-evidence';evidence.mkdir(exist_ok=True)
 run(['g++',*sf,'-DVY103_SURFACE_ASSERTIONS',*cf,adapter,'-o',b,*libs],'sdl-build');assert 'JOURNEY96_SDL_GL_PASS'in run([b,evidence],'sdl-run',True)
 if a.mode=='native':
  # Exactly the same 096 traversal against pre103 changed headers and common unchanged dependencies.
  before=Q/'before';(before/'src').mkdir(parents=True);(before/'qa').mkdir();shutil.copytree(R/'tests',before/'tests')
  for f in (R/'src').iterdir():
   if f.is_file():
    old=R/'qa/before103/src'/f.name
    if old.exists():shutil.copy2(old,before/'src'/f.name)
    else:(before/'src'/f.name).symlink_to(f)
  # Define is intentionally OFF: the before owner does not have the new surface API.
  badapter=before/'qa/return-surface103-sdl.cpp';badapter.write_text(adapted);bb=Q/'sdl-before';be=Q/'sdl-before-evidence';be.mkdir()
  run(['g++',*sf,*cf,badapter,'-o',bb,*libs],'before-sdl-build');assert 'JOURNEY96_SDL_GL_PASS'in run([bb,be],'before-sdl-run',True)
  comparison=[]
  for f in sorted(evidence.iterdir()):
   other=be/f.name;assert other.is_file()and f.read_bytes()==other.read_bytes(),f.name
   comparison.append(dict(name=f.name,sha256=sha(f),exact=True))
  (Q/'comparison.json').write_text(json.dumps(dict(status='PASS',reference='pre103 modified headers with common unchanged dependencies, not a JS oracle',artifacts=comparison),indent=2)+'\n');print('BEFORE103_ARTIFACTS_EXACT',len(comparison),flush=True)
if a.mode=='extracted':
 b=Q/'identity';source=Q/'identity.cpp';source.write_text('#include "../../src/build_identity.hpp"\n#include <iostream>\nint main(){std::cout<<VY_BUILD_TITLE<<"\\n";}\n');run(['g++','-std=c++17',source,'-o',b],'identity-build');assert '0.103.0'in run([b],'identity-run')
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=a.mode,current_only=a.current_only,inputs=inputs,records=records,scope='Actual ReturnFlight State current-resource/pose adoption and joint resource publication, real SDL consumers; no partial EVA/newformat/fullgame/hardware'),indent=2)+'\n');print('RETURN_SURFACE103_'+('CURRENT_'if a.current_only else '')+a.mode.upper()+'_PASS=1',flush=True)
