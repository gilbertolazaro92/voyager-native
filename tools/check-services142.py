#!/usr/bin/env python3
"""142 focused readonly service UI tests. Explicit x86_64 only, per request."""
from pathlib import Path
import os,sys,hashlib,json,subprocess,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];S=Path(sys.argv[2]).resolve()/('services142-'+mode);assert mode in ('cpu','sdl')and not S.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p)for d in ('src','tests')for p in (R/d).rglob('*')if p.is_file()}
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=750);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,p.returncode,round(time.monotonic()-t,3),p.stdout[-1800:],p.stderr[-2000:],flush=True);assert p.returncode==0 and not p.stderr,name;assert not marker or marker in p.stdout,name
flags=['-std=c++17','-O0','-g0','-m64','-march=x86-64','-mtune=generic','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288'];libs=['-lz']
def build(name):
 b=S/name;run(name+'-build',['g++',*flags,R/'tests'/(name+'.cpp'),'-o',b,*libs]);assert b.read_bytes()[:5]==b'\x7fELF\x02';return b
if mode=='cpu':
 orig={v['path']:v['new_sha256']for v in json.loads((R/'reference/BASE-137-DELTA-126.json').read_text())['files']}
 for n,h in json.loads((R/'reference/services137-142/provenance.json').read_text())['source_sha256'].items():assert sha(R/'reference/services137-source142'/n)==h==orig[n]
 run('oracle',['node',R/'tools/oracle-services142.cjs',R/'reference/services137-source142',S/'regenerated'],'SERVICES142_ORACLE_PASS')
 for n in ('oracle.jsonl.gz','provenance.json'):assert (S/'regenerated'/n).read_bytes()==(R/'reference/services137-142'/n).read_bytes()
 run('cpu',[build('services142_tests')],'SERVICES142_NATIVE_PASS')
 # The source-pack utility changed only its obsolete delivery-note wording.
 p=subprocess.run([sys.executable,'-B',R/'tests/pack_source_snapshot_tests.py'],cwd=R,capture_output=True,text=True);(S/'pack-infra.log').write_text(p.stdout+p.stderr);assert p.returncode==0,'source pack infrastructure'
else:
 flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
 run('host',['xvfb-run','-a',build('services142_sdl_tests'),S/'host'],'SERVICES142_HOST_PASS')
 run('legacy120',['xvfb-run','-a',build('local120_sdl_tests'),S/'legacy120'],'LOCAL120_SDL_PASS')
assert inputs=={str(p.relative_to(R)):sha(p)for d in ('src','tests')for p in (R/d).rglob('*')if p.is_file()},'QA changed inputs'
(S/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n');print('SERVICES142_'+mode.upper()+'_PASS',flush=True)
