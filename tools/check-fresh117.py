#!/usr/bin/env python3
"""117 Serial focused build/run per risk; no full game distribution, source mutation or network."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1]if len(sys.argv)>1 else 'native';assert mode in ('native','i686','sanitizers','sdl','sdl-san','extracted')
Q=R/'qa/evidence117'/mode;Q.mkdir(parents=True,exist_ok=True);B=Path.home()/'.cache/fresh117'/mode;B.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/fresh-117')for p in(R/d).rglob('*')if p.is_file()};(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n')
# The App generation recipe is a lexical move, not another competing generator.
old=(R/'qa/before117/src/main.cpp').read_text();a=old.index('  void newGame() {');b=old.index('    installPlanet(',a);body=old[old.index('    generation::Options options;',a):b]
new=(R/'src/surface_new_game.hpp').read_text();current=new[new.index('  generation::Options options;'):new.index('  return {std::move(planet)')]
assert ''.join(body.split())==''.join(current.split()),'Fresh recipe drift from116 App'
(Q/'shared-generator-proof.json').write_text(json.dumps(dict(status='EXACT_RECIPE_TOKENS_PASS',before_sha256=sha(R/'qa/before117/src/main.cpp'),new_header_sha256=sha(R/'src/surface_new_game.hpp'),normalization='Whitespace only; complete generation body before prior installPlanet. Actual App consumer also compiled/run in SDL matrix.'),indent=2)+'\n')
provenance=json.loads((R/'reference/fresh-117/provenance.json').read_text());assert sha(R/'reference/fresh-117/oracle.json')==provenance['oracle_sha256']
for n,h in provenance['originals'].items():assert sha(R/n)==h,n
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',PYTHONDONTWRITEBYTECODE='1')
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','sdl-san'):flags[1]='-O0';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
records=[]
def run(name,cmd,marker=None):
 cmd=list(map(str,cmd));started=time.monotonic();p=subprocess.run(cmd,cwd=R,env=E,capture_output=True,text=True,timeout=1500);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);rec=dict(name=name,command=cmd,returncode=p.returncode,seconds=round(time.monotonic()-started,3));records.append(rec);(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-900:],p.stderr[-2500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.stdout[-2000:],p.stderr[-2000:]);assert not marker or marker in p.stdout;return rec
cases=[('cpu117','fresh117_tests.cpp',[]if mode=='native'else ['--small'],'FRESH117_CPU_PASS')]
if mode.startswith('sdl'):
 flags[1]='-O0';flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split()
 cases=[('sdl117','fresh117_sdl_tests.cpp',[Q/'manager117'],'FRESH117_SDL_PASS'),('sdl116','initial_import116_sdl_tests.cpp',[Q/'manager116-regression'],'INITIAL_IMPORT116_SDL_PASS'),('app117','fresh117_app_tests.cpp',[Q/'app117'],'FRESH117_APP_PASS'),('app115','geodes115_app_tests.cpp',[Q/'app115-regression'],'GEODES115_APP_PASS')]
 if mode=='sdl-san':E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1' # External Mesa/DBus teardown only. CPU LSan stays ON.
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
assert inputs=={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/fresh-117')for p in(R/d).rglob('*')if p.is_file()},'Inputs changed during matrix'
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,records=records,inputs_sha256=sha(Q/'inputs.json'),scope='Guide1.6.14 unchanged. Shared complete oldApp recipe; fresh catalogue origin to active Journey5 BEFORE first publication. Real generator/all persistent App fields, seven local+eleven selected recipe cases; original41 catalogue identity oracle; private slots/no-overwrite/faults/races/sampledOOM. Actual SDL keyboard/mouse/mappedRB/focus/resize/seed/refusals/cancel/hostF5/resume, real fresh moon; immediate116 import/copy/bank/IO and actual115App natural geology regressions. No interbody travel/multisurface campaign/newcodec/newplayable/physicalhardware claim.'),indent=2)+'\n');print('FRESH117_'+mode.upper()+'_PASS=1',flush=True)
