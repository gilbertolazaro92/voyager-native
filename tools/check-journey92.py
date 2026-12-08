#!/usr/bin/env python3
"""092 completeJourney copies: tiny publication faults/races plus actual slot/manager consumers.
No game/App compilation, no full historical regression, no automatic remote calls.
"""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('mode',choices=['native','i686','sanitizers','io-i686','extracted'])
a=p.parse_args();Q=R/'qa'/('validation92-'+a.mode);Q.mkdir(parents=True,exist_ok=True)
E=os.environ.copy();E.update(LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'))
flags=['-std=c++17','-O1','-g0','-ffp-contract=off']
if 'i686' in a.mode:
 flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse'];E['PKG_CONFIG_LIBDIR']='/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig'
if 'sanitizers' in a.mode or a.mode=='io-i686':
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
b=Q/'record-copy92'
run(['g++',*flags,R/'tests/record_copy92_tests.cpp','-o',b],'helper-build')
s=run([b],'helper-run');assert 'RECORD_COPY92_PASS' in s
if 'i686' in a.mode:assert 'pointerBits=32' in s
# Sanitized32 covers the NEW bytes-only publication code, not repeated large
# unchanged world/codec graphs (090/091 timeouts remain explicit).
if a.mode!='io-i686':
 b=Q/'journey-copy92';run(['g++',*flags,R/'tests/journey_copy92_tests.cpp','-o',b,'-lz'],'joint-build')
 s=run([b,*(['--smoke'] if a.mode in ['sanitizers','extracted'] else [])],'joint-run');assert 'JOURNEY_COPY92_CPU_PASS' in s
if a.mode in ['native','sanitizers']:
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],env=E,text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],env=E,text=True).split()+['-lz']
 b=Q/'journey92';run(['g++',*flags,*cf,R/'tests/journey92_tests.cpp','-o',b,*libs],'sdl-build')
 s=run([b,Q/'evidence'],'sdl-run',True);assert 'JOURNEY92_SDL_GL_PASS' in s
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
paths=['src/record_copy.hpp','src/journey_slots.hpp','src/journey_manager.hpp','tests/record_copy92_tests.cpp','tests/journey_copy92_tests.cpp','tests/journey92_tests.cpp','tools/check-journey92.py']
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=a.mode,sources={n:sha(R/n) for n in paths},records=records,game_compilation='NOT_RUN_USER_BUILDS',selection='No-replace helper all5faults/post-syncuncertainty/races/aliases all4modes; completeJourney2 export/import and compatibility/stale/corrupt guards64/32normal, reducedjoint smoke64san; SDLmanager native/san64. No full history/longcodec32san.'),indent=2)+'\n')
print('JOURNEY92_'+a.mode.upper().replace('-','_')+'_PASS=1',flush=True)
