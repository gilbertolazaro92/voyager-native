#!/usr/bin/env python3
"""115 risk matrix: serial bounded compiler work, no fullgame/playable build."""
from pathlib import Path
import json,hashlib,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1] if len(sys.argv)>1 else 'native';assert mode in ('native','i686','sanitizers','sdl','sdl-san','extracted')
Q=R/'qa/evidence115'/mode;Q.mkdir(parents=True,exist_ok=True);B=Path.home()/'.cache/geodes115'/mode;B.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p) for d in ('src','tests') for p in (R/d).rglob('*') if p.is_file()};(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n');records=[]
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true')
f=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':f+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','sdl-san'):f[1]='-O0';f+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
def run(name,cmd,marker=None):
 t=time.monotonic();cmd=list(map(str,cmd));p=subprocess.run(cmd,cwd=R,env=E,capture_output=True,text=True,timeout=1500);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);records.append(dict(name=name,command=cmd,returncode=p.returncode,seconds=round(time.monotonic()-t,3)));(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-1800:],p.stderr[-3000:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.stdout[-1200:],p.stderr[-2000:]);assert not marker or marker in p.stdout
cases=[('cpu','tests/geodes115_tests.cpp',[] if mode=='native' else ['--small'],'GEODES115_CPU_PASS'),('book114','tests/journey_book114_tests.cpp',['--small'],'JOURNEY_BOOK114_CPU_PASS')]
if mode in ('native','i686','sanitizers'):cases += [('initial113','tests/initial_ground113_tests.cpp',['--small'],'INITIAL_GROUND113_CPU_PASS')]
if mode=='native':cases += [('scene111','tests/returned_scene111_tests.cpp',[B/'profile111'],'RETURNED_SCENE111_CPU_PASS'),('legacy109','tests/owner_staging109_tests.cpp',['--trace'],'OWNER_STAGING109_CPU_PASS')]
if mode.startswith('sdl'):cases=[('sdl115','tests/geodes115_sdl_tests.cpp',[Q],'GEODES115_SDL_PASS'),('app115','tests/geodes115_app_tests.cpp',[Q/'app-evidence'],'GEODES115_APP_PASS'),('sdl114','tests/journey_book114_sdl_tests.cpp',[Q],'JOURNEY_BOOK114_SDL_PASS'),('sdl113','tests/initial_ground113_sdl_tests.cpp',[Q],'INITIAL_GROUND113_SDL_PASS'),('sdl112','tests/ground_cargo112_sdl_tests.cpp',[Q],'GROUND_CARGO112_SDL_PASS'),('sdl111','tests/returned_scene111_sdl_tests.cpp',[Q],'RETURNED_SCENE111_SDL_PASS')]

for name,source,args,marker in cases:
 p=R/source
 flags=f[:];libs=['-lz']
 if name=='legacy109':flags+=['-DEXPECT_SHARED109']
 if mode.startswith('sdl'):
  flags[1]='-O0';flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
  if mode=='sdl-san':E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1' # external Mesa/DBus teardown only; CPU LSan stays ON
 run(name+'-build',['g++',*flags,'-I',R/'tests',p,'-o',B/name,*libs]);run(name+'-run',(['xvfb-run','-a'] if mode.startswith('sdl') else [])+[B/name,*args],marker);records[-1]['binary_sha256']=sha(B/name)
if mode.startswith('sdl'):
 from PIL import Image
 images={}
 for p in Q.rglob('*.bmp'):
  out=p.with_suffix('.png');Image.open(p).save(out);images[str(p.relative_to(Q))]=dict(source_sha256=sha(p),png=out.name,png_sha256=sha(out))
 (Q/'images.json').write_text(json.dumps(images,indent=2)+'\n')
assert inputs=={str(p.relative_to(R)):sha(p) for d in ('src','tests') for p in (R/d).rglob('*') if p.is_file()},'Source/test changed during validation'
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,records=records,inputs_sha256=sha(Q/'inputs.json'),scope='Natural Vesperita:128 original algorithms recipes,12 original complete art streams/facet edges, full Native30 layouts27/28/29, corruption/fullpack/no reseeding/initial5/station ORBE mined4/returned4,32 sampled real candidate OOM in native. Actual App fresh generation threeecologies/restore/tool/render and Journey PC mouse/pad/focus/F5/resume normal+ASanUBSan. Existing book114/initial113/scene111/legacy109 and SDL111–114 regressions. CPU LSanON; SDL external MesaDBus teardown LSanOFF. No fullgame/newplayable/hardware claim.'),indent=2)+'\n');print('GEODES115_'+mode.upper()+'_PASS=1',flush=True)
