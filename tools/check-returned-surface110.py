#!/usr/bin/env python3
"""Risk-based current-resource full ground/environment integration, not a game build."""
from pathlib import Path
import os,sys,json,time,subprocess,hashlib
R=Path(__file__).resolve().parents[1]
mode=sys.argv[1] if len(sys.argv)>1 else 'native'
assert mode in ('native','i686','sanitizers','extracted')
Q=R/'qa/evidence110'/mode;Q.mkdir(parents=True,exist_ok=True)
B=Path.home()/'.cache/surface110'/mode;B.mkdir(parents=True,exist_ok=True)
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true')
f=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':f+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='sanitizers':f+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
records=[]
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p) for d in ('src','tests') for p in (R/d).rglob('*') if p.is_file()}
(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n')
def run(name,cmd,marker=None,timeout=1200):
 t=time.monotonic();p=subprocess.run(list(map(str,cmd)),cwd=R,env=E,capture_output=True,text=True,timeout=timeout)
 (Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr)
 records.append(dict(name=name,command=list(map(str,cmd)),returncode=p.returncode,seconds=round(time.monotonic()-t,3)))
 (Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-1800:],p.stderr[-2500:],flush=True)
 assert p.returncode==0 and not p.stderr,(name,p.stdout[-3000:],p.stderr[-4000:])
 if marker:assert marker in p.stdout
 return p.stdout
for name,source,args,marker in [
 ('cpu','tests/returned_surface110_tests.cpp',['--small'] if mode=='extracted' else [],'RETURNED_SURFACE110_CPU_PASS'),
 *([] if mode=='extracted' else [
 ('legacy109','tests/owner_staging109_tests.cpp',['--trace'],'OWNER_STAGING109_CPU_PASS'),
 ('surface103','tests/owner_staging109_regression.cpp',[],'RETURN_SURFACE109_REGRESSION_PASS'),
 ('service106','tests/return_service106_tests.cpp',['--small'],'RETURN_SERVICE106_CPU_PASS')])]:
 run(name+'-build',['g++',*f,R/source,'-o',B/name,'-lz'])
 E['VY109_TRACE_DIR']=str(B)
 run(name+'-run',[B/name,*args],marker)
 if name=='legacy109':
  snapshots={p.name:sha(p) for p in B.glob('*.vyjourney')}
  assert snapshots==json.loads((R/'qa/evidence109/before/snapshots.json').read_text()),'Legacy canonical bytes changed'
  (Q/'legacy-snapshots.json').write_text(json.dumps(snapshots,indent=2)+'\n')
if mode=='native':
 run('tick105-build',['g++',*f,R/'tests/surface_tick105_tests.cpp','-o',B/'tick105','-lz'])
 run('tick105-run',[B/'tick105'],'SURFACE_TICK105_CPU_PASS')
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 run('sdl-build',['g++',*['-O0' if x=='-O1' else x for x in f],*cf,R/'tests/returned_surface110_sdl_tests.cpp','-o',B/'sdl',*libs])
 run('sdl-run',['xvfb-run','-a',B/'sdl',Q],'RETURNED_SURFACE110_SDL_PASS',300)
 from PIL import Image
 images={}
 for p in Q.glob('*.bmp'):
  out=p.with_suffix('.png');Image.open(p).save(out);images[p.name]={'source_sha256':sha(p),'png':out.name,'png_sha256':sha(out)};p.unlink()
 (Q/'images.json').write_text(json.dumps(images,indent=2)+'\n')
assert inputs=={str(p.relative_to(R)):sha(p) for d in ('src','tests') for p in (R/d).rglob('*') if p.is_file()},'Sources changed during validation'
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,records=records,inputs=inputs,scope='Deep full tick105 + current Session resources + Native-persistent joint Journey4 environment + actual second trip, corrupted archives/repository/OOM. Native save-boundary transient reset, not exact in-flight runtime checkpoint. Returned EVA UI deliberately fenced. No fullgame or hardware claim.'),indent=2)+'\n')
print('RETURNED_SURFACE110_'+mode.upper()+'_PASS=1',flush=True)
