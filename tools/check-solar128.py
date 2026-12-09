#!/usr/bin/env python3
"""128–140 proportional presentation QA: original137 + native GL14 + actual Host."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];scratch=Path(sys.argv[2]).resolve()
if mode not in ('cpu','sdl','smoke') or scratch.is_relative_to(R):raise RuntimeError('Invalid QA mode/scratch')
round_id=sys.argv[3] if len(sys.argv)>3 else '128'
if round_id not in ('128','129','130','131','132','133','134','135','136','137','138','139','140'):raise RuntimeError('Unknown rendering round')
config={'128':('000128-solar.json','ronda-127','solar128','solar137-source128','solar137-128','oracle-solar128.cjs'),'129':('000129-harvest.json','ronda-128','harvest129','harvest137-source129','harvest137-129','oracle-harvest129.cjs'),'130':('000130-flyers.json','ronda-129','material130','material137-source130','material137-130','oracle-material130.cjs'),'131':('000131-sky.json','ronda-130','sky131','solar137-source128','sky137-131','oracle-sky131.cjs'),'132':('000132-clouds.json','ronda-131','cloud132','solar137-source128','cloud137-132','oracle-cloud132.cjs'),'133':('000133-uproot.json','ronda-132','uproot133','uproot137-source133','uproot137-133','oracle-uproot133.cjs'),'134':('000134-music.json','ronda-133','music134','music137-source134','music137-134','oracle-music134.cjs'),'135':('000135-canopy.json','ronda-134','canopy135','harvest137-source129','canopy137-135','oracle-canopy135.cjs'),'136':('000136-rig.json','ronda-135','rig136','solar137-source128','rig137-136','oracle-rig136.cjs'),'137':('000137-feedback.json','ronda-136','feedback137','material137-source130','feedback137-137','oracle-feedback137.cjs'),'138':('000138-station.json','ronda-137','station138','station137-source138','station137-138','oracle-station138.cjs'),'139':('000139-deck.json','ronda-138','deck139','deck137-source139','deck137-139','oracle-deck139.cjs'),'140':('000140-services.json','ronda-139','services140','services137-source140','services137-140','oracle-services140.cjs')}[round_id]
plan_file,baseline,suite,source_dir,oracle_dir,oracle_tool=config
plan=json.loads((R/'rounds'/plan_file).read_text());allowed=set(plan['changes'])
changed=set(subprocess.check_output(['git','diff','--name-only',baseline,'--'],cwd=R,text=True).splitlines())
if changed-allowed-{plan['closure']}:raise RuntimeError('Undeclared baseline edits '+str(changed))
retained=allowed.copy()
prior=['000123-ambiente.json','000124-superficie.json','000125-traje.json','000126-base137.json','000127-ficha.json']
prior += [config_name for n,config_name in [(128,'000128-solar.json'),(129,'000129-harvest.json'),(130,'000130-flyers.json'),(131,'000131-sky.json'),(132,'000132-clouds.json'),(133,'000133-uproot.json'),(134,'000134-music.json'),(135,'000135-canopy.json'),(136,'000136-rig.json'),(137,'000137-feedback.json'),(138,'000138-station.json'),(139,'000139-deck.json')] if int(round_id)>n]
for name in prior:retained.update(json.loads((R/'rounds'/name).read_text())['changes'])
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
for n,want in json.loads((R/'qa/frozen122.json').read_text()).items():
 if n not in retained and sha(R/n)!=want:raise RuntimeError('Historical bytes changed '+n)
source=R/'reference'/source_dir;provenance=json.loads((R/'reference'/oracle_dir/'provenance.json').read_text());delta=json.loads((R/'reference/BASE-137-DELTA-126.json').read_text());original={row['path']:row['new_sha256'] for row in delta['files']}
for n,want in provenance['source_sha256'].items():
 if sha(source/n)!=want or original[n]!=want:raise RuntimeError('Original137 mismatch '+n)
if round_id=='134':
 for p in source.rglob('*'):
  if p.is_file() and sha(p)!=original.get(str(p.relative_to(source))):raise RuntimeError('Original134 subset mismatch '+str(p))
if round_id=='132':
 for n,want in provenance['assets_sha256'].items():
  if sha(R/'reference/cloud132-source/cloud.png')!=want or original[n]!=want:raise RuntimeError('Original asset137 mismatch '+n)
if json.loads((source/'package.json').read_text())['version']!='1.7.37' or sha(source/'package.json')!=original['package.json']:raise RuntimeError('Wrong original version')
print({'128':'BASELINE127','129':'BASELINE128','130':'BASELINE129','131':'BASELINE130','132':'BASELINE131','133':'BASELINE132','134':'BASELINE133','135':'BASELINE134','136':'BASELINE135','137':'BASELINE136','138':'BASELINE137','139':'BASELINE138','140':'BASELINE139'}[round_id]+'_FROZEN122_ORIGINAL137_SHA_PASS',flush=True)
env=os.environ.copy();env.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1')
runtime=scratch/('runtime'+round_id);runtime.mkdir(mode=0o700,exist_ok=True);env['XDG_RUNTIME_DIR']=str(runtime)
def run(args):
 start=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=env,capture_output=True,text=True,timeout=700);print(p.stdout,end='',flush=True);print('ELAPSED_SECONDS',round(time.monotonic()-start,3),Path(str(args[0])).name,flush=True)
 if p.returncode or p.stderr:raise RuntimeError('QA'+round_id+' return='+str(p.returncode)+'\n'+p.stderr)
def build(name,sdl=False):
 flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384'];libs=['-lz']
 if sdl:
  flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
 out=scratch/name;run(['g++',*flags,R/'tests'/(name+'.cpp'),'-o',out,*libs]);return out
if mode=='cpu':
 if round_id=='128':run([sys.executable,R/'tests/pack_source_snapshot_tests.py'])
 if round_id=='135' and not (R/'node_modules/@napi-rs/canvas/package.json').is_file():run(['env','npm_config_update_notifier=false','npm','ci','--ignore-scripts','--no-audit','--no-fund','--loglevel=error'])
 dest=scratch/('oracle'+round_id);run(['node','--no-warnings','--experimental-vm-modules',R/'tools'/oracle_tool,source,dest,*([R/'reference/cloud132-source/cloud.png'] if round_id=='132' else [])])
 for p in (R/'reference'/oracle_dir).iterdir():
  if not p.is_file() or p.read_bytes()!=(dest/p.name).read_bytes():raise RuntimeError('Oracle not reproducible '+p.name)
 if round_id=='132':
  header=scratch/'cloud132-regenerated.hpp';run([sys.executable,R/'tools/embed-cloud132.py',R/'reference/cloud132-source/cloud.png',header])
  if header.read_bytes()!=(R/'src/journey_cloud_data.hpp').read_bytes():raise RuntimeError('Embedded PNG not reproducible')
 if round_id=='134':
  run([build('music134_tests')]);audio=build('journey84_tests',True);run([audio,'--cpu']);run(['env','SDL_AUDIODRIVER=voyager134-missing-driver',audio,'--device-failure'])
 if round_id=='140':run([build('deck139_tests')]);run([build('services140_tests')])
 if round_id=='139':run([build('station138_tests')]);run([build('deck139_tests')])
 if round_id=='138':run([build('station138_tests')])
 if round_id=='137':
  run([build('feedback137_tests'),scratch/'feedback137-cpu']);run([build('material130_tests'),scratch/'material130-regression']);run([build('uproot133_tests'),scratch/'uproot133-regression']);run([build('rig136_tests')])
 if round_id=='136':
  run([build('rig136_tests')]);run([build('solar128_tests')]);run([build('music134_tests')]);run([build('journey84_tests',True),'--cpu'])
 if round_id=='135':
  run([build('canopy135_tests')]);run([build('uproot133_tests'),scratch/'uproot133-regression']);run([build('music134_tests')])
 if round_id=='133':run([build('uproot133_tests'),scratch/'uproot133-cpu'])
 if round_id in ('132','133'):run([build('cloud132_tests')])
 if round_id in ('131','132','133'):run([build('sky131_tests')])
 if round_id in ('130','131','132','133'):run([build('material130_tests'),scratch/'material130-cpu'])
 if round_id in ('129','130','131','132','133'):run([build('harvest129_tests'),scratch/'harvest129-cpu'])
 if round_id not in ('134','135','136','137','138','139','140'):run([build('solar128_tests')]);run([build('navigation126_tests'),scratch/'navigation126-regression'])
elif mode=='sdl':
 run(['xvfb-run','-a',build(suite+'_sdl_tests',True),scratch/(suite+'-profile')])
 if round_id in ('134','136','137','138','139','140'):
  run(['xvfb-run','-a',build('journey84_tests',True),scratch/'audio84-regression']);run(['xvfb-run','-a',build('journey_book114_sdl_tests',True),scratch/'book114-regression'])
 run(['xvfb-run','-a',build('local118_sdl_tests',True),scratch/'local118-regression'])
else:
 out=scratch/(suite+'_sdl_tests')
 if not out.is_file():raise RuntimeError('Smoke requires SDL build in this fresh run')
 run(['xvfb-run','-a',out,scratch/('smoke'+round_id+'-profile'),'--smoke'])
