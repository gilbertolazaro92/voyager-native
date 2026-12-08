#!/usr/bin/env python3
"""118 Focused serial native/i686/sanitizer and actual SDL-host risk matrices."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1]if len(sys.argv)>1 else 'native';assert mode in ('native','i686','sanitizers','sdl','sdl-san','extracted')
Q=R/'qa/evidence118'/mode;Q.mkdir(parents=True,exist_ok=True);B=Path.home()/'.cache/local118'/mode;B.mkdir(parents=True,exist_ok=True);sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/local-118')for p in(R/d).rglob('*')if p.is_file()}
if (Q/'inputs.json').exists():assert json.loads((Q/'inputs.json').read_text())==inputs,'Resume with changed inputs forbidden'
(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n')
provenance=json.loads((R/'reference/local-118/provenance.json').read_text());assert sha(R/'reference/local-118/oracle.json')==provenance['oracle_sha256'];assert sha(R/provenance['original'])==provenance['original_sha256']
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',PYTHONDONTWRITEBYTECODE='1')
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','sdl-san'):flags[1]='-O0';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
prior=json.loads((Q/'progress.json').read_text())if (Q/'progress.json').exists()else []
records=[]
def run(name,cmd,marker=None):
 cmd=list(map(str,cmd))
 old=next((r for r in prior if r['name']==name and r['command']==cmd and r['returncode']==0),None)
 if old and (Q/(name+'.log')).exists() and not (Q/(name+'-stderr.log')).read_bytes() and (not marker or marker in (Q/(name+'.log')).read_text()):
  if old.get('binary_sha256'):assert sha(Path(cmd[2] if cmd[0]=='xvfb-run' else cmd[0]))==old['binary_sha256']
  records.append(old);print(name,'ALREADY_VERIFIED',flush=True);return old
 started=time.monotonic();p=subprocess.run(cmd,cwd=R,env=E,capture_output=True,text=True,timeout=1800);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);rec=dict(name=name,command=cmd,returncode=p.returncode,seconds=round(time.monotonic()-started,3));records.append(rec);(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-900:],p.stderr[-2500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.stdout[-2000:],p.stderr[-2000:]);assert not marker or marker in p.stdout;return rec
cases=[('cpu118','local118_tests.cpp',[]if mode=='native'else ['--small'],'LOCAL118_CPU_PASS')]
if mode not in ('sdl','sdl-san','extracted'):cases+=[('return111','returned_scene111_tests.cpp',[Q/'return111-profile'],'RETURNED_SCENE111_CPU_PASS')]
if mode.startswith('sdl'):
 flags[1]='-O0';flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();cases=[('sdl118','local118_sdl_tests.cpp',[Q/'local118'],'LOCAL118_SDL_PASS'),('sdl117','fresh117_sdl_tests.cpp',[Q/'manager117-regression'],'FRESH117_SDL_PASS'),('sdl111','returned_scene111_sdl_tests.cpp',[Q/'return111-regression'],'RETURNED_SCENE111_SDL_PASS')]
 if mode=='sdl-san':E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1' # External Mesa/DBus teardown only; CPU LSan stays ON.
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
assert inputs=={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/local-118')for p in(R/d).rglob('*')if p.is_file()},'Inputs changed during matrix'
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,records=records,inputs_sha256=sha(Q/'inputs.json'),scope='Base1.6.14 safe natural same-system leg only from active initial base-suit linked orbit;1.7s suspended crew, cancel, full private arrival, Journey6 inert parked worlds+single current stock. Real source ascent, chosen moon, real descent/EVA/relaunch, revisit edited world, full station/paidReturn wrapper. CPU includes immediate117/116 and separate111 current-resource/scene regression (includes110 helpers; historical110 main has superseded UI fence and is not a current acceptance test). Actual SDL mouse/key/mappedB/focus/modal/hold/resize/arrival/F5/resume plus117 and111 scenes. No hostile blockade bypass, interstellar travel, paid-return natural rerouting, multiplayer or fullcampaign claim.'),indent=2)+'\n');print('LOCAL118_'+mode.upper()+'_PASS=1',flush=True)
