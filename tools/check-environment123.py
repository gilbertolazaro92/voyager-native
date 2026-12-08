#!/usr/bin/env python3
"""Focused123 only: CPU projection, actual SDL host and separate load/save smoke. No fullgame."""
from pathlib import Path
import os,subprocess,sys
R=Path(__file__).resolve().parents[1]
mode=sys.argv[1];scratch=Path(sys.argv[2]).resolve()
if mode not in ('cpu','sdl','smoke') or scratch.is_relative_to(R):raise RuntimeError('Invalid isolated test run')
# Existing frozen history is checked read-only, except the explicitly versioned source changes.
import json,hashlib
plan=json.loads((R/'rounds/000123-ambiente.json').read_text());allowed=set(plan['changes'])
frozen=json.loads((R/'qa/frozen122.json').read_text())
for name,expected in frozen.items():
 if name not in allowed and hashlib.sha256((R/name).read_bytes()).hexdigest()!=expected:raise RuntimeError('Historical byte change: '+name)
print('FROZEN122_RETAINED_EXCEPT_DECLARED_SOURCE_CHANGES_PASS',flush=True)
env=os.environ.copy();env.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1')
runtime=scratch/'runtime123'
if not runtime.exists():runtime.mkdir(mode=0o700)
env['XDG_RUNTIME_DIR']=str(runtime)
def run(argv):
 p=subprocess.run(list(map(str,argv)),cwd=R,env=env,capture_output=True,text=True,timeout=600)
 print(p.stdout,end='',flush=True)
 if p.returncode or p.stderr:raise RuntimeError('123 failed '+str(argv[0])+' return='+str(p.returncode)+'\n'+p.stderr)
if mode!='smoke':
 file=R/'tests'/('environment123_tests.cpp'if mode=='cpu'else'environment123_sdl_tests.cpp');binary=scratch/('environment123-'+mode)
 flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384'];libs=['-lz']
 if mode=='sdl':
  flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
 run(['g++',*flags,file,'-o',binary,*libs])
 run([binary]if mode=='cpu'else['xvfb-run','-a',binary,scratch/'sdl-profile123'])
else:
 binary=scratch/'environment123-sdl'
 if not binary.is_file():raise RuntimeError('No reuse of another build: focusedSDL must run first in this same new scratch')
 run(['xvfb-run','-a',binary,scratch/'smoke-profile123','--smoke'])
