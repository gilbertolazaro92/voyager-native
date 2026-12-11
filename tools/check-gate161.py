#!/usr/bin/env python3
"""161 shared-owner matrix, independent frozen160 baseline and current regression160."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time,shutil,io,tarfile,ast,gzip
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];S=Path(sys.argv[2]).resolve()/('gate161-'+mode)
assert mode in ('oracle','native','i686','sanitizers','sdl','smoke') and not S.is_relative_to(R)
S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000161-guardian-channel.json').read_text());allowed=set(plan['changes'])|{plan['closure']}
changed=set(subprocess.check_output(['git','diff','--name-only','ronda-160','--'],cwd=R,text=True).splitlines());assert changed<=allowed,changed-allowed
folders=('src','tests','qa','reference/gate1750-161','reference/rooms1750-158','reference/vestiges1750-157','reference/chests1750-159','reference/credits1750-160')
def inputs():return {str(p.relative_to(R)):sha(p) for d in folders for p in (R/d).rglob('*') if p.is_file()}
before=inputs();E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64:thread_local_quarantine_size_kb=256:malloc_context_size=20',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',NODE_NO_WARNINGS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
def run(name,args,marker=None,gl=False):
 t=time.monotonic();env=E.copy()
 if gl:env['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1'
 p=subprocess.run(list(map(str,args)),cwd=R,env=env,capture_output=True,text=True,timeout=1500);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2200:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert not marker or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288'];libs=['-lz']
if mode in ('sanitizers','sdl'):flags[1]='-O0'
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='sanitizers':flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
if mode in ('sdl','smoke'):
 flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
def build(name,src=None,extra=()):
 out=S/name;run(name+'-build',['g++',*flags,*(extra),src or R/'tests'/(name+'.cpp'),'-o',out,*libs]);assert out.read_bytes()[:5]==(b'\x7fELF\x01' if mode=='i686' else b'\x7fELF\x02');return out
def frozen():
 assert subprocess.check_output(['git','rev-parse','ronda-160'],cwd=R,text=True).strip()=='e5050d9e8f62555c12e1a214fd7553b94bb89823'
 base=S/'tag160';base.mkdir();data=subprocess.check_output(['git','archive','ronda-160','src','tests'],cwd=R)
 with tarfile.open(fileobj=io.BytesIO(data)) as tar:tar.extractall(base,filter='data')
 (base/'qa').mkdir()
 for n in ('return106-support.cpp','consumer096106.cpp'):shutil.copyfile(R/'qa'/n,base/'qa'/n)
 return base
if mode=='oracle':
 B=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
 if not B.exists():run('restore',[sys.executable,R/'tools/restore-base1750.py',B],'ORIGINAL1750_RESTORED_PASS')
 original={x['path']:x['new_sha256'] for x in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 for module,h in json.loads((R/'reference/gate1750-161/provenance.json').read_text())['source_sha256'].items():assert sha(B/module)==h==original[module]
 run('original1750',['node','--experimental-vm-modules',R/'tools/oracle-gate161.cjs',B,S/'regenerated'],'GATE161_ORIGINAL1750_PASS')
 for n in ('oracle.jsonl.gz','provenance.json'):assert (S/'regenerated'/n).read_bytes()==(R/'reference/gate1750-161'/n).read_bytes(),n
 assert (S/'regenerated/gate_audio_data.hpp').read_bytes()==(R/'src/gate_audio_data.hpp').read_bytes()
 assert (S/'regenerated/sounds.json').read_bytes()==gzip.decompress((R/'reference/gate1750-161/sounds.json.gz').read_bytes())
elif mode in ('native','i686','sanitizers'):
 base=frozen()
 # Exact historical export body, using the FROZEN160 C++ implementation. New
 # fixtures supplement, never replace, the earlier Native/Journey literals.
 tree=ast.parse((R/'tools/check-rooms158.py').read_text());candidates=[n.value for n in ast.walk(tree) if isinstance(n,ast.Constant) and isinstance(n.value,str) and n.value.startswith('#define VY157_NO_MAIN\n#include') and 'int main(' in n.value];assert len(candidates)==1
 code=candidates[0].replace('#define VY157_NO_MAIN\n#include "tests/vestiges157_tests.cpp"','#define VY160_NO_MAIN\n#include "tests/credits160_tests.cpp"')
 code=code.replace('int main(int argc,char**argv){','''int main(int argc,char**argv){
 for(auto kind:{"lab","dome"}){auto s=fixture158(kind);vy::surface::roomContext(s);std::ofstream(std::string(argv[1])+"/room-"+kind+".native")<<s.save(true,1);}
 {auto s=chestFixture159();vy::surface::chestChange(s,1);auto raw=s.save(true,1);std::ofstream(std::string(argv[1])+"/cashless33.native")<<raw;auto j=J88::openInitialSurface(raw);std::ofstream(std::string(argv[1])+"/cashless159.journey")<<Ar88::encode(*j);}
 {auto s=lab160();vy::surface::chestChange(s,1,0,1,0);vy::surface::chestChange(s,2,0,1,0);auto raw=s.save(true,1);std::ofstream(std::string(argv[1])+"/wallet160.native")<<raw;auto j=J88::openInitialSurface(raw);std::ofstream(std::string(argv[1])+"/wallet160.journey")<<Ar88::encode(*j);}
 ''')
 source=base/'export.cpp';source.write_text(code);exe=S/'baseline'
 run('baseline-build',['g++','-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288',source,'-lz','-o',exe]);run('baseline',[exe,base]);run('cpu',[build('gate161_tests'),S/'cpu-case',base],'GATE161_CPU_CASES_PASS')
 if mode=='native':
  run('legacy120',[build('local120_tests'),S/'legacy-case'],'LOCAL120_CPU_PASS')
  cflags=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();ldflags=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split();app=S/'legacy-app';run('legacy-app-build',['g++',*flags,*cflags,R/'tests/credits160_legacy_tests.cpp','-o',app,*ldflags,'-lz']);run('legacy-app',[app],'CREDITS160_LEGACY_APP_GATE_PASS')
elif mode=='sdl':
 base=frozen();run('baseline160-host',['xvfb-run','-a',build('credits160-frozen-sdl',base/'tests/credits160_sdl_tests.cpp'),S/'baseline160-host'],'CREDITS160_SDL_HOST_PASS',gl=True)
 run('host',['xvfb-run','-a',build('gate161_sdl_tests'),S/'host'],'GATE161_SDL_HOST_PASS',gl=True)
 run('legacy120',['xvfb-run','-a',build('local120_sdl_tests'),S/'legacy'],'LOCAL120_SDL_PASS',gl=True)
else:
 prior=Path(sys.argv[2]).resolve()/'gate161-sdl';binary=prior/'gate161_sdl_tests';assert json.loads((prior/'inputs.json').read_text())==before and binary.read_bytes()[:5]==b'\x7fELF\x02'
 run('smoke',['xvfb-run','-a',binary,S/'host','--smoke'],'GATE161_SMOKE_HOST_PASS',gl=True)
assert before==inputs(),'QA changed sources'
(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n')
print('GATE161_'+mode.upper()+'_PASS',flush=True)
