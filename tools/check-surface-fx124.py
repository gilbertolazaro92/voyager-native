#!/usr/bin/env python3
"""Proportional124 QA. Includes unchanged123 CPU/SDL assertions; no playable/matrix."""
from pathlib import Path
import hashlib,json,os,subprocess,sys
R=Path(__file__).resolve().parents[1]
mode=sys.argv[1];scratch=Path(sys.argv[2]).resolve()
if mode not in ('cpu','sdl','smoke') or scratch.is_relative_to(R):raise RuntimeError('Invalid isolated run')
plan=json.loads((R/'rounds/000124-superficie.json').read_text());allowed=set(plan['changes'])
# Preserve both baseline123 tracked bytes and frozen122 history, with only declared changes.
changed=subprocess.check_output(['git','diff','--name-only','ronda-123','--'],cwd=R,text=True).splitlines()
if set(changed)-allowed-{plan['closure']}:raise RuntimeError('Undeclared baseline123 edits: '+str(changed))
prior=json.loads((R/'rounds/000123-ambiente.json').read_text())
for name,expected in json.loads((R/'qa/frozen122.json').read_text()).items():
 if name not in allowed|set(prior['changes']) and hashlib.sha256((R/name).read_bytes()).hexdigest()!=expected:raise RuntimeError('Historical byte change: '+name)
print('BASELINE123_AND_FROZEN122_EXCEPT_DECLARED_CHANGES_PASS',flush=True)
env=os.environ.copy();env.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1')
runtime=scratch/'runtime124';runtime.mkdir(mode=0o700,exist_ok=True);env['XDG_RUNTIME_DIR']=str(runtime)
def run(argv):
 p=subprocess.run(list(map(str,argv)),cwd=R,env=env,capture_output=True,text=True,timeout=700)
 print(p.stdout,end='',flush=True)
 if p.returncode or p.stderr:raise RuntimeError('124 QA failure '+str(argv[0])+' return='+str(p.returncode)+'\n'+p.stderr)
def build(source,name,sdl=False):
 flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384'];libs=['-lz']
 if sdl:
  flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
 binary=scratch/name;run(['g++',*flags,R/'tests'/source,'-o',binary,*libs]);return binary
if mode=='cpu':run([build('surface_fx124_tests.cpp','surface124-cpu')])
elif mode=='sdl':
 # Previous consumer compiles verbatim, with unchanged keyboard/mouse/virtualpad/focus/
 # modal/lamp/Return/resize/F5 assertions. Do NOT call its frozen-source runner123.
 old=build('environment123_sdl_tests.cpp','environment123-regression',True)
 run(['xvfb-run','-a',old,scratch/'regression123-profile'])
 binary=build('surface_fx124_sdl_tests.cpp','surface124-sdl',True)
 run(['xvfb-run','-a',binary,scratch/'surface124-profile'])
else:
 binary=scratch/'surface124-sdl'
 if not binary.is_file():raise RuntimeError('Smoke requires SDL build in this same fresh scratch')
 run(['xvfb-run','-a',binary,scratch/'smoke124-profile','--smoke'])
