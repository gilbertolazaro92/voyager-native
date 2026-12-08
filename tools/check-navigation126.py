#!/usr/bin/env python3
"""126/127: original137 oracle + private scene/survey scope; no distribution."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];scratch=Path(sys.argv[2]).resolve()
if mode not in ('cpu','sdl','smoke') or scratch.is_relative_to(R):raise RuntimeError('Invalid scratch or mode')
round_id=sys.argv[3] if len(sys.argv)>3 else '126'
if round_id not in ('126','127'):raise RuntimeError('Unknown navigation round')
plan_name='000126-base137.json' if round_id=='126' else '000127-ficha.json'
baseline='ronda-125' if round_id=='126' else 'ronda-126'
plan=json.loads((R/'rounds'/plan_name).read_text());allowed=set(plan['changes'])
changed=subprocess.check_output(['git','diff','--name-only',baseline,'--'],cwd=R,text=True).splitlines()
if set(changed)-allowed-{plan['closure']}:raise RuntimeError('Undeclared125 baseline edits: '+str(changed))
retained=allowed.copy()
for n in ('000123-ambiente.json','000124-superficie.json','000125-traje.json',*(['000126-base137.json'] if round_id=='127' else [])):retained.update(json.loads((R/'rounds'/n).read_text())['changes'])
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
for n,want in json.loads((R/'qa/frozen122.json').read_text()).items():
 if n not in retained and sha(R/n)!=want:raise RuntimeError('Historical byte edit: '+n)
source=R/'reference/base137-source126';provenance=json.loads((R/'reference/navigation137-126/provenance.json').read_text());delta=json.loads((R/'reference/BASE-137-DELTA-126.json').read_text())
newhash={row['path']:row['new_sha256'] for row in delta['files']}
for n,want in provenance['source_sha256'].items():
 if sha(source/n)!=want or newhash[n]!=want:raise RuntimeError('Original137 reference changed: '+n)
if json.loads((source/'package.json').read_text())['version']!='1.7.37' or sha(source/'package.json')!=newhash['package.json']:raise RuntimeError('Wrong reference version')
print('BASELINE125_FROZEN122_AND_ORIGINAL137_SUBSET_PASS',flush=True)
env=os.environ.copy();env.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1')
runtime=scratch/'runtime126';runtime.mkdir(mode=0o700,exist_ok=True);env['XDG_RUNTIME_DIR']=str(runtime)
def run(argv):
 start=time.monotonic();p=subprocess.run(list(map(str,argv)),cwd=R,env=env,capture_output=True,text=True,timeout=700)
 print(p.stdout,end='',flush=True);print('ELAPSED_SECONDS',round(time.monotonic()-start,3),Path(str(argv[0])).name,flush=True)
 if p.returncode or p.stderr:raise RuntimeError('126 QA failure return='+str(p.returncode)+'\n'+p.stderr)
def build(source,name,sdl=False):
 flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384'];libs=['-lz']
 if sdl:
  flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
 out=scratch/name;run(['g++',*flags,R/'tests'/source,'-o',out,*libs]);return out
if mode=='cpu':
 dest=scratch/'oracle137';run(['node','--no-warnings','--experimental-vm-modules',R/'tools/oracle-navigation126.cjs',source,dest])
 for n in ('bodies.tsv','provenance.json'):
  if (dest/n).read_bytes()!=(R/'reference/navigation137-126'/n).read_bytes():raise RuntimeError('Original137 oracle not reproducible: '+n)
 run([build('navigation'+round_id+'_tests.cpp','navigation'+round_id+'-cpu'),scratch/'cpu126-profile'])
elif mode=='sdl':
 old=build('local118_sdl_tests.cpp','local118-sdl',True);run(['xvfb-run','-a',old,scratch/'local118-regression'])
 current=build('navigation'+round_id+'_sdl_tests.cpp','navigation'+round_id+'-sdl',True);run(['xvfb-run','-a',current,scratch/'sdl126-profile'])
else:
 out=scratch/('navigation'+round_id+'-sdl')
 if not out.is_file():raise RuntimeError('Smoke requires build in same fresh scratch')
 run(['xvfb-run','-a',out,scratch/'smoke126-profile','--smoke'])
