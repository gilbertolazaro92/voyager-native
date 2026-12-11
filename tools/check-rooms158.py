#!/usr/bin/env python3
"""158 shared-owner matrix. QA binaries only, no playable or parallel reports."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time,shutil
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];S=Path(sys.argv[2]).resolve()/('rooms158-'+mode)
assert mode in ('oracle','native','i686','sanitizers','sdl','smoke') and not S.is_relative_to(R)
S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
v160=len(sys.argv)>3 and sys.argv[3]=='160'
new=v160 or (len(sys.argv)>3 and sys.argv[3]=='159')
plan=json.loads((R/('rounds/000160-portable-credits.json' if v160 else 'rounds/000159-vestige-chests.json' if new else 'rounds/000158-vestige-rooms.json')).read_text());allowed=set(plan['changes'])|{plan['closure']}
changed=set(subprocess.check_output(['git','diff','--name-only',('ronda-159' if v160 else 'ronda-158' if new else 'ronda-157'),'--'],cwd=R,text=True).splitlines());assert changed<=allowed,changed-allowed
before={str(p.relative_to(R)):sha(p)for d in ('src','tests','qa','reference/rooms1750-158','reference/vestiges1750-157','reference/chests1750-159','reference/credits1750-160') for p in (R/d).rglob('*') if p.is_file()}
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',NODE_NO_WARNINGS='1',PYTHONDONTWRITEBYTECODE='1')
#159 observed 1.49GB RSS/2GB host, reclaim thrash then1500s timeout.
# Bound only ASan delayed-free/stack metadata; address/UB/leak checks and ALL cases stay enabled.
if new and mode=='sanitizers':
 E['ASAN_OPTIONS']+=':quarantine_size_mb=64:thread_local_quarantine_size_kb=256:malloc_context_size=20'
 print(('CREDITS160' if v160 else 'CHESTS159')+'_ASAN_RESOURCE_BUDGET quarantine64MB stack20 ASAN_UBSAN_LSAN_ALL_CASES',flush=True)
runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
def run(name,args,marker=None,gl=False):
 t=time.monotonic();env=E.copy()
 if gl:env['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1' # Mesa process-global allocations; CPU keeps LSan enabled.
 p=subprocess.run(list(map(str,args)),cwd=R,env=env,capture_output=True,text=True,timeout=1500);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1800:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert not marker or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288'];libs=['-lz']
if mode in ('sanitizers','sdl'):flags[1]='-O0' # Same assertions, bounded compiler memory on 2GB.
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers',):flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
if mode in ('sdl','smoke'):
 flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
def build(name):
 out=S/name
 run(name+'-build',['g++',*flags,R/'tests'/(name+'.cpp'),'-o',out,*libs]);assert out.read_bytes()[:5]==(b'\x7fELF\x01' if mode=='i686' else b'\x7fELF\x02');return out
if mode=='oracle':
 B=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
 if not B.exists():run('restore',[sys.executable,R/'tools/restore-base1750.py',B],'ORIGINAL1750_RESTORED_PASS')
 original={x['path']:x['new_sha256']for x in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 for module,h in json.loads((R/('reference/credits1750-160/provenance.json' if v160 else 'reference/chests1750-159/provenance.json' if new else 'reference/rooms1750-158/provenance.json')).read_text())['source_sha256'].items():assert sha(B/module)==h==original[module]
 run('original1750',['node','--experimental-vm-modules',R/('tools/oracle-credits160.cjs' if v160 else 'tools/oracle-chests159.cjs' if new else 'tools/oracle-rooms158.cjs'),B,S/'regenerated'],('CREDITS160_ORIGINAL1750_PASS' if v160 else 'CHESTS159_ORIGINAL1750_PASS' if new else 'ROOMS158_ORIGINAL1750_PASS'))
 for n in ('oracle.jsonl.gz','provenance.json'):assert (S/'regenerated'/n).read_bytes()==(R/('reference/credits1750-160' if v160 else 'reference/chests1750-159' if new else 'reference/rooms1750-158')/n).read_bytes(),n
elif mode in ('native','i686','sanitizers'):
 import io,tarfile
 assert subprocess.check_output(['git','rev-parse','ronda-157'],cwd=R,text=True).strip()=='7a9788e64b84a25f89bd2bbf4718fecd27b7c9f4'
 if new:assert subprocess.check_output(['git','rev-parse','ronda-158'],cwd=R,text=True).strip()=='51a8c2d0d2bc83ae7e2ce114c92f37da3d72f2f8'
 base=S/('tag159' if v160 else 'tag158' if new else 'tag157');base.mkdir();data=subprocess.check_output(['git','archive',('ronda-159' if v160 else 'ronda-158' if new else 'ronda-157'),'src','tests'],cwd=R)
 with tarfile.open(fileobj=io.BytesIO(data))as tar:tar.extractall(base,filter='data')
 # Frozen QA adapters are untracked historical harnesses, not product; use exact preserved bytes.
 (base/'qa').mkdir()
 for n in ('return106-support.cpp','consumer096106.cpp'):shutil.copyfile(R/'qa'/n,base/'qa'/n)
 code=base/'export.cpp';code.write_text('''#define VY157_NO_MAIN
#include "tests/vestiges157_tests.cpp"
#include <fstream>
int main(int argc,char**argv){auto j=paid154();j->jump("G00");for(int v:{8,9}){if(v==9)dock154(*j);std::ofstream f(std::string(argv[1])+"/legacyJourney"+std::to_string(v)+".journey");f<<Ar88::encode(*j);}auto save=[&](std::string name,std::string raw){std::ofstream f(std::string(argv[1])+"/"+name+".native");f<<raw;};for(auto seed:{0u,41u,12345u,4294967295u})save(std::to_string(seed),vy::surface::FreshOrigin{seed,{}}.native());for(int ix:{0,1,11,20,28}){auto star=vy::galaxy::makeGalaxy(41).stars[ix];save("star"+std::to_string(ix),vy::surface::FreshOrigin{star.seed,{},vy::catalog::StellarOrigin{41,ix}}.native());}for(int ix:{0,1,11,20,28})save("exterior"+std::to_string(ix),origin157(ix).native());for(int v:{26,30}){vy::Config c;c.catalogStart=true;c.seed=41;c.catalogBody="P2";c.catalogIolite=c.catalogWatch=c.catalogProbe=v==30;save("legacy"+std::to_string(v),vy::surface::freshNative(c));}}
''')
 if new:
  text=code.read_text().replace('#define VY157_NO_MAIN\n#include \"tests/vestiges157_tests.cpp\"','#define VY158_NO_MAIN\n#include \"tests/rooms158_tests.cpp\"');text=text.replace('int main(int argc,char**argv){','int main(int argc,char**argv){for(auto kind:{\"lab\",\"dome\"}){auto s=fixture158(kind);vy::surface::roomContext(s);std::ofstream f(std::string(argv[1])+\"/room-\"+kind+\".native\");f<<s.save(true,1);}')
  if v160:
   text=text.replace('#define VY158_NO_MAIN\n#include \"tests/rooms158_tests.cpp\"','#define VY159_NO_MAIN\n#include \"tests/chests159_tests.cpp\"')
   text=text.replace('int main(int argc,char**argv){','int main(int argc,char**argv){{auto s=chestFixture159();vy::surface::chestChange(s,1);auto raw=s.save(true,1);std::ofstream(std::string(argv[1])+\"/cashless33.native\")<<raw;auto j=J88::openInitialSurface(raw);std::ofstream(std::string(argv[1])+\"/cashless159.journey\")<<Ar88::encode(*j);}')
  code.write_text(text)
 exe=base/'export';run('baseline-build',['g++','-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288',code,'-lz','-o',exe]);run('baseline',[exe,base])
 run('cpu',[build('credits160_tests' if v160 else 'chests159_tests' if new else 'rooms158_tests'),S/'cpu-case',base],('CREDITS160_CPU_CASES_PASS' if v160 else 'CHESTS159_CPU_CASES_PASS' if new else 'ROOMS158_CPU_CASES_PASS'))
 if mode=='native':
  run('legacy120',[build('local120_tests'),S/'legacy-case'],'LOCAL120_CPU_PASS')
  cflags=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();ldflags=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
  app=S/'legacy-app';run('legacy-app-build',['g++',*flags,*cflags,R/('tests/credits160_legacy_tests.cpp' if v160 else 'tests/rooms158_legacy_tests.cpp'),'-o',app,*ldflags,'-lz']);run('legacy-app',[app],('CREDITS160_LEGACY_APP_GATE_PASS' if v160 else 'ROOMS158_LEGACY_APP_GATE_PASS'))
elif mode in ('sdl',):
 run('host',['xvfb-run','-a',build('credits160_sdl_tests' if v160 else 'chests159_sdl_tests' if new else 'rooms158_sdl_tests'),S/'host'],('CREDITS160_SDL_HOST_PASS' if v160 else 'CHESTS159_SDL_HOST_PASS' if new else 'ROOMS158_SDL_HOST_PASS'),gl=True)
 if mode=='sdl':run('legacy120',['xvfb-run','-a',build('local120_sdl_tests'),S/'legacy'],'LOCAL120_SDL_PASS')
else:
 prior=Path(sys.argv[2]).resolve()/'rooms158-sdl';binary=prior/('credits160_sdl_tests' if v160 else 'chests159_sdl_tests' if new else 'rooms158_sdl_tests');assert json.loads((prior/'inputs.json').read_text())==before and binary.read_bytes()[:5]==b'\x7fELF\x02'
 run('smoke',['xvfb-run','-a',binary,S/'host','--smoke'],('CREDITS160_SMOKE_HOST_PASS' if v160 else 'CHESTS159_SMOKE_HOST_PASS' if new else 'ROOMS158_SMOKE_HOST_PASS'))
assert before=={str(p.relative_to(R)):sha(p)for d in ('src','tests','qa','reference/rooms1750-158','reference/vestiges1750-157','reference/chests1750-159','reference/credits1750-160') for p in (R/d).rglob('*') if p.is_file()},'QA changed sources'
(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n')
print(('CREDITS160_' if v160 else 'CHESTS159_' if new else 'ROOMS158_')+mode.upper().replace('-','_')+'_PASS',flush=True)
