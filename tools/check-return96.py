#!/usr/bin/env python3
"""096 focused current returned reactor publication, real scene and direct regressions.
Serial builds; no full game/playable build. Original067 corpus is never regenerated.
"""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__);p.add_argument('mode',choices=['native','i686','sanitizers','extracted']);a=p.parse_args()
Q=R/'qa'/('validation96-'+a.mode);Q.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
D=R/'reference/reactor-1.6.11';m=json.loads((D/'manifest.json').read_text())
for n,h in m['files'].items():assert sha(D/n)==h,n
for n,h in m['source'].items():assert sha(R/'reference/original-1.6.11/src/game'/n)==h,n
flags=['-std=c++17','-O1','-g0','-ffp-contract=off'];E=os.environ.copy();E.update(LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'))
if a.mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if a.mode=='sanitizers':flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
records=[]
def run(cmd,name,gui=False):
 cmd=list(map(str,cmd));actual=['xvfb-run','-a',*cmd]if gui else cmd;t=time.monotonic();out=subprocess.run(actual,cwd=R,env=E,capture_output=True,text=True,timeout=240)
 (Q/(name+'.log')).write_text(out.stdout);(Q/(name+'-stderr.log')).write_text(out.stderr);records.append(dict(name=name,command=actual,returncode=out.returncode,seconds=round(time.monotonic()-t,3)))
 (Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,'rc='+str(out.returncode),out.stdout,flush=True);assert out.returncode==0 and not out.stderr,(name,out.stdout[-2000:],out.stderr[-4000:]);return out.stdout

def cpu(test,name,small=False):
 b=Q/name;run(['g++',*flags,R/('tests/'+test+'.cpp'),'-o',b,'-lz'],name+'-build');out=run([b,*(['--small']if small else [])],name+'-run');assert 'PASS'in out;return out
out=cpu('return96_tests','cpu',a.mode in ['i686','sanitizers','extracted']);assert 'RETURN96_CPU_PASS'in out
if a.mode=='i686':assert 'pointerBits=32'in out
if a.mode=='native':
 cpu('reactor67_tests','oracle');cpu('reactor89_tests','station-regression');cpu('return93_tests','cargo-regression')
if a.mode in ['native','sanitizers']:
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 for test,name in ([('journey96_tests','sdl'),('journey89_tests','station-sdl'),('journey93_tests','cargo-sdl')]if a.mode=='native'else [('journey96_tests','sdl')]):
  sdlflags=[('-O0'if f=='-O1'and a.mode=='sanitizers'else f)for f in flags]
  if a.mode=='sanitizers':sdlflags+=['--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
  b=Q/name;run(['g++',*sdlflags,*cf,R/('tests/'+test+'.cpp'),'-o',b,*libs],name+'-build')
  # Mesa/Xlib process-global allocations are outside the owner leak contract.
  if a.mode=='sanitizers':E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1'
  out=run([b,Q/'evidence'],name+'-run',True);assert 'SDL_GL_PASS'in out
paths=['src/yard_session.hpp','src/station_expedition.hpp','src/return_flight.hpp','src/journey.hpp','src/journey_controller.hpp','src/journey_panel.hpp','src/build_identity.hpp','tests/return96_support.hpp','tests/return96_tests.cpp','tests/journey96_tests.cpp','tools/check-return96.py']
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=a.mode,sources={n:sha(R/n)for n in paths},records=records,scope='Current returned reactor install/recharge and staged live/origin/held, actualSDL64 keyboard/mouse/virtualpad; native original067 and immediate089/093 regressions; compactCPU i686/ASanUBSanLSan64, affectedSDL ASanUBSan64 LSanOFF for Mesa. No fullgame or unrelated codec history.'),indent=2)+'\n')
print('RETURN96_'+a.mode.upper()+'_PASS=1',flush=True)
