#!/usr/bin/env python3
"""Focused119 normal title ownership/publication and actual App/host PC QA."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1]if len(sys.argv)>1 else 'native';assert mode in ('native','i686','sanitizers','sdl','sdl-san','extracted')
Q=R/'qa/evidence119'/mode;Q.mkdir(parents=True,exist_ok=True);B=Path.home()/'.cache/title119'/mode;B.mkdir(parents=True,exist_ok=True);sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/local-118','reference/fresh-117')for p in(R/d).rglob('*')if p.is_file()}
if(Q/'inputs.json').exists():assert json.loads((Q/'inputs.json').read_text())==inputs,'Changed inputs: preserve old attempt before rerunning'
(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n')
for d in ('local-118','fresh-117'):
 provenance=json.loads((R/'reference'/d/'provenance.json').read_text());assert sha(R/'reference'/d/'oracle.json')==provenance['oracle_sha256'];
 for n,h in provenance.get('originals',{provenance.get('original',''):provenance.get('original_sha256','')}).items():assert sha(R/n)==h
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',PYTHONDONTWRITEBYTECODE='1')
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','sdl-san'):flags[1]='-O0';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
records=[]
def run(name,cmd,marker=None):
 cmd=list(map(str,cmd));start=time.monotonic();p=subprocess.run(cmd,cwd=R,env=E,capture_output=True,text=True,timeout=1800);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);rec=dict(name=name,command=cmd,returncode=p.returncode,seconds=round(time.monotonic()-start,3));records.append(rec);(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-1100:],p.stderr[-2500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.stdout[-2000:],p.stderr[-2500:]);assert not marker or marker in p.stdout;return rec
cases=[('cpu119','title119_tests.cpp',[]if mode=='native'else ['--small'],'TITLE119_CPU_PASS')]
if mode not in ('extracted','sdl','sdl-san'):cases+=[('manager117','fresh117_tests.cpp',['--small'],'FRESH117_CPU_PASS')]
if mode.startswith('sdl'):
 flags[1]='-O0';flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();cases=[('app119','title119_app_tests.cpp',[Q/'app119'],'TITLE119_APP_PASS'),('local118','local118_sdl_tests.cpp',[Q/'local118'],'LOCAL118_SDL_PASS'),('manager117','fresh117_sdl_tests.cpp',[Q/'manager117'],'FRESH117_SDL_PASS')]
 if mode=='sdl-san':E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1'
for name,file,args,marker in cases:
 libs=['-lz'];binary=B/name
 if mode.startswith('sdl'):libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
 run(name+'-build',['g++',*flags,R/'tests'/file,'-o',binary,*libs]);rec=run(name+'-run',(['xvfb-run','-a']if mode.startswith('sdl')else [])+[binary,*args],marker);rec['binary_sha256']=sha(binary)
if mode.startswith('sdl'):
 from PIL import Image
 images={}
 for p in Q.rglob('*.bmp'):
  out=p.with_suffix('.png');Image.open(p).save(out);images[str(p.relative_to(Q))]=dict(bmp_sha256=sha(p),png=str(out.relative_to(Q)),png_sha256=sha(out))
 (Q/'images.json').write_text(json.dumps(images,indent=2)+'\n')
assert inputs=={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/local-118','reference/fresh-117')for p in(R/d).rglob('*')if p.is_file()},'Inputs changed during matrix'
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,records=records,inputs_sha256=sha(Q/'inputs.json'),scope='Normal title full new/continue/load; complete configured origin and exclusive publication before App teardown; same slots/repository, no Native mutation/sidecar owner. Actual App PC key/mouse/pad/focus confirmation, host real physical launch and F5, continue/load/legacy. CPU IO/race/OOM sampled, actual initial orbit/moon/revisit/current resources and immediate117/118 regressions. No new archive/model format or paid-equipment natural travel. SDL softwareMesa/dummyAudio, CPU LSan ON, SDL LSan OFF only external driver teardown.'),indent=2)+'\n');print('TITLE119_'+mode.upper()+'_PASS=1',flush=True)
