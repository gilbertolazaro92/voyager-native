#!/usr/bin/env python3
"""094 repeat actual local expeditions, boundedJourney3, current resource continuity.
No game/App compilation, no full historical regression, no automatic remote calls.
"""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('mode',choices=['native','i686','sanitizers','sanitizers-i686','extracted'])
a=p.parse_args();Q=R/'qa'/('validation94-'+a.mode);Q.mkdir(parents=True,exist_ok=True)
E=os.environ.copy();E.update(LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'))
flags=['-std=c++17','-O1','-g0','-ffp-contract=off']
if 'i686' in a.mode:
 flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse'];E['PKG_CONFIG_LIBDIR']='/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig'
if 'sanitizers' in a.mode or a.mode=='sanitizers-i686':
 flags[flags.index('-O1')]='-O0';flags+=['--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768','-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
records=[]
def run(cmd,name,gui=False):
 actual=['xvfb-run','-a',*map(str,cmd)] if gui else list(map(str,cmd));env=E.copy()
 if gui:env['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1'
 start=time.monotonic()
 try:r=subprocess.run(actual,cwd=R,env=env,capture_output=True,text=True,timeout=240)
 except subprocess.TimeoutExpired as e:
  text=lambda x:x.decode(errors='replace') if isinstance(x,bytes) else x or ''
  r=subprocess.CompletedProcess(actual,124,text(e.stdout),text(e.stderr)+'TIMEOUT240s\n')
 (Q/(name+'.log')).write_text(r.stdout);(Q/(name+'-stderr.log')).write_text(r.stderr)
 records.append(dict(name=name,command=actual,returncode=r.returncode,seconds=round(time.monotonic()-start,3)))
 (Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n')
 print(name,'rc='+str(r.returncode),flush=True);print(r.stdout,flush=True)
 assert r.returncode==0,(name,r.stdout[-2000:],r.stderr[-4000:]);assert not r.stderr,(name,r.stderr[-4000:]);return r.stdout
b=Q/'repeat94'
run(['g++',*flags,R/'tests/repeat94_tests.cpp','-o',b,'-lz'],'cpu-build')
s=run([b,*(['--small'] if a.mode in ['sanitizers-i686','extracted'] else [])],'cpu-run');assert 'REPEAT94_CPU_PASS' in s
if 'i686' in a.mode:assert 'pointerBits=32' in s
if a.mode in ['native','sanitizers']:
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],env=E,text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],env=E,text=True).split()+['-lz']
 b=Q/'journey94';run(['g++',*flags,*cf,R/'tests/journey94_tests.cpp','-o',b,*libs],'sdl-build')
 s=run([b,Q/'evidence'],'sdl-run',True);assert 'JOURNEY94_SDL_GL_PASS' in s
 if a.mode=='native':
  for src,tag,token,gui in [('tests/return93_tests.cpp','cargo93','RETURN93_CPU_PASS',False),('tests/journey93_tests.cpp','cargo93-sdl','JOURNEY93_SDL_GL_PASS',True),('tests/journey_copy92_tests.cpp','copy92','JOURNEY_COPY92_CPU_PASS',False),('tests/journey92_tests.cpp','manager92','JOURNEY92_SDL_GL_PASS',True),('tests/journey_menu86_tests.cpp','menu86','JOURNEY86_APP_MENU_PASS',True)]:
   b=Q/tag;f=flags[:]
   if tag=='menu86':f[f.index('-O1')]='-O0';f+=['--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
   run(['g++',*f,*(cf if gui else []),R/src,'-o',b,*(libs if gui else ['-lz'])],tag+'-build')
   assert token in run([b,*([Q/(tag+'-evidence')] if gui else [])],tag+'-run',gui)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
paths=['src/'+n for n in ['build_identity.hpp','return_flight.hpp','station_archive.hpp','yard_session.hpp','journey.hpp','journey_archive.hpp','journey_repository.hpp','journey_controller.hpp','journey_panel.hpp','journey_visual.hpp','journey_slots.hpp','journey_host.hpp','journey_manager.hpp','main.cpp','frontend.hpp']]+['tests/repeat94_tests.cpp','tests/journey94_tests.cpp','tools/check-journey94.py']
identity=(R/'src/build_identity.hpp').read_text();assert '#define VY_PORT_VERSION "0.94.0"'in identity and '#define VY_BASE_VERSION "1.6.11"'in identity
for n in ['main.cpp','journey_host.hpp','journey_manager.hpp','frontend.hpp']:
 t=(R/'src'/n).read_text();assert '#include "build_identity.hpp"'in t,n
for n,old in [('main.cpp','Voyager Native 0.60 - base 1.6.7'),('journey_host.hpp','Voyager0.84'),('journey_manager.hpp','Voyager0.92')]:assert old not in (R/'src'/n).read_text()
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=a.mode,sources={n:sha(R/n) for n in paths},records=records,game_compilation='NO_NEW_PLAYABLE_USER_BUILDS; native existing fullApp menu harness compiled',selection='New repeat currentowner/save3/cancel/arrival/thirdcycle+IO/corruption+physicalfuel/paidstock/history; CPU64/32/san64, reducedowner32san; SDL64/san64. Immediate93cargo+92copy/manager+86Appmenu once native. No fullhistory/long32san/SDL32/gamebuild.'),indent=2)+'\n')
print('JOURNEY94_'+a.mode.upper().replace('-','_')+'_PASS=1',flush=True)
