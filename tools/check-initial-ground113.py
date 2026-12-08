#!/usr/bin/env python3
"""113 risk matrix: serial bounded compiler work, no fullgame/playable build."""
from pathlib import Path
import json,hashlib,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1] if len(sys.argv)>1 else 'native';assert mode in ('native','i686','sanitizers','sdl','sdl-san','extracted')
Q=R/'qa/evidence113'/mode;Q.mkdir(parents=True,exist_ok=True);B=Path.home()/'.cache/ground113'/mode;B.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p) for d in ('src','tests') for p in (R/d).rglob('*') if p.is_file()};(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n');records=[]
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true')
f=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':f+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','sdl-san'):f[1]='-O0';f+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
def run(name,cmd,marker=None):
 t=time.monotonic();cmd=list(map(str,cmd));p=subprocess.run(cmd,cwd=R,env=E,capture_output=True,text=True,timeout=1500);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);records.append(dict(name=name,command=cmd,returncode=p.returncode,seconds=round(time.monotonic()-t,3)));(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-1800:],p.stderr[-3000:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.stdout[-1200:],p.stderr[-2000:]);assert not marker or marker in p.stdout
cases=[('cpu','tests/initial_ground113_tests.cpp',[] if mode=='native' else ['--small'],'INITIAL_GROUND113_CPU_PASS')]
if mode in ('native','i686','sanitizers'):cases += [('cargo112','tests/ground_cargo112_tests.cpp',['--small'],'GROUND_CARGO112_CPU_PASS'),('legacy109','tests/owner_staging109_tests.cpp',[],'PASS')]
if mode=='native':cases += [('model110','tests/returned_surface110_tests.cpp',[],'RETURNED_SURFACE110_CPU_PASS'),('scene111','tests/returned_scene111_tests.cpp',[B/'profile111'],'RETURNED_SCENE111_CPU_PASS'),('79','tests/journey79_tests.cpp',[],'PASS'),('80','tests/journey80_tests.cpp',[],'PASS'),('81','tests/journey81_tests.cpp',[],'PASS')]
if mode.startswith('sdl'):cases=[('sdl113','tests/initial_ground113_sdl_tests.cpp',[Q],'INITIAL_GROUND113_SDL_PASS'),('sdl112','tests/ground_cargo112_sdl_tests.cpp',[Q],'GROUND_CARGO112_SDL_PASS'),('sdl111','tests/returned_scene111_sdl_tests.cpp',[Q],'RETURNED_SCENE111_SDL_PASS')]
for name,source,args,marker in cases:
 p=R/source
 if name=='79':
  old=p.read_text();assert old.count('=tool(')==1 and old.count('&&tool(')==1;p=B/'qualified79.cpp';p.write_text(old.replace('=tool(','=::tool(').replace('&&tool(','&&::tool('));(Q/'79-adaptation.json').write_text(json.dumps(dict(original_sha256=sha(R/source),generated_sha256=sha(p),change='Only two global ::tool helper qualifications; all assertions unchanged.'),indent=2)+'\n')
 if name=='model110':
  old=p.read_text();a='ck(c->frame({c->view().generation,.05,1,-1,true,true}).code==Code88::Refused&&Ar88::encode(c->journey())==b&&!c->view().dirty,"110 imported ground archive cannot bypass old controller/UI fence");';b='ck(c->frame({c->view().generation,.05,1,-1,true,true}).code==Code88::Applied&&Ar88::encode(c->journey())!=b&&c->view().dirty,"111 imported complete ground owner accepts explicit fenced context");';assert old.count(a)==1;p=B/'model110-adapted.cpp';p.write_text(old.replace(a,b));(Q/'model110-adaptation.json').write_text(json.dumps(dict(original_sha256=sha(R/source),generated_sha256=sha(p),before=a,after=b,all_other_bytes_unchanged=True),indent=2)+'\n')
 flags=f[:];libs=['-lz']
 if name=='legacy109':flags+=['-DEXPECT_SHARED109']
 if mode.startswith('sdl'):
  flags[1]='-O0';flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
  if mode=='sdl-san':E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1' # external Mesa/DBus teardown only; CPU LSan stays ON
 run(name+'-build',['g++',*flags,'-I',R/'tests',p,'-o',B/name,*libs]);run(name+'-run',(['xvfb-run','-a'] if mode.startswith('sdl') else [])+[B/name,*args],marker);records[-1]['binary_sha256']=sha(B/name)
if mode.startswith('sdl'):
 from PIL import Image
 images={}
 for p in Q.glob('*.bmp'):
  out=p.with_suffix('.png');Image.open(p).save(out);images[p.name]=dict(source_sha256=sha(p),png=out.name,png_sha256=sha(out))
 (Q/'images.json').write_text(json.dumps(images,indent=2)+'\n')
assert inputs=={str(p.relative_to(R)):sha(p) for d in ('src','tests') for p in (R/d).rglob('*') if p.is_file()},'Source/test changed during validation'
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,records=records,inputs_sha256=sha(Q/'inputs.json'),scope='Full initial private State/PC scene/Native persistent v5/frame/current first Session/cancel/return; legacy1–4 canonical regression. CPU ASanUBSanLSan where instrumented; SDL ASanUBSan external teardown LSan OFF. No fullgame/newplayable/hardware claim.'),indent=2)+'\n');print('INITIAL_GROUND113_'+mode.upper()+'_PASS=1',flush=True)
