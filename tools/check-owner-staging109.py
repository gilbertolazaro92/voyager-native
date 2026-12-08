#!/usr/bin/env python3
"""Focused live-owner staging differential/OOM matrix. No game distribution."""
from pathlib import Path
import os,sys,json,time,subprocess,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1] if len(sys.argv)>1 else 'native';assert mode in ('before','native','i686','sanitizers','extracted')
Q=R/'qa/evidence109'/mode;Q.mkdir(parents=True,exist_ok=True);B=Path.home()/'.cache/owner109'/mode;B.mkdir(parents=True,exist_ok=True)
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true')
f=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':f+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='sanitizers':f+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
E['VY109_TRACE_DIR']=str(B);records=[]
resume='--resume' in sys.argv
proof=json.loads((Q/'resume-inputs.json').read_text()) if resume else None
if resume:
 for n,h in proof['inputs'].items():assert hashlib.sha256((R/n).read_bytes()).hexdigest()==h,n
 for n,h in proof['binaries'].items():assert hashlib.sha256(Path(n).read_bytes()).hexdigest()==h,n
def run(name,cmd,timeout=1200):
 if resume and name in ('cpu-build','cpu-run','service106-build','service106-run','surface103-build','surface103-run','tick105-build','tick105-run') and any(x['name']==name and x['returncode']==0 for x in proof['records']):
  assert any(x['name']==name and x['returncode']==0 for x in proof['records']),name
  assert not (Q/(name+'-stderr.log')).read_bytes(),name
  out=(Q/(name+'.log')).read_text()
  if name.endswith('-run'):assert dict([('cpu-run','OWNER_STAGING109_CPU_PASS'),('service106-run','RETURN_SERVICE106_CPU_PASS'),('surface103-run','RETURN_SURFACE109_REGRESSION_PASS'),('tick105-run','SURFACE_TICK105_CPU_PASS')])[name] in out
  records.append(dict(name=name,reused_verified=True,returncode=0));print(name,'REUSED_VERIFIED',flush=True);return out
 t=time.monotonic();p=subprocess.run(list(map(str,cmd)),cwd=R,env=E,capture_output=True,text=True,timeout=timeout);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);records.append(dict(name=name,command=list(map(str,cmd)),returncode=p.returncode,seconds=round(time.monotonic()-t,3)));(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-1800:],p.stderr[-3000:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.stdout[-3000:],p.stderr[-4000:]);return p.stdout
source=Path.home()/'.cache/staging109-before/tests/owner_staging109_tests.cpp' if mode=='before' else R/'tests/owner_staging109_tests.cpp'
run('cpu-build',['g++',*f,*([] if mode=='before' else ['-DEXPECT_SHARED109']),source,'-o',B/'cpu','-lz'])
out=run('cpu-run',[B/'cpu',*(['--trace'] if mode in ('before','extracted') else [])]);assert 'OWNER_STAGING109_CPU_PASS' in out
trace='\n'.join(x for x in out.splitlines() if x.startswith('TRACE109 '))+'\n';(Q/'trace.txt').write_text(trace)
snapshots={p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in B.glob('*.vyjourney')};(Q/'snapshots.json').write_text(json.dumps(snapshots,indent=2)+'\n')
if mode!='before':
 assert snapshots==json.loads((R/'qa/evidence109/before/snapshots.json').read_text()),'Exact canonical snapshot SHA256 differs'
 assert trace==(R/'qa/evidence109/before/trace.txt').read_text(),'Differential pre109 bytes CRC trace differs'
if mode in ('native','i686','sanitizers'):
 for name,source,args in [('service106','tests/return_service106_tests.cpp',['--small']),('surface103','tests/owner_staging109_regression.cpp',[]),('tick105','tests/surface_tick105_tests.cpp',[])]:
  run(name+'-build',['g++',*f,R/source,'-o',B/name,'-lz']);run(name+'-run',[B/name,*args])
if mode=='native':
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 for name,source in [('sdl106','tests/return_service106_sdl_tests.cpp')]:
  run(name+'-build',['g++',*['-O0' if x=='-O1' else x for x in f],*cf,R/source,'-o',B/name,*libs]);run(name+'-run',['xvfb-run','-a',B/name,Q],300)
inputs={str(p.relative_to(R)):hashlib.sha256(p.read_bytes()).hexdigest() for d in ('src','tests') for p in (R/d).rglob('*') if p.is_file()}
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,records=records,inputs=inputs,scope='Existing complete arrival/paid station/return/repeat staging; strict disk formats unchanged. Deep mutable surface vs shared immutable history. OOM sampled at first/last8 plus16 interior allocations per transition except before/extracted. No free EVA or hardware claim.'),indent=2)+'\n');print('OWNER_STAGING109_'+mode.upper()+'_PASS=1',flush=True)
