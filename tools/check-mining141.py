#!/usr/bin/env python3
"""141 shared economy/codec risk matrix, isolated harnesses only; no distribution."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];S=Path(sys.argv[2]).resolve()/('mining141-'+mode)
assert mode in ('oracle','native','i686','sanitizers','sdl','sdl-san','smoke') and not S.is_relative_to(R)
S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000141-mining.json').read_text());allowed=set(plan['changes'])|{plan['closure']}
changed=set(subprocess.check_output(['git','diff','--name-only','ronda-140','--'],cwd=R,text=True).splitlines());assert changed<=allowed,changed-allowed
before={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/mining137-source141','reference/mining137-141') for p in (R/d).rglob('*') if p.is_file()}
original={x['path']:x['new_sha256']for x in json.loads((R/'reference/BASE-137-DELTA-126.json').read_text())['files']};prov=json.loads((R/'reference/mining137-141/provenance.json').read_text())
for n,h in prov['source_sha256'].items():assert sha(R/'reference/mining137-source141'/n)==h==original[n]
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',VY141_SCRATCH=str(S),PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=1500);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2000:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert not marker or marker in p.stdout,name
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288'];libs=['-lz']
if mode in ('native','i686'):flags[1]='-O1'
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','sdl-san'):flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
if mode in ('sdl','sdl-san','smoke'):
 flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split();E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1'
def build(name):
 out=S/name;run(name+'-build',['g++',*flags,R/'tests'/(name+'.cpp'),'-o',out,*libs]);return out
if mode=='oracle':
 out=S/'regenerated';run('original137',['node',R/'tools/oracle-mining141.cjs',R/'reference/mining137-source141',out],'MINING141_ORIGINAL137_ORACLE_PASS')
 for n in ('oracle.jsonl.gz','provenance.json'):assert (out/n).read_bytes()==(R/'reference/mining137-141'/n).read_bytes(),n
elif mode in ('native','i686','sanitizers'):
 run('cpu',[build('mining141_tests')],'MINING141_CPU_PASS')
 run('supply69',[build('supply69_tests')],'SUPPLY69_CPU_PASS')
 run('suit98',[build('suit98_tests')],'SUIT98_CPU_PASS')
elif mode in ('sdl','sdl-san'):
 run('host',['xvfb-run','-a',build('mining141_sdl_tests'),S/'host'],'MINING141_SDL_HOST_PASS')
 run('legacy120',['xvfb-run','-a',build('local120_sdl_tests'),S/'legacy120'],'LOCAL120_SDL_PASS')
else:
 run('smoke',['xvfb-run','-a',build('mining141_sdl_tests'),S/'host','--smoke'],'MINING141_SMOKE_HOST_PASS')
assert before=={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/mining137-source141','reference/mining137-141') for p in (R/d).rglob('*') if p.is_file()},'QA changed sources'
(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n')
print('MINING141_'+mode.upper()+'_PASS',flush=True)
