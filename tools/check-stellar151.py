#!/usr/bin/env python3
"""151 ORBE purchase frontier; complete matrix only because economy/shared owners change, isolated harnesses only; no distribution."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];S=Path(sys.argv[2]).resolve()/('stellar151-'+mode)
assert mode in ('oracle','native','i686','sanitizers','sdl','sdl-san','smoke') and not S.is_relative_to(R)
S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000151-stellar-origin.json').read_text());allowed=set(plan['changes'])|{plan['closure']}
changed=set(subprocess.check_output(['git','diff','--name-only','ronda-150','--'],cwd=R,text=True).splitlines());assert changed<=allowed,changed-allowed
before={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/stellar1750-151') for p in (R/d).rglob('*') if p.is_file()}
original={x['path']:x['new_sha256']for x in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']};prov=json.loads((R/'reference/stellar1750-151/provenance.json').read_text())
B=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
if not B.exists():subprocess.run([sys.executable,R/'tools/restore-base1750.py',B],cwd=R,check=True)
for n,h in prov['source_sha256'].items():assert sha(B/n)==h==original[n]
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',VY151_SCRATCH=str(S),NODE_NO_WARNINGS='1',PYTHONDONTWRITEBYTECODE='1')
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
 out=S/name;run(name+'-build',['g++',*flags,R/'tests'/(name+'.cpp'),'-o',out,*libs]);assert out.read_bytes()[:5]==(b'\x7fELF\x01' if mode=='i686' else b'\x7fELF\x02');return out
if mode=='oracle':
 out=S/'regenerated';run('original1750',['node','--experimental-vm-modules',R/'tools/oracle-stellar151.cjs',B,out],'STELLAR151_ORIGINAL1750_PASS')
 for n in ('oracle.jsonl.gz','provenance.json'):assert (out/n).read_bytes()==(R/'reference/stellar1750-151'/n).read_bytes(),n
elif mode in ('native','i686','sanitizers'):
 # Literal tag150 Native baseline, staged outside the repository; never fake or
 # rewrite a historical oracle. Same byte comparison in all three CPU modes.
 import io,tarfile
 assert subprocess.check_output(['git','rev-parse','ronda-150'],cwd=R,text=True).strip()=='f96fe372ba5f61e6e76a17d839b64afc7f6f31da'
 base=S/'tag150';base.mkdir();data=subprocess.check_output(['git','archive','ronda-150','src'],cwd=R)
 with tarfile.open(fileobj=io.BytesIO(data))as tar:tar.extractall(base,filter='data')
 code=base/'export.cpp';code.write_text('#include "src/surface_new_game.hpp"\n#include <fstream>\nint main(int argc,char**argv){for(auto seed:{0u,41u,12345u,4294967295u}){auto raw=vy::surface::FreshOrigin{seed,{}}.native();std::ofstream f(std::string(argv[1])+"/"+std::to_string(seed)+".native");f<<raw;}for(int v:{26,30}){vy::Config c;c.catalogStart=true;c.seed=41;c.catalogBody="P2";c.catalogIolite=c.catalogWatch=c.catalogProbe=v==30;std::ofstream f(std::string(argv[1])+"/legacy"+std::to_string(v)+".native");f<<vy::surface::freshNative(c);}}\n')
 exe=base/'export';run('baseline-build',['g++','-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288',code,'-lz','-o',exe]);run('baseline',[exe,base])
 run('cpu',[build('stellar151_tests'),S/'case',base],'STELLAR151_CPU_PASS')
elif mode in ('sdl','sdl-san'):
 run('host',['xvfb-run','-a',build('stellar151_sdl_tests'),S/'host'],'STELLAR151_SDL_HOST_PASS')
 run('legacy117',['xvfb-run','-a',build('fresh117_sdl_tests'),S/'legacy117'],'FRESH117_SDL_PASS')
 run('legacy120',['xvfb-run','-a',build('local120_sdl_tests'),S/'legacy120'],'LOCAL120_SDL_PASS')
else:
 prior=Path(sys.argv[2]).resolve()/'stellar151-sdl';binary=prior/'stellar151_sdl_tests';assert json.loads((prior/'inputs.json').read_text())==before and binary.read_bytes()[:5]==b'\x7fELF\x02'
 run('smoke',['xvfb-run','-a',binary,S/'host','--smoke'],'STELLAR151_SMOKE_HOST_PASS')
assert before=={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/stellar1750-151') for p in (R/d).rglob('*') if p.is_file()},'QA changed sources'
(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n')
print('STELLAR151_'+mode.upper().replace('-','_')+'_PASS',flush=True)
