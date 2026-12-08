#!/usr/bin/env python3
"""Serial focused cargo087 validation; historical oracles/tests never regenerated."""
from pathlib import Path
import argparse, hashlib, json, os, subprocess, time, re
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__);p.add_argument('mode',choices=['native','i686','sanitizers','sanitizers-i686','extracted']);a=p.parse_args()
Q=R/'qa'/('validation87-'+a.mode);Q.mkdir(parents=True,exist_ok=True)
E=os.environ.copy();E.update(LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true',ASAN_OPTIONS='detect_leaks=0:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'))
flags=['-std=c++17','-O1','-g0','-ffp-contract=off']
if 'i686' in a.mode:
 flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse'];E['PKG_CONFIG_LIBDIR']='/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig'
if 'sanitizers' in a.mode:
 flags[flags.index('-O1')]='-O0';flags+=['--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768','-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],env=E,text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],env=E,text=True).split()+['-lz']
sha=lambda path:hashlib.sha256(path.read_bytes()).hexdigest()
for folder in ['ship-flight-1.6.11','handoff-native-072','transit-1.6.11','journey-audio-084']:
 d=R/'reference'/folder;m=json.loads((d/'manifest.json').read_text())
 for name,digest in m['files'].items():assert sha(d/name)==digest,name
 for name,digest in m['source'].items():
  src=R/'reference/original-1.6.11/src/game'/name if folder=='ship-flight-1.6.11' else R/name
  if src==R/'src/main.cpp':
   body=src.read_text();assert body.count('// BEGIN86\n')==body.count('// END86\n')==7
   body=re.sub(r'// BEGIN86\n.*?// END86\n','',body,flags=re.S).replace('int voyagerAppEntry(int argc, char **argv, bool returnTitle=false) {','int main(int argc, char **argv) {',1).rstrip()+'\n'
   for line in ['#include "journey_host.hpp"\n','#include "journey_manager.hpp"\n','    for(int i=1;i<argc;++i)if(std::string(argv[i]).rfind("--journey-",0)==0)return expedition::journeyLaunch(argc,argv);\n']:
    assert body.count(line)==1;body=body.replace(line,'',1)
   assert hashlib.sha256(body.encode()).hexdigest()==digest
  else:assert sha(src)==digest,name
oracle=R/'reference/cargo-087-1.6.11';oracleProof=json.loads((oracle/'report.json').read_text())
assert sha(oracle/'operations.gz')==oracleProof['sha256']
for n,h in oracleProof['source_sha256'].items():assert sha(R/'reference/original-1.6.11/src/game'/n)==h
records=[]
def run(cmd,name,gui=False,leak=False):
 cmd=list(map(str,cmd));actual=['xvfb-run','-a',*cmd] if gui else cmd;env=E.copy()
 if leak:env['ASAN_OPTIONS']='detect_leaks=1:halt_on_error=1'
 start=time.monotonic();result=subprocess.run(actual,cwd=R,env=env,capture_output=True,text=True,timeout=900)
 (Q/(name+'.log')).write_text(result.stdout);(Q/(name+'-stderr.log')).write_text(result.stderr)
 records.append(dict(name=name,command=actual,returncode=result.returncode,seconds=time.monotonic()-start,stdout=result.stdout,stderr=result.stderr))
 print(name,'rc='+str(result.returncode),result.stdout[-650:],flush=True)
 assert result.returncode==0,(actual,result.stdout[-2000:],result.stderr[-4000:]);assert not result.stderr,(name,result.stderr[-2000:])
 return result.stdout
def build(src,name):
 b=Q/name;run(['g++',*flags,*cf,R/src,'-o',b,*libs],name+'-build');return b
evidence=Q/('evidence-'+str(os.getpid()));evidence.mkdir()
b=build('tests/journey87_tests.cpp','journey87');text=run([b,evidence],'journey87-run',gui=True)
assert 'JOURNEY87_SDL_GL_PASS' in text and 'JOURNEY87_CPU_PASS' in text and 'JOURNEY82_SDL_GL_PASS' in text
if 'i686' in a.mode:assert 'pointerBits=32' in text
if 'sanitizers' in a.mode:assert 'JOURNEY87_CPU_PASS' in run([b,'--cpu'],'cargo-cpu-leaks',leak=True)
if a.mode=='native':
 for source,name,gui in [('tests/cargo87_oracle_tests.cpp','cargo11611-oracle',False),('tests/surface_flight73_tests.cpp','surface73',False),('tests/journey79_tests.cpp','controller79',False),('tests/journey80_tests.cpp','panel80',False),('tests/journey81_tests.cpp','scene81',False),('tests/journey86_tests.cpp','banks86',True)]:
  old=build(source,name);run([old,evidence/name] if gui else [old],name+'-run',gui=gui)
paths=['src/surface_flight_owner.hpp','src/journey.hpp','src/journey_controller.hpp','src/journey_panel.hpp','src/journey_scene.hpp','src/journey_host.hpp','src/journey_archive.hpp','src/journey_repository.hpp','src/state.hpp','src/cargo.hpp','src/main.cpp','src/frontend.hpp','tests/journey87_tests.cpp','tests/cargo87_oracle_tests.cpp','tests/cargo_tests.cpp','tools/check-journey87.py']
(Q/'results.json').write_text(json.dumps(dict(mode=a.mode,status='PASS',serial=True,sources={n:sha(R/n) for n in paths},flags=flags,evidence=str(evidence.relative_to(R)),GL_LSan='OFF_EXTERNAL_SDL_MESA',CPU_LSan='ON_SANITIZER_MODES',normal_App_rebuild='NOT_RUN_UNCHANGED_MAIN_FRONTEND; source087 vs testedplayable086 clearly separate',records=records),indent=2)+'\n')
print('JOURNEY87_'+a.mode.upper().replace('-','_')+'_PASS=1',flush=True)
