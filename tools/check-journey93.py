#!/usr/bin/env python3
"""093 current resource transactions at the actual returned landed cabin.
No game/App compilation, no full historical regression, no automatic remote calls.
"""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('mode',choices=['native','i686','sanitizers','sanitizers-i686','extracted'])
a=p.parse_args();Q=R/'qa'/('validation93-'+a.mode);Q.mkdir(parents=True,exist_ok=True)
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
b=Q/'return93'
run(['g++',*flags,R/'tests/return93_tests.cpp','-o',b,'-lz'],'cpu-build')
s=run([b,*(['--small'] if a.mode in ['sanitizers-i686','extracted'] else [])],'cpu-run');assert 'RETURN93_CPU_PASS' in s
if 'i686' in a.mode:assert 'pointerBits=32' in s
if a.mode in ['native','sanitizers']:
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],env=E,text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],env=E,text=True).split()+['-lz']
 b=Q/'journey93';run(['g++',*flags,*cf,R/'tests/journey93_tests.cpp','-o',b,*libs],'sdl-build')
 s=run([b,Q/'evidence'],'sdl-run',True);assert 'JOURNEY93_SDL_GL_PASS' in s
 if a.mode=='native':
  b=Q/'station88';run(['g++',*flags,R/'tests/station88_tests.cpp','-o',b,'-lz'],'station-regression-build');assert 'STATION88_CPU_PASS' in run([b],'station-regression-run')
  b=Q/'journey88';run(['g++',*flags,*cf,R/'tests/journey88_tests.cpp','-o',b,*libs],'station-sdl-build');assert 'JOURNEY88_SDL_GL_PASS' in run([b,Q/'station-evidence'],'station-sdl-run',True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
paths=['src/'+n for n in ['return_flight.hpp','station_expedition.hpp','yard_session.hpp','journey.hpp','journey_controller.hpp','journey_scene.hpp','journey_panel.hpp','journey_visual.hpp']]+['tests/return93_support.hpp','tests/return93_tests.cpp','tests/journey93_tests.cpp','tools/check-journey93.py']
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=a.mode,sources={n:sha(R/n) for n in paths},records=records,game_compilation='NOT_RUN_USER_BUILDS',selection='Actual returned cabin current stock: all operation geometry guards, conservation, complete resource/tool/history unchanged, Journey2 persistence and IO recovery64/32/san64; singledecode owner32san; actualSDL64/san64; immediate station CPU+SDL regression once native. No full history/gamebuild.'),indent=2)+'\n')
print('JOURNEY93_'+a.mode.upper().replace('-','_')+'_PASS=1',flush=True)
