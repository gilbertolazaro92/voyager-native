#!/usr/bin/env python3
"""088 risk-scaled runners: focused CPU all architectures; actual SDL focused on 64/32/ASan64; unchanged087 primary regression once."""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__);p.add_argument('mode',choices=['native','i686','sanitizers','sanitizers-i686','extracted']);p.add_argument('--resume-native',action='store_true',help='Only recover known successful088 native logs after runner-token error; source timestamps/binaries verified.');a=p.parse_args();assert not a.resume_native or a.mode=='native'
Q=R/'qa'/('validation88-'+a.mode);Q.mkdir(parents=True,exist_ok=True)
E=os.environ.copy();E.update(LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true',ASAN_OPTIONS='detect_leaks=0:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'))
flags=['-std=c++17','-O1','-g0','-ffp-contract=off']
if 'i686' in a.mode:
 flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse'];E['PKG_CONFIG_LIBDIR']='/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig'
if 'sanitizers' in a.mode:
 flags[flags.index('-O1')]='-O0';flags+=['--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768','-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],env=E,text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],env=E,text=True).split()+['-lz']
old=(R/'tests/journey82_tests.cpp').read_text();shared=(R/'tests/journey88_sdl_support.hpp').read_text();assert shared.split('\n',2)[2]==old[:old.index('struct Deck82')]
proof=json.loads((R/'reference/cargo-087-1.6.11/report.json').read_text())
assert hashlib.sha256((R/'reference/cargo-087-1.6.11/operations.gz').read_bytes()).hexdigest()==proof['sha256']
for n,h in proof['source_sha256'].items():assert hashlib.sha256((R/'reference/original-1.6.11/src/game'/n).read_bytes()).hexdigest()==h
records=[]
def run(cmd,name,gui=False,leak=False):
 cmd=list(map(str,cmd))
 if a.resume_native and (Q/(name+'.log')).exists() and (Q/(name+'-stderr.log')).exists():
  out=(Q/(name+'.log')).read_text();err=(Q/(name+'-stderr.log')).read_text();assert not err,(name,err)
  if name.endswith('-build'):
   b=Path(cmd[cmd.index('-o')+1]);assert not out and b.is_file()
   assert max(p.stat().st_mtime_ns for d in ['src','tests'] for p in (R/d).rglob('*') if p.is_file())<=b.stat().st_mtime_ns
  else:
   tokens={'station88-run':'STATION88_CPU_PASS','journey88-run':'JOURNEY88_SDL_GL_PASS','primary87-run':'JOURNEY87_SDL_GL_PASS','oracle87-run':'PASS 230990 cargo checks'}
   assert tokens[name] in out,name
  records.append(dict(name=name,command=cmd,returncode=0,seconds=None,stdout=out,stderr=err,recovered='Existing successful logs/binary; all source+test mtimes predate binary. No rerun, duration not recovered.'))
  print(name,'RECOVERED_NO_REPEAT',out[-550:],flush=True);return out
 actual=['xvfb-run','-a',*cmd] if gui else cmd;env=E.copy()
 if leak:env['ASAN_OPTIONS']='detect_leaks=1:halt_on_error=1'
 t=time.monotonic();r=subprocess.run(actual,cwd=R,env=env,capture_output=True,text=True,timeout=900)
 (Q/(name+'.log')).write_text(r.stdout);(Q/(name+'-stderr.log')).write_text(r.stderr)
 records.append(dict(name=name,command=actual,returncode=r.returncode,seconds=time.monotonic()-t,stdout=r.stdout,stderr=r.stderr))
 (Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n')
 print(name,'rc='+str(r.returncode),r.stdout[-550:],flush=True)
 assert r.returncode==0,(name,r.stdout[-2000:],r.stderr[-4000:]);assert not r.stderr,(name,r.stderr[-3000:]);return r.stdout
def build(src,name,gui=False):
 b=Q/name;run(['g++',*flags,*(cf if gui else []),R/src,'-o',b,*(libs if gui else ['-lz'])],name+'-build');return b
evidence=Q/('evidence-'+str(os.getpid()));evidence.mkdir()
b=build('tests/station88_tests.cpp','station88');s=run([b],'station88-run',leak='sanitizers' in a.mode);assert 'STATION88_CPU_PASS' in s
if 'i686' in a.mode:assert 'pointerBits=32' in s
if a.mode!='sanitizers-i686':
 b=build('tests/journey88_tests.cpp','journey88',True);s=run([b,evidence],'journey88-run',True);assert 'JOURNEY88_SDL_GL_PASS' in s
if a.mode=='native':
 b=build('tests/journey87_tests.cpp','primary87',True);s=run([b,evidence/'primary87'],'primary87-run',True);assert 'JOURNEY87_SDL_GL_PASS' in s and 'JOURNEY82_SDL_GL_PASS' in s
 b=build('tests/cargo87_oracle_tests.cpp','oracle87');assert 'PASS 230990 cargo checks' in run([b],'oracle87-run')
 for src,name in [('tests/session70_tests.cpp','session70'),('tests/station76_tests.cpp','station76')]:
  b=build(src,name);run([b],name+'-run')
paths=['src/'+n for n in ['cargo_command.hpp','surface_flight_owner.hpp','yard_workshop.hpp','yard_session.hpp','station_expedition.hpp','journey.hpp','journey_controller.hpp','journey_panel.hpp','journey_scene.hpp']]+['tests/station88_support.hpp','tests/station88_tests.cpp','tests/journey88_tests.cpp','tests/journey88_sdl_support.hpp','tools/check-journey88.py']
(Q/'results.json').write_text(json.dumps(dict(mode=a.mode,status='PASS',flags=flags,sources={n:hashlib.sha256((R/n).read_bytes()).hexdigest() for n in paths},records=records,selection='Focused CPU with IO/conservation all4; focused SDL64/32/san64, historical087+082 once native; no fullApp build. GL LSan externalOFF; CPU LSanON sanitizer modes.'),indent=2)+'\n')
print('JOURNEY88_'+a.mode.upper().replace('-','_')+'_PASS=1',flush=True)
