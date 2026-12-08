#!/usr/bin/env python3
"""121 Same-owner native background and real GL consumers. Heavy C++ jobs run serially."""
from pathlib import Path
import os,sys,subprocess,json,hashlib,time,tarfile,io
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];assert mode in ('native','i686','sanitizers','sdl','sdl-san','extracted')
Q=R/'qa/evidence121'/mode;Q.mkdir(parents=True,exist_ok=True);B=Path.home()/'.cache/background121'/mode;B.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs=lambda:{str(p.relative_to(R)):sha(p)for d in ('src','tests')for p in (R/d).rglob('*')if p.is_file()}
initial=inputs();(Q/'inputs.json').write_text(json.dumps(initial,indent=2)+'\n')
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',PYTHONDONTWRITEBYTECODE='1')
flags=['-std=c++17','-O1'if mode in ('native','i686','extracted')else'-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=2','--param=ggc-min-heapsize=8192'];libs=['-lz']
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','sdl-san'):flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
file='background121_tests.cpp';marker='BACKGROUND121_CPU_PASS';args=['--focused']if mode=='extracted'else[]
if mode.startswith('sdl'):
 E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1';flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split();file='background121_sdl_tests.cpp';marker='BACKGROUND121_SDL_PASS';args=[str(Q/'frames')]
records=[]
def run(name,cmd,token=None):
 start=time.monotonic();cmd=list(map(str,cmd));p=subprocess.run(cmd,cwd=R,env=E,capture_output=True,text=True,timeout=1800);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);records.append({'name':name,'command':cmd,'returncode':p.returncode,'seconds':round(time.monotonic()-start,3)});(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-1500:],p.stderr[-2500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.stderr[-2000:]);assert not token or token in p.stdout
binary=B/'test';run('build',['g++',*flags,R/'tests'/file,'-o',binary,*libs]);run('run',(['xvfb-run','-a']if mode.startswith('sdl')else[])+[binary,*args],marker)
# Keep PNGs directly; compact exact raw BMP bytes only after successful tests.
if mode.startswith('sdl'):
 from PIL import Image
 images=list(Q.rglob('*.bmp'));inventory={str(p.relative_to(Q)):{'sha256':sha(p),'bytes':p.stat().st_size}for p in images}
 with tarfile.open(Q/'raw-captures.tar.xz','w:xz',preset=6)as t:
  for p in images:Image.open(p).save(p.with_suffix('.png'));t.add(p,arcname=str(p.relative_to(Q)),recursive=False)
 with tarfile.open(Q/'raw-captures.tar.xz')as t:
  for p in images:
   with Image.open(p)as a,Image.open(p.with_suffix('.png'))as b:assert a.size==b.size and a.convert('RGBA').tobytes()==b.convert('RGBA').tobytes()
   assert hashlib.sha256(t.extractfile(str(p.relative_to(Q))).read()).hexdigest()==sha(p)
 for p in images:p.unlink()
 (Q/'screens.json').write_text(json.dumps(inventory,indent=2)+'\n')
assert inputs()==initial,'QA source/test inputs changed during execution'
(Q/'results.json').write_text(json.dumps({'status':'PASS','mode':mode,'inputs_sha256':sha(Q/'inputs.json'),'records':records,'scope':'Exact pre121 native sky/sun/cloud command extraction, existing horizon bands, same current environment/clock, quality, bounded render caches; no original-full-scene parity claim; CPU legacy navigation120 regression + sampled render OOM/read-only ownership. SDL real initial/paid ground and120 PC travel regression, resize/reload/focus/checkpoint and shared old App day/quality; Mesa/Xvfb not Atom/GMA950/FPS; LSan ON CPU and OFF only SDL external drivers.'},indent=2)+'\n');print('BACKGROUND121_'+mode.upper()+'_PASS=1',flush=True)
