#!/usr/bin/env python3
"""143 private presentation boundary: focused oracle/CPU/SDL and real Host smoke.
No distributed game binary, Drive calls, corpus regeneration or old receipt edits.
"""
from pathlib import Path
import os,sys,hashlib,json,subprocess,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('gear143-'+mode);assert mode in ('cpu','sdl','smoke')and not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p)for d in ('src','tests')for p in (R/d).rglob('*')if p.is_file()}
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
for name,n in [('HOME','home'),('XDG_DATA_HOME','data'),('XDG_CONFIG_HOME','config'),('XDG_CACHE_HOME','cache')]:E[name]=str(S/n)
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=1000);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,p.returncode,round(time.monotonic()-t,3),p.stdout[-1600:],p.stderr[-3000:],flush=True);assert p.returncode==0 and not p.stderr,name;assert not marker or marker in p.stdout,name
flags=['-std=c++17','-O0','-g0','-m64','-march=x86-64','-mtune=generic','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288'];libs=['-lz']
def build(name):
 b=S/name;run(name+'-build',['g++',*flags,R/'tests'/(name+'.cpp'),'-o',b,*libs]);assert b.read_bytes()[:5]==b'\x7fELF\x02';return b
if mode=='cpu':
 orig={v['path']:v['new_sha256']for v in json.loads((R/'reference/BASE-137-DELTA-126.json').read_text())['files']}
 for n,h in json.loads((R/'reference/gear137-143/provenance.json').read_text())['source_sha256'].items():assert sha(R/n)==h==orig['src/game/'+Path(n).name],n
 run('oracle',['node',R/'tools/oracle-gear143.cjs',R,S/'regenerated'],'GEAR143_ORACLE_PASS')
 for n in ('oracle.jsonl.gz','provenance.json'):assert (S/'regenerated'/n).read_bytes()==(R/'reference/gear137-143'/n).read_bytes()
 assert(S/'regenerated/journey_gear_text143.hpp').read_bytes()==(R/'src/journey_gear_text143.hpp').read_bytes()
 run('cpu',[build('gear143_tests'),S/'cpu-case'],'GEAR143_NATIVE_PASS')
 run('services142',[build('services142_tests')],'SERVICES142_NATIVE_PASS')
elif mode=='sdl':
 flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
 run('host',['xvfb-run','-a',build('gear143_sdl_tests'),S/'host'],'GEAR143_HOST_PASS')
 run('book114',['xvfb-run','-a',build('journey_book114_sdl_tests'),S/'book114'],'JOURNEY_BOOK114_SDL_PASS')
else:
 old=base/'gear143-sdl/inputs.json';b=base/'gear143-sdl/gear143_sdl_tests';assert old.exists()and json.loads(old.read_text())==inputs and b.read_bytes()[:5]==b'\x7fELF\x02','Must smoke exact newly tested143 sources/ELF64'
 run('host-save-resume',['xvfb-run','-a',b,S/'host','smoke'],'GEAR143_HOST_PASS')
assert inputs=={str(p.relative_to(R)):sha(p)for d in ('src','tests')for p in (R/d).rglob('*')if p.is_file()},'QA changed tested inputs'
(S/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n');print('GEAR143_'+mode.upper()+'_PASS',flush=True)
