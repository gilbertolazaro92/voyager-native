#!/usr/bin/env python3
"""116 serial focused matrix; never rebuilds the complete game or modifies old tests."""
from pathlib import Path
import json,hashlib,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1]if len(sys.argv)>1 else 'native';assert mode in ('native','i686','sanitizers','sdl','sdl-san','extracted')
Q=R/'qa/evidence116'/mode;Q.mkdir(parents=True,exist_ok=True);B=Path.home()/'.cache/initial-import116'/mode;B.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p)for d in ('src','tests')for p in (R/d).rglob('*')if p.is_file()};(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n');records=[]
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',PYTHONDONTWRITEBYTECODE='1')
f=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768','-I',str(R/'tests')]
if mode=='i686':f+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','sdl-san'):f[1]='-O0';f+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
def run(name,cmd,marker=None):
 cmd=list(map(str,cmd));t=time.monotonic();p=subprocess.run(cmd,cwd=R,env=E,capture_output=True,text=True,timeout=1500);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);records.append(dict(name=name,command=cmd,returncode=p.returncode,seconds=round(time.monotonic()-t,3)));(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-1600:],p.stderr[-3000:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.stdout[-2000:],p.stderr[-2000:]);assert not marker or marker in p.stdout
cases=[('cpu116',R/'tests/initial_import116_tests.cpp',[]if mode=='native'else ['--small'],'INITIAL_IMPORT116_CPU_PASS'),('geodes115',R/'tests/geodes115_tests.cpp',['--small'],'GEODES115_CPU_PASS')]
if mode.startswith('sdl'):cases=[('sdl116',R/'tests/initial_import116_sdl_tests.cpp',[Q],'INITIAL_IMPORT116_SDL_PASS'),('sdl115',R/'tests/geodes115_sdl_tests.cpp',[Q/'geodes115-regression'],'GEODES115_SDL_PASS')]
if mode in ('native','sdl'):
 # The single intentional changed085 expectation: distant Native is now usable
 # through complete initial113 ground, rather than rejected due to no EVA controls.
 source=R/'tests/journey85_tests.cpp';old=source.read_text();a='if(distant->flight().ship().free()&&!distant->flight().ship().canBoard(distant->flight().world(),distant->flight().passenger()))reject85([&]{Slots85::preview(far.string());});';b='if(distant->flight().ship().free()&&!distant->flight().ship().canBoard(distant->flight().world(),distant->flight().passenger()))ck(Slots85::preview(far.string()).version==25,"116 full initial ground now admits distant Native without teleport");';assert old.count(a)==1
 generated=B/'journey85-adapted116.cpp';generated.write_text(old.replace(a,b));(Q/'85-adaptation.json').write_text(json.dumps(dict(original_sha256=sha(source),generated_sha256=sha(generated),before=a,after=b,all_other_bytes_unchanged=True),indent=2)+'\n');cases.append(('manager85',generated,['--cpu']if mode=='native'else [Q/'manager85-regression'],'JOURNEY85_CPU_PASS'if mode=='native'else 'JOURNEY85_SDL_GL_PASS'))
for name,source,args,marker in cases:
 flags=f[:];libs=['-lz'];sdl=mode.startswith('sdl')or name=='manager85'
 if sdl:
  flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
 if mode.startswith('sdl'):flags[1]='-O0'
 if mode=='sdl-san':E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1' # external Mesa/DBus teardown only; CPU LSan ON
 binary=B/name;run(name+'-build',['g++',*flags,source,'-o',binary,*libs]);run(name+'-run',(['xvfb-run','-a']if mode.startswith('sdl')else [])+[binary,*args],marker);records[-1]['binary_sha256']=sha(binary)
if mode.startswith('sdl'):
 from PIL import Image
 images={}
 for p in Q.rglob('*.bmp'):
  png=p.with_suffix('.png');Image.open(p).save(png);images[str(p.relative_to(Q))]=dict(bmp_sha256=sha(p),png=str(png.relative_to(Q)),png_sha256=sha(png))
 (Q/'images.json').write_text(json.dumps(images,indent=2)+'\n')
assert inputs=={str(p.relative_to(R)):sha(p)for d in ('src','tests')for p in (R/d).rglob('*')if p.is_file()},'Source/test changed during validation'
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,records=records,inputs_sha256=sha(Q/'inputs.json'),scope='Explicit manager Native24–30 import with COMPLETE initialState before FIRST disk publication, far EVA/no teleport, current Native30 geology/edited ground/stock, native banks/full token, Journey1–5 exact copy and actual preview versions. Faults before/after publish, no overwrite, source aliases/corruption/race, sampled real allocation failure native. SDL keyboard/mouse/mapped LB/gamepad/focus/resize, readonly local saves discovery, actual manager-host natural mine4/F5/return, geodes115 regression. No new codec/fullgame/new playable/physical hardware claim.'),indent=2)+'\n');print('INITIAL_IMPORT116_'+mode.upper()+'_PASS=1',flush=True)
