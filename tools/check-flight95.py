#!/usr/bin/env python3
"""095 focused flight art validation. Serial builds; no game/playable compilation.
Native: independent CPU art oracle + actual affected SDL scene.
i686/sanitizers: compact CPU raster oracle only, not unrelated ownership/IO suites.
"""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__);p.add_argument('mode',choices=['native','i686','sanitizers','extracted']);a=p.parse_args()
Q=R/'qa'/('validation95-'+a.mode);Q.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
D=R/'reference/flight-art-095';m=json.loads((D/'manifest.json').read_text())
for n,h in m['files'].items():assert sha(D/n)==h,n
for n,h in m['source'].items():assert sha(R/'reference/original-1.6.11/src/game'/n)==h,n
assert m['cases']==275 and all(m['cabinEquivalence'].values())
flags=['-std=c++17','-O1','-g0','-ffp-contract=off'];E=os.environ.copy();E.update(LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'))
if a.mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if a.mode=='sanitizers':flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
records=[]
def run(cmd,name,gui=False):
 cmd=list(map(str,cmd));actual=['xvfb-run','-a',*cmd]if gui else cmd;t=time.monotonic();out=subprocess.run(actual,cwd=R,env=E,capture_output=True,text=True,timeout=240)
 (Q/(name+'.log')).write_text(out.stdout);(Q/(name+'-stderr.log')).write_text(out.stderr);records.append(dict(name=name,command=actual,returncode=out.returncode,seconds=round(time.monotonic()-t,3)))
 (Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,'rc='+str(out.returncode),out.stdout,flush=True);assert out.returncode==0 and not out.stderr,(name,out.stdout[-2000:],out.stderr[-4000:]);return out.stdout
b=Q/'flight-art95';run(['g++',*flags,R/'tests/flight_art95_tests.cpp','-o',b,'-lz'],'cpu-build');out=run([b],'cpu-run');assert 'FLIGHT_ART95_CPU_PASS checks=650 cases=275' in out
if a.mode=='i686':assert 'pointerBits=32'in out
if a.mode=='native':
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz'];b=Q/'journey95';run(['g++',*flags,*cf,R/'tests/journey95_tests.cpp','-o',b,*libs],'sdl-build');out=run([b,Q/'evidence'],'sdl-run',True);assert 'JOURNEY95_SDL_GL_PASS checks=207'in out
paths=['src/ship_flight_art.hpp','src/ship_cabin.hpp','src/journey_visual.hpp','src/journey_host.hpp','src/build_identity.hpp','tests/flight_art95_tests.cpp','tests/journey95_tests.cpp','tools/export_flight_art95.cjs','tools/check-flight95.py']
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=a.mode,sources={n:sha(R/n) for n in paths},records=records,scope='Independent original275art650checks; actual affectedScene207native only. i686 and ASan/UBSan/LSan64 compactCPU raster checks; no sanSDL/32san/fullhistory/economy/copy/Appgame build.'),indent=2)+'\n')
print('FLIGHT95_'+a.mode.upper()+'_PASS=1',flush=True)
