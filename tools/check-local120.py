#!/usr/bin/env python3
"""Focused extended natural navigation ownership/archive + actual PC host QA."""
from pathlib import Path
import os,sys,subprocess,json,hashlib,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];assert mode in ('native','i686','sanitizers','sdl','sdl-san','extracted')
Q=R/'qa/evidence120'/mode;Q.mkdir(parents=True,exist_ok=True);B=Path.home()/'.cache/local120'/mode;B.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/local-118','reference/fresh-117')for p in (R/d).rglob('*')if p.is_file()};(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n')
for d in ('local-118','fresh-117'):
 p=json.loads((R/'reference'/d/'provenance.json').read_text());assert sha(R/'reference'/d/'oracle.json')==p['oracle_sha256']
 for n,h in p.get('originals',{p.get('original',''):p.get('original_sha256','')}).items():assert sha(R/n)==h
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',PYTHONDONTWRITEBYTECODE='1')
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=2','--param=ggc-min-heapsize=8192'];libs=['-lz']
if mode in ('native','i686','extracted'):flags[1]='-O1'
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','sdl-san'):flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
cases=[('local120','local120_tests.cpp',[],'LOCAL120_CPU_PASS')]
if mode.startswith('sdl'):
 E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1';flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split();cases=[('local120','local120_sdl_tests.cpp',[Q/'host120'],'LOCAL120_SDL_PASS'),('title119','title119_app_tests.cpp',[Q/'title119'],'TITLE119_APP_PASS')]
records=[]
def run(name,cmd,marker=None):
 cmd=list(map(str,cmd));start=time.monotonic();p=subprocess.run(cmd,cwd=R,env=E,capture_output=True,text=True,timeout=1800);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);records.append(dict(name=name,command=cmd,returncode=p.returncode,seconds=round(time.monotonic()-start,3)));(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-1200:],p.stderr[-1500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.stdout[-2000:],p.stderr[-2500:]);assert not marker or marker in p.stdout
for name,file,args,marker in cases:
 binary=B/name;run(name+'-build',['g++',*flags,R/'tests'/file,'-o',binary,*libs]);run(name+'-run',(['xvfb-run','-a']if mode.startswith('sdl')else [])+[binary,*args],marker)
if mode.startswith('sdl'):
 from PIL import Image
 for p in Q.rglob('*.bmp'):Image.open(p).save(p.with_suffix('.png'))
assert inputs=={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/local-118','reference/fresh-117')for p in (R/d).rglob('*')if p.is_file()},'QA inputs changed'
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,records=records,inputs_sha256=sha(Q/'inputs.json'),scope='Current paid peaceful natural same-system leg, full inert environments/portable book/current Session; canonical Journey7 pending/consumed-item portable book, legacy1to6 consumer; typed held relink then strict existing revisit. CPU sampled OOM/IO/stale/corrupt rollback/real paid suit/physical landing EVA mining revisits/station. SDL actual host PC mouse/keyboard/virtualpad/focus/confirm/timed transit/F5/resume plus normal title119 immediate consumer. No fullgame or physical hardware claim. CPU LSan ON; SDL LSan OFF external driver teardown.'),indent=2)+'\n');print('LOCAL120_'+mode.upper()+'_PASS=1',flush=True)
