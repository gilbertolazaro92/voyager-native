#!/usr/bin/env python3
"""Focused112 QA, serial to respect 2GiB; not a fullgame distribution build."""
from pathlib import Path
import os,sys,json,time,subprocess,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1] if len(sys.argv)>1 else 'native'
assert mode in ('native','i686','sanitizers','sdl','sdl-san','extracted')
Q=R/'qa/evidence112'/mode;Q.mkdir(parents=True,exist_ok=True)
B=Path.home()/'.cache/ground112'/mode;B.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true')
f=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':f+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','sdl-san'):f[1]='-O0';f+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
inputs={str(p.relative_to(R)):sha(p) for d in ('src','tests') for p in (R/d).rglob('*') if p.is_file()};(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n')
records=[]
def run(name,cmd,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,cmd)),cwd=R,env=E,capture_output=True,text=True,timeout=1500)
 (Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr)
 records.append(dict(name=name,command=list(map(str,cmd)),returncode=p.returncode,seconds=round(time.monotonic()-t,3)))
 (Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-1600:],p.stderr[-2500:],flush=True)
 assert p.returncode==0 and not p.stderr,(name,p.stdout[-1000:],p.stderr[-2500:])
 if marker:assert marker in p.stdout
 return p.stdout
cases=[('cpu','tests/ground_cargo112_tests.cpp',[] if mode=='native' else ['--small'],'GROUND_CARGO112_CPU_PASS')]
if mode=='native':cases += [('scene111','tests/returned_scene111_tests.cpp',[B/'profile111'],'RETURNED_SCENE111_CPU_PASS'),('model110','tests/returned_surface110_tests.cpp',[],'RETURNED_SURFACE110_CPU_PASS'),('cargo','tests/cargo87_oracle_tests.cpp',[],'PASS'),('recovery','tests/recovery_tests.cpp',[],'PASS'),('80','tests/journey80_tests.cpp',[],'PASS'),('81','tests/journey81_tests.cpp',[],'PASS')]
if mode in ('i686','sanitizers'):cases += [('scene111','tests/returned_scene111_tests.cpp',[B/'profile111'],'RETURNED_SCENE111_CPU_PASS'),('cargo','tests/cargo87_oracle_tests.cpp',[],'PASS'),('recovery','tests/recovery_tests.cpp',[],'PASS')]
if mode.startswith('sdl'):cases=[('sdl112','tests/ground_cargo112_sdl_tests.cpp',[Q],'GROUND_CARGO112_SDL_PASS'),('sdl111','tests/returned_scene111_sdl_tests.cpp',[Q],'RETURNED_SCENE111_SDL_PASS')]
for name,source,args,marker in cases:
 p=R/source
 if name=='model110':
  old=p.read_text();a='ck(c->frame({c->view().generation,.05,1,-1,true,true}).code==Code88::Refused&&Ar88::encode(c->journey())==b&&!c->view().dirty,"110 imported ground archive cannot bypass old controller/UI fence");';b='ck(c->frame({c->view().generation,.05,1,-1,true,true}).code==Code88::Applied&&Ar88::encode(c->journey())!=b&&c->view().dirty,"111 imported complete ground owner accepts explicit fenced context");';assert old.count(a)==1
  p=B/'model110-adapted.cpp';p.write_text(old.replace(a,b));(Q/'model110-adaptation.json').write_text(json.dumps(dict(original_sha256=sha(R/source),generated_sha256=sha(p),before=a,after=b,all_other_bytes_unchanged=True),indent=2)+'\n')
 if name=='cargo':
  original=R/'tests/cargo_tests.cpp';old=original.read_text();assert old.count('"18 1 0"')==1 and old.count('reference/cargo-1.6.7/operations.gz')==1
  adapted=old.replace('"18 1 0"','"19 1 0"').replace('reference/cargo-1.6.7/operations.gz','reference/cargo-087-1.6.11/operations.gz');p=B/'cargo112-boundary.cpp';p.write_text(adapted)
  (Q/'cargo-adaptation.json').write_text(json.dumps(dict(original_sha256=sha(original),generated_sha256=sha(p),changes=['Corpus path redirected to unchanged original1.6.11 cargo087 dataset, as087 wrapper.','Only invalid ordinal18 changed to first invalid19 after catalogue107. All corpus cases/other assertions unchanged.']),indent=2)+'\n')
 flags=f[:];libs=['-lz']
 if mode.startswith('sdl'):
  flags[1]='-O0';flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
  if mode=='sdl-san':E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1' # external Mesa/DBus teardown, CPU LSan remains ON
 run(name+'-build',['g++',*flags,'-I',R/'tests',p,'-o',B/name,*libs]);out=run(name+'-run',(['xvfb-run','-a'] if mode.startswith('sdl') else [])+[B/name,*args],marker)
 records[-1]['binary_sha256']=sha(B/name)
# Screenshots are losslessly compressed with originals byte-reconstructible;
# final cleanup must archive any raw unique evidence before retiring it.
if mode.startswith('sdl'):
 from PIL import Image
 images={}
 for p in Q.glob('*.bmp'):
  out=p.with_suffix('.png');Image.open(p).save(out);images[p.name]=dict(source_sha256=sha(p),png=out.name,png_sha256=sha(out))
 (Q/'images.json').write_text(json.dumps(images,indent=2)+'\n')
assert inputs=={str(p.relative_to(R)):sha(p) for d in ('src','tests') for p in (R/d).rglob('*') if p.is_file()},'Inputs changed during QA'
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,records=records,inputs_sha256=sha(Q/'inputs.json'),scope='Actual returned ground cargo/recovery/current Session + IO and scene. CPU ASanUBSanLSan if instrumented; SDL ASanUBSan external teardown LSan OFF. No fullgame/newplayable/hardware claim.'),indent=2)+'\n');print('GROUND_CARGO112_'+mode.upper()+'_PASS=1',flush=True)
