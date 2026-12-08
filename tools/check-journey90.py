#!/usr/bin/env python3
"""090 risk-scaled origin return integration; each result and time journaled before assertions."""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__);p.add_argument('mode',choices=['native','i686','sanitizers','sanitizers-i686','extracted']);p.add_argument('--timeout',type=int,default=900);a=p.parse_args();assert 1<=a.timeout<=1800
Q=R/'qa'/('validation90-'+a.mode);Q.mkdir(parents=True,exist_ok=True)
E=os.environ.copy();E.update(LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true',ASAN_OPTIONS='detect_leaks=0:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'))
flags=['-std=c++17','-O1','-g0','-ffp-contract=off']
if 'i686' in a.mode:
 flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse'];E['PKG_CONFIG_LIBDIR']='/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig'
if 'sanitizers' in a.mode:
 flags[flags.index('-O1')]='-O0';flags+=['--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768','-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],env=E,text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],env=E,text=True).split()+['-lz']
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
manifest=json.loads((R/'reference/ship-flight-1.6.11/manifest.json').read_text())
for n,h in manifest['files'].items():assert sha(R/'reference/ship-flight-1.6.11'/n)==h
records=[]
def run(cmd,name,gui=False,leak=False):
 cmd=list(map(str,cmd));actual=['xvfb-run','-a',*cmd] if gui else cmd;env=E.copy()
 if leak:env['ASAN_OPTIONS']='detect_leaks=1:halt_on_error=1'
 t=time.monotonic()
 try:r=subprocess.run(actual,cwd=R,env=env,capture_output=True,text=True,timeout=a.timeout)
 except subprocess.TimeoutExpired as ex:
  txt=lambda x:x.decode(errors='replace') if isinstance(x,bytes) else x or ''
  r=subprocess.CompletedProcess(actual,124,txt(ex.stdout),txt(ex.stderr)+'TIMEOUT after '+str(a.timeout)+' seconds\n')
 (Q/(name+'.log')).write_text(r.stdout);(Q/(name+'-stderr.log')).write_text(r.stderr)
 records.append(dict(name=name,command=actual,returncode=r.returncode,seconds=time.monotonic()-t,stdout=r.stdout,stderr=r.stderr));(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n')
 print(name,'rc='+str(r.returncode),flush=True);print(r.stdout,flush=True)
 assert r.returncode==0,(name,r.stdout[-2000:],r.stderr[-4000:]);assert not r.stderr,(name,r.stderr[-3000:]);return r.stdout
def build(src,name,gui=False):
 b=Q/name;run(['g++',*flags,*(cf if gui else []),R/src,'-o',b,*(libs if gui else ['-lz'])],name+'-build');return b
evidence=Q/('evidence-'+str(os.getpid()));evidence.mkdir()
b=build('tests/return90_tests.cpp','return90');s=run([b],'return90-run',leak='sanitizers' in a.mode);assert 'RETURN90_CPU_PASS' in s
if 'i686' in a.mode:assert 'pointerBits=32' in s
if a.mode!='sanitizers-i686':
 b=build('tests/journey90_tests.cpp','journey90',True);s=run([b,evidence],'journey90-run',True);assert 'JOURNEY90_SDL_GL_PASS' in s
if a.mode=='native':
 for src,name,gui in [('tests/reactor89_tests.cpp','reactor89',False),('tests/journey89_tests.cpp','reactor89-panel',True),('tests/journey78_tests.cpp','journey78',False),('tests/journey87_tests.cpp','primary87',True),('tests/flight73_tests.cpp','flight73-oracle',False)]:
  b=build(src,name,gui);s=run([b,evidence/name] if gui else [b],name+'-run',gui)
 # Compile the actual application translation unit for the changed headers too.
 run(['g++',*flags,*cf,'-fsyntax-only',R/'src/main.cpp'],'fullapp-syntax')
paths=['src/'+n for n in ['return_flight.hpp','journey.hpp','journey_archive.hpp','journey_repository.hpp','journey_controller.hpp','journey_panel.hpp','journey_visual.hpp','journey_audio.hpp','journey_host.hpp','journey_slots.hpp']]+['tests/return90_support.hpp','tests/return90_tests.cpp','tests/journey90_tests.cpp','tools/check-journey90.py']
(Q/'results.json').write_text(json.dumps(dict(mode=a.mode,status='PASS',flags=flags,sources={n:sha(R/n) for n in paths},records=records,selection='ReturnCPU all4 LSanON64/32; newSDL64/32/san64; immediate089CPU+SDL and archive078+principal087once native; fixed originalflight073oracle; fullApp syntax; no sanSDL32'),indent=2)+'\n')
print('JOURNEY90_'+a.mode.upper().replace('-','_')+'_PASS=1',flush=True)
