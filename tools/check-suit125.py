#!/usr/bin/env python3
"""Focused125: private suit art + unchanged immediate consumers, not a release build."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];scratch=Path(sys.argv[2]).resolve()
if mode not in ('cpu','sdl','smoke') or scratch.is_relative_to(R):raise RuntimeError('Invalid isolated run')
plan=json.loads((R/'rounds/000125-traje.json').read_text());allowed=set(plan['changes'])
changed=subprocess.check_output(['git','diff','--name-only','ronda-124','--'],cwd=R,text=True).splitlines()
if set(changed)-allowed-{plan['closure']}:raise RuntimeError('Undeclared124 baseline change: '+str(changed))
retained=allowed.copy()
for prior in ('000123-ambiente.json','000124-superficie.json'):retained.update(json.loads((R/'rounds'/prior).read_text())['changes'])
for name,expected in json.loads((R/'qa/frozen122.json').read_text()).items():
 if name not in retained and hashlib.sha256((R/name).read_bytes()).hexdigest()!=expected:raise RuntimeError('Historical byte change: '+name)
print('BASELINE124_AND_FROZEN122_EXCEPT_DECLARED_CHANGES_PASS',flush=True)
env=os.environ.copy();env.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1')
runtime=scratch/'runtime125';runtime.mkdir(mode=0o700,exist_ok=True);env['XDG_RUNTIME_DIR']=str(runtime)
def run(argv):
 start=time.monotonic();p=subprocess.run(list(map(str,argv)),cwd=R,env=env,capture_output=True,text=True,timeout=700)
 print(p.stdout,end='',flush=True);print('ELAPSED_SECONDS',round(time.monotonic()-start,3),'COMMAND',Path(str(argv[0])).name,flush=True)
 if p.returncode or p.stderr:raise RuntimeError('125 failure return='+str(p.returncode)+'\n'+p.stderr)
def build(source,name,sdl=False):
 flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384'];libs=['-lz']
 if sdl:
  flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
 binary=scratch/name;run(['g++',*flags,R/'tests'/source,'-o',binary,*libs]);return binary
if mode=='cpu':
 run([build('surface_fx124_tests.cpp','surface124-regression')])
 run([build('suit125_tests.cpp','suit125-cpu')])
elif mode=='sdl':
 for source,name in (('environment123_sdl_tests.cpp','environment123'),('surface_fx124_sdl_tests.cpp','surface124'),('suit125_sdl_tests.cpp','suit125')):
  binary=build(source,name,True);run(['xvfb-run','-a',binary,scratch/(name+'-profile')])
else:
 binary=scratch/'suit125'
 if not binary.is_file():raise RuntimeError('Smoke needs build in this same new scratch')
 run(['xvfb-run','-a',binary,scratch/'smoke125-profile','--smoke'])
