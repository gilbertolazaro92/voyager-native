#!/usr/bin/env python3
"""097 focused borrowed surface kernel, actual App before/after and immediate consumers.
No historical corpus/output rewrites. App built ONCE per side with legacy scene
checks combined; small CPU32/sanitizers for ownership/limits. No playable build.
"""
from pathlib import Path
import argparse,hashlib,json,os,re,subprocess,time
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__);p.add_argument('mode',choices=['native','i686','sanitizers','extracted']);p.add_argument('--reuse-existing',action='store_true',help='Recollect successful runs only with identical recorded CXX inputs and commands; no build/test is rerun');a=p.parse_args()
Q=R/'qa'/('validation97-'+a.mode);Q.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def corpus(name):
 d=R/'reference'/name;m=json.loads((d/'manifest.json').read_text())
 for n,h in m['files'].items():assert sha(d/n)==h,n
 if name=='mining-1.6.11':
  for n,h in m['source'].items():assert sha(R/'reference/original-1.6.11/src/game'/n)==h,n
corpus('mining-1.6.11')
flags=['-std=c++17','-O1','-g0','-ffp-contract=off'];E=os.environ.copy();E.update(LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
if a.mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if a.mode=='sanitizers':flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
inputs={str(p.relative_to(R)):sha(p)for folder in ['src','tests']for p in (R/folder).rglob('*')if p.is_file()}
if a.mode=='native':inputs['qa/app-before97.cpp']=sha(R/'qa/app-before97.cpp')
if a.reuse_existing:
 assert json.loads((Q/'inputs.json').read_text())==inputs,'Cannot reuse changed inputs'
 old_records=json.loads((Q/'progress.json').read_text())
else:(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n')
records=[]
def run(cmd,name,gui=False):
 actual=['xvfb-run','-a',*map(str,cmd)]if gui else list(map(str,cmd));t=time.monotonic()
 if a.reuse_existing:
  previous=old_records[len(records)];assert previous['name']==name and previous['command']==actual and previous['returncode']==0
  assert not (Q/(name+'-stderr.log')).read_bytes();out=(Q/(name+'.log')).read_text()
  records.append(previous);print(name,'REUSED_VERIFIED_INPUTS=1',' | '.join(x for x in out.splitlines()if 'PASS'in x),flush=True);return out
 out=subprocess.run(actual,cwd=R,env=E,capture_output=True,text=True,timeout=300)
 (Q/(name+'.log')).write_text(out.stdout);(Q/(name+'-stderr.log')).write_text(out.stderr)
 records.append(dict(name=name,command=actual,returncode=out.returncode,seconds=round(time.monotonic()-t,3)))
 (Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n')
 print(name,'rc='+str(out.returncode),' | '.join(x for x in out.stdout.splitlines()if 'PASS'in x),flush=True)
 assert out.returncode==0 and not out.stderr,(name,out.stdout[-2000:],out.stderr[-4000:]);return out.stdout

def cpu(test,name):
 b=Q/name;run(['g++',*flags,R/('tests/'+test+'.cpp'),'-o',b,'-lz'],name+'-build');out=run([b],name+'-run');assert 'PASS'in out;return out
out=cpu('surface97_tests','cpu');assert 'SURFACE97_CPU_PASS'in out
if a.mode=='i686':assert 'pointerBits=32'in out
comparison=None
if a.mode=='native':
 cpu('mining65_tests','oracle')
 for n in ['water','recovery']:
  corpus(n+'-1.6.7');cpu(n+'_tests',n+'-cpu')
if a.mode in ['native','sanitizers']:
 # Adapt old real-App checks without modifying them; renaming main needs explicit
 # return0 because only the actual C++ entrypoint has an implicit success return.
 s=(R/'tests/mining65_game_tests.cpp').read_text()
 s=s.replace('#include "../src/main.cpp"','#ifndef VY97_APP_HEADER\n#define VY97_APP_HEADER "../src/main.cpp"\n#endif\n#include VY97_APP_HEADER')
 s=s.replace('int main(){try{','int mining97_regression_entry(){try{').replace('}catch(const std::exception&e){','return 0;}catch(const std::exception&e){')
 s=s.replace('"qa/mining65-','VY97_EVIDENCE_PREFIX "mining65-')
 (R/'qa/mining97-adapted.cpp').write_text(s)
 combined=[]
 for n in ['water','frost','lava','scorch','recovery']:
  t=(R/('tests/'+n+'_game_tests.cpp')).read_text();t=t[t.index('int main('):]
  t=t.replace('int main(','int '+n+'97_regression_entry(',1).replace('"qa/', 'VY97_EVIDENCE_PREFIX "')
  combined.append(t)
 (R/'qa/thermal97-adapted.cpp').write_text('\n'.join(combined))
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 sdlflags=[('-O0'if f=='-O1'else f)for f in flags]
 if a.mode=='sanitizers':sdlflags+=['--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
 for side in (['after','before']if a.mode=='native'else ['after']):
  d=Q/side;d.mkdir(exist_ok=True);b=Q/('app-'+side)
  extra=['-DVY97_EVIDENCE_PREFIX="'+str(d/'image-')+'"']
  if side=='before':
   old=R/'qa/app-before97.cpp';assert sha(old)==json.loads((R/'qa/baseline97.json').read_text())['src/main.cpp']
   extra+=['-DVY97_APP_HEADER="../qa/app-before97.cpp"','-I'+str(R/'src')]
  run(['g++',*sdlflags,*extra,*cf,R/'tests/mining97_game_tests.cpp','-o',b,*libs],'app-'+side+'-build')
  if a.mode=='sanitizers':E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1'
  out=run([b,d],'app-'+side+'-run',True)
  for token in ['SURFACE97_APP_PASS','MINING65_APP_PASS','WATER_APP_PASS','FROST_GAME40_PASS','LAVA_APP_PASS','SCORCH_APP_PASS','RECOVERY_APP_PASS']:assert token in out,token
 if a.mode=='native':
  before,after=Q/'before',Q/'after';names={x.name for x in before.iterdir()if x.is_file()};assert names=={x.name for x in after.iterdir()if x.is_file()}
  def canonical(p):
   data=p.read_bytes()
   if '.vyn'in p.name:
    text=data.decode();body,tail=text.rsplit('CHECKSUM ',1);h=14695981039346656037
    for ch in body.encode():h=((h^ch)*1099511628211)&((1<<64)-1)
    assert int(tail.strip())==h,(p,'original checksum invalid')
    # Only wall-clock creation time is nondeterministic; all simulation fields,
    # clocks, thumbnails and order remain significant. Never write normalized saves.
    return re.sub(r'(?m)^META2 [0-9]+ ', 'META2 TIMESTAMP ',body).encode()
   return data
  canon_before={n:canonical(before/n)for n in sorted(names)};canon_after={n:canonical(after/n)for n in sorted(names)}
  exact=[n for n in sorted(names)if (before/n).read_bytes()==(after/n).read_bytes()]
  normalized=[n for n in sorted(names)if n not in exact and canon_before[n]==canon_after[n]]
  mismatches=[n for n in sorted(names)if n not in exact and n not in normalized]
  comparison=dict(exact_files=exact,timestamp_only_files=normalized,normalization='Validate FNV64 before comparing; normalize ONLY META2 wall-clock timestamp plus its checksum, leave originals untouched',status='PASS'if not mismatches else 'FAIL',files={n:sha(before/n)for n in sorted(names)},mismatches=mismatches,baseline_main_sha256=sha(R/'qa/app-before97.cpp'),kind='Same App runner, pre097 main versus current main; shared unchanged dependencies and current identity; NOT independent JS oracle')
  (Q/'equivalence.json').write_text(json.dumps(comparison,indent=2)+'\n');assert not mismatches,mismatches
paths=['src/main.cpp','src/surface_runtime.hpp','tests/surface97_tests.cpp','tests/surface97_app_tests.cpp','tests/mining97_game_tests.cpp','tools/check-surface97.py']
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=a.mode,sources={n:sha(R/n)for n in paths},records=records,comparison=comparison,scope='Integrated existing App surface kernel; CPU64/i686/sanitizers and actualSDL normal/sanitizers. Native original mining1.6.11, retained water/recovery1.6.7; fixed frost/lava/scorch original corpora absent, NOT_RUN, real-App regressions present. No JourneyEVA/new archive/playable.'),indent=2)+'\n')
print('SURFACE97_'+a.mode.upper()+'_PASS=1',flush=True)
