#!/usr/bin/env python3
"""128 proportional QA, original137 differential + native GL14 + actual Host."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];scratch=Path(sys.argv[2]).resolve()
if mode not in ('cpu','sdl','smoke') or scratch.is_relative_to(R):raise RuntimeError('Invalid QA mode/scratch')
plan=json.loads((R/'rounds/000128-solar.json').read_text());allowed=set(plan['changes'])
changed=set(subprocess.check_output(['git','diff','--name-only','ronda-127','--'],cwd=R,text=True).splitlines())
if changed-allowed-{plan['closure']}:raise RuntimeError('Undeclared baseline edits '+str(changed))
retained=allowed.copy()
for name in ('000123-ambiente.json','000124-superficie.json','000125-traje.json','000126-base137.json','000127-ficha.json'):retained.update(json.loads((R/'rounds'/name).read_text())['changes'])
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
for n,want in json.loads((R/'qa/frozen122.json').read_text()).items():
 if n not in retained and sha(R/n)!=want:raise RuntimeError('Historical bytes changed '+n)
source=R/'reference/solar137-source128';provenance=json.loads((R/'reference/solar137-128/provenance.json').read_text());delta=json.loads((R/'reference/BASE-137-DELTA-126.json').read_text());original={row['path']:row['new_sha256'] for row in delta['files']}
for n,want in provenance['source_sha256'].items():
 if sha(source/n)!=want or original[n]!=want:raise RuntimeError('Original137 mismatch '+n)
if json.loads((source/'package.json').read_text())['version']!='1.7.37' or sha(source/'package.json')!=original['package.json']:raise RuntimeError('Wrong original version')
print('BASELINE127_FROZEN122_ORIGINAL137_SHA_PASS',flush=True)
env=os.environ.copy();env.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1')
runtime=scratch/'runtime128';runtime.mkdir(mode=0o700,exist_ok=True);env['XDG_RUNTIME_DIR']=str(runtime)
def run(args):
 start=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=env,capture_output=True,text=True,timeout=700);print(p.stdout,end='',flush=True);print('ELAPSED_SECONDS',round(time.monotonic()-start,3),Path(str(args[0])).name,flush=True)
 if p.returncode or p.stderr:raise RuntimeError('QA128 return='+str(p.returncode)+'\n'+p.stderr)
def build(name,sdl=False):
 flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384'];libs=['-lz']
 if sdl:
  flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
 out=scratch/name;run(['g++',*flags,R/'tests'/(name+'.cpp'),'-o',out,*libs]);return out
if mode=='cpu':
 run([sys.executable,R/'tests/pack_source_snapshot_tests.py'])
 dest=scratch/'oracle128';run(['node','--no-warnings','--experimental-vm-modules',R/'tools/oracle-solar128.cjs',source,dest])
 for p in (R/'reference/solar137-128').iterdir():
  if not p.is_file() or p.read_bytes()!=(dest/p.name).read_bytes():raise RuntimeError('Oracle not reproducible '+p.name)
 run([build('solar128_tests')]);run([build('navigation126_tests'),scratch/'navigation126-regression'])
elif mode=='sdl':
 run(['xvfb-run','-a',build('solar128_sdl_tests',True),scratch/'solar128-profile'])
 run(['xvfb-run','-a',build('local118_sdl_tests',True),scratch/'local118-regression'])
else:
 out=scratch/'solar128_sdl_tests'
 if not out.is_file():raise RuntimeError('Smoke requires SDL build in this fresh run')
 run(['xvfb-run','-a',out,scratch/'smoke128-profile','--smoke'])
