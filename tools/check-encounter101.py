#!/usr/bin/env python3
"""101 shared App encounter+ecology mechanics, sequential QA.
No new corpus, codec, free EVA or playable distribution. Do not parallelize heavy GCC.
"""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__);p.add_argument('mode',choices=['native','i686','sanitizers','extracted']);a=p.parse_args();Q=R/'qa'/('validation101-'+a.mode);Q.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
flags=['-std=c++17','-O1','-g0','-Werror=return-type','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if a.mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if a.mode=='sanitizers':flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
E=os.environ.copy();E.update(LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
inputs={str(p.relative_to(R)):sha(p)for folder in ['src','tests']for p in (R/folder).rglob('*')if p.is_file()};(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n');records=[]
def run(cmd,name,gui=False):
 actual=['xvfb-run','-a',*map(str,cmd)]if gui else list(map(str,cmd));t=time.monotonic();out=subprocess.run(actual,cwd=R,env=E,capture_output=True,text=True,timeout=300)
 (Q/(name+'.log')).write_text(out.stdout);(Q/(name+'-stderr.log')).write_text(out.stderr);records.append(dict(name=name,command=actual,returncode=out.returncode,seconds=round(time.monotonic()-t,3)));(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,'rc='+str(out.returncode),' | '.join(x for x in out.stdout.splitlines()if 'PASS'in x),flush=True);assert out.returncode==0 and not out.stderr,(name,out.stdout[-2000:],out.stderr[-4000:]);return out.stdout
for test,name in [('encounter101_tests','cpu'),('restore99_current_tests','current')]:
 if a.mode=='extracted'and name=='current':continue
 b=Q/name;run(['g++',*flags,R/('tests/'+test+'.cpp'),'-o',b,'-lz'],name+'-build');out=run([b,*(['--small']if name=='current'else [])],name+'-run');assert 'PASS'in out
 if a.mode=='i686':assert 'pointerBits=32'in out
if a.mode in ['native','sanitizers']:
 s=(R/'tests/mining65_game_tests.cpp').read_text().replace('int main(){try{','int mining101_regression_entry(){try{').replace('}catch(const std::exception&e){','return 0;}catch(const std::exception&e){').replace('"qa/mining65-','VY97_EVIDENCE_PREFIX "mining65-');(R/'qa/mining101-adapted.cpp').write_text(s)
 combined=[]
 for n in ['water','frost','lava','scorch','recovery','ecology','cultivation']:
  t=(R/('tests/'+n+'_game_tests.cpp')).read_text();t=t[t.index('int main('):].replace('int main(','int '+n+'101_regression_entry(',1).replace('"qa/', 'VY97_EVIDENCE_PREFIX "')
  if n in ['ecology','cultivation']:t=t.replace('  } catch (const std::exception &e) {','    return 0;\n  } catch (const std::exception &e) {')
  combined.append(t)
 (R/'qa/thermal101-adapted.cpp').write_text('\n'.join(combined))
 t=(R/'tests/combat_game_tests.cpp').read_text();t=t[t.index('int main('):].replace('int main(','int combat101_regression_entry(',1).replace('\"qa/', 'VY97_EVIDENCE_PREFIX \"');(R/'qa/combat101-adapted.cpp').write_text(t)
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz'];sf=[('-O0'if f=='-O1'else f)for f in flags]
 for test,name in [('encounter101_app_tests','app')]:
  b=Q/name;d=Q/(name+'-evidence');d.mkdir(exist_ok=True);extra=['-DVY97_EVIDENCE_PREFIX="'+str(d/'image-')+'"'];run(['g++',*sf,*extra,*cf,R/('tests/'+test+'.cpp'),'-o',b,*libs],name+'-build');E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1';out=run([b,d],name+'-run',True)
  tokens=['SURFACE97_APP_PASS','MINING65_APP_PASS','WATER_APP_PASS','FROST_GAME40_PASS','LAVA_APP_PASS','SCORCH_APP_PASS','RECOVERY_APP_PASS','38 ecology game checks','28 cultivation game checks','MATERIALIZE101_APP_EXTRA_PASS','COMBAT_APP_PASS','ENCOUNTER101_ECOLOGY_APP_PASS']
  for token in tokens:assert token in out,token
if a.mode=='extracted':
 source=Q/'identity.cpp';source.write_text('#include "../../src/build_identity.hpp"\n#include <iostream>\nint main(){std::cout<<VY_BUILD_TITLE<<"\\n";}\n');b=Q/'identity';run(['g++','-std=c++17',source,'-o',b],'identity-build');assert '0.101.0'in run([b],'identity-run')
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=a.mode,runner_sha256=sha(Path(__file__)),sources=inputs,records=records,scope='Shared encounter, aiming, firing, cultivation and wildlife mechanics actually consumed by App. No activeJourneyEVA/newformat/newplayable.'),indent=2)+'\n');print('RESTORE101_'+a.mode.upper()+'_PASS=1',flush=True)
