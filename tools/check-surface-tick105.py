#!/usr/bin/env python3
"""Focused complete CPU-tick and actual App equivalence; no game distribution."""
from pathlib import Path
import sys,json,subprocess,os,time,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1]if len(sys.argv)>1 else 'native';assert mode in ['native','i686','sanitizers','extracted','resume-native','resume-sanitizers']
Q=R/('qa/validation105-'+('native'if mode=='resume-native'else 'sanitizers'if mode=='resume-sanitizers'else mode));Q.mkdir(parents=True,exist_ok=True);records=[];sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
env=os.environ.copy();env.update(LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true')
if mode in ['sanitizers','resume-sanitizers']:env.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
def run(name,cmd,timeout=600):
 t=time.monotonic();p=subprocess.run(cmd,cwd=R,env=env,capture_output=True,text=True,timeout=timeout);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);records.append(dict(name=name,command=cmd,returncode=p.returncode,seconds=round(time.monotonic()-t,3),stdout_sha256=sha(Q/(name+'.log')),stderr_sha256=sha(Q/(name+'-stderr.log'))));print(name,p.returncode,p.stdout[-1000:],p.stderr[-2000:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode,p.stdout[-2000:],p.stderr[-4000:]);return p.stdout
from importlib.machinery import SourceFileLoader
compare=SourceFileLoader('compare_surface_tick105',str(R/'tools/compare-surface-tick105.py')).load_module().compare
if mode=='resume-native':
 old=json.loads((Q/'attempt1-records.json').read_text());comparisons=compare(Q/'app-evidence',Q/'before-app-evidence');old.update(status='PASS',comparisons=comparisons,comparison_note='Failed attempt1 was comparator missing wallclock exception, not runtime failure. No rebuild/rerun; checksums independently validated before comparison.');(Q/'results.json').write_text(json.dumps(old,indent=2)+'\n');print('SURFACE_TICK105_NATIVE_PASS=1');sys.exit(0)
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':flags+=['-m32']
if mode in ['sanitizers','resume-sanitizers']:flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
inputs={str(p.relative_to(R)):sha(p)for p in (R/'src').rglob('*')if p.is_file()};inputs['tests/surface_tick105_tests.cpp']=sha(R/'tests/surface_tick105_tests.cpp')
early=R/'qa/early105.json'
if mode=='resume-sanitizers':
 e=json.loads((Q/'cpu-completed.json').read_text());assert e['source_inputs']==inputs and sha(Q/'cpu')==e['binary_sha256'];records=e['records'];mode='sanitizers';flags[flags.index('-O1')]='-O0';print('CPU105_SANITIZERS_REUSED_VERIFIED=1',flush=True)
elif mode=='native'and early.exists()and json.loads(early.read_text())['inputs']==inputs:
 e=json.loads(early.read_text());assert e['inputs']==inputs and sha(R/e['binary'])==e['binary_sha256'];records.append(dict(name='cpu-early-reused',evidence='qa/early105.json',inputs_verified=True));print(e['observed_stdout'],end='',flush=True)
else:
 run('cpu-build',['g++',*flags,str(R/'tests/surface_tick105_tests.cpp'),'-o',str(Q/'cpu'),'-lz']);assert 'SURFACE_TICK105_CPU_PASS'in run('cpu-run',[str(Q/'cpu')])
if mode=='extracted':
 identity=Q/'identity.cpp';identity.write_text('#include "build_identity.hpp"\n#include <string_view>\nstatic_assert(std::string_view(vy::build::version)=="0.105.0");\nint main(){}\n');run('identity-build',['g++','-std=c++17','-I'+str(R/'src'),str(identity),'-o',str(Q/'identity')]);run('identity-run',[str(Q/'identity')])
if mode=='sanitizers':
 (Q/'cpu-completed.json').write_text(json.dumps(dict(source_inputs=inputs,binary_sha256=sha(Q/'cpu'),records=records),indent=2)+'\n')
comparisons=[]
if mode in ['native','sanitizers']:
 # Reuse the existing complete App regression (all mining/flora/liquids/recovery,
 # movement, ecology, combat, reload and modal gates). No unrelated fullgame.
 runner=R/('tests/surface_tick105_app_tests.cpp'if mode=='sanitizers'else 'tests/surface_state102_app_tests.cpp')
 def app(kind,source):
  dest=Q/(kind+'-evidence');dest.mkdir(exist_ok=True)
  c=['g++',*flags,'-I'+str(R/'src'),'-I'+str(R/'tests'),'-DVY97_EVIDENCE_PREFIX="'+str(dest/'image-')+'"',str(source),'-o',str(Q/kind)]
  if mode in ['sanitizers','resume-sanitizers']:env['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1' # SDL/GL external teardown only; CPU LSan remains enabled above
  c+=subprocess.check_output(['pkg-config','--cflags','--libs','sdl2'],text=True).split()+['-lGL','-lz'];run(kind+'-build',c,900);run(kind+'-run',['xvfb-run','-a',str(Q/kind),str(dest)],300);return dest
 current=app('app',runner)
 if mode=='native':
  old=R/'qa/app-before105.cpp';old.write_bytes((R/'qa/before105/src/main.cpp').read_bytes());base=json.loads((R/'qa/baseline105.json').read_text());assert sha(old)==base['src/main.cpp']
  mining=R/'qa/mining105-before.cpp';mining.write_text((R/'qa/mining102-adapted.cpp').read_text().replace('../src/main.cpp','app-before105.cpp'))
  before=R/'qa/app105-before-runner.cpp';before.write_text(runner.read_text().replace('../qa/mining102-adapted.cpp','mining105-before.cpp'));oldout=app('before-app',before)
  (Q/'attempt1-records.json').write_text(json.dumps(dict(records=records,source_inputs=inputs),indent=2)+'\n')
  comparisons=compare(current,oldout)
result=dict(status='PASS',mode=mode,records=records,source_inputs=inputs,comparisons=comparisons,scope='CPU complete order; Native24-29; real App SDL regressions with immediate pre105 App exact byte/render comparison on native. No JourneyEVA, no format change, no new game binaries, normal App532;focused sanitizerApp100;CPU LSanON/SDL LSanOFF; no SDL32 or san32.')
(Q/'results.json').write_text(json.dumps(result,indent=2)+'\n');print('SURFACE_TICK105_'+mode.upper()+'_PASS=1',flush=True)
