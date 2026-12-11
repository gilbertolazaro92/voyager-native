#!/usr/bin/env python3
"""164 shared environment/stock-owner matrix; binaries are QA, not distribution."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time,shutil,io,tarfile,ast
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];S=Path(sys.argv[2]).resolve()/('foundation164-'+mode)
assert mode in ('oracle','native','i686','sanitizers','sdl','smoke') and not S.is_relative_to(R)
S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000164-habitat-foundation.json').read_text());allowed=set(plan['changes'])|{plan['closure']}
changed=set(subprocess.check_output(['git','diff','--name-only','ronda-163','--'],cwd=R,text=True).splitlines());assert changed<=allowed,changed-allowed
folders=('src','tests','qa','reference/foundation1750-164','reference/survey1750-163')
def inputs():return {str(p.relative_to(R)):sha(p)for d in folders for p in (R/d).rglob('*')if p.is_file()}
before=inputs();historical=subprocess.check_output(['git','show','ronda-163:tests/survey163_sdl_tests.cpp'],cwd=R,text=True)
assert (R/'tests/survey163_sdl_tests.cpp').read_text().replace('#ifndef VY163_SDL_NO_MAIN\n','').removesuffix('\n#endif\n')==historical
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64:thread_local_quarantine_size_kb=256:malloc_context_size=20',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',NODE_NO_WARNINGS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=3000);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2400:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert not marker or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288'];libs=['-lz']
if mode in ('sanitizers','sdl'):flags[1]='-O0'
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='sanitizers':flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
if mode in ('sdl','smoke'):
 flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
def build(name,src=None):
 out=S/name;run(name+'-build',['g++',*flags,src or R/'tests'/(name+'.cpp'),'-o',out,*libs]);assert out.read_bytes()[:5]==(b'\x7fELF\x01'if mode=='i686'else b'\x7fELF\x02');return out
def frozen():
 assert subprocess.check_output(['git','rev-parse','ronda-163'],cwd=R,text=True).strip()=='d4e3e6ecdd2d8fb4398acd175949cf8d1154ea7b'
 base=S/'tag163';base.mkdir();data=subprocess.check_output(['git','archive','ronda-163','src','tests'],cwd=R)
 with tarfile.open(fileobj=io.BytesIO(data))as tar:tar.extractall(base,filter='data')
 (base/'qa').mkdir()
 for n in ('return106-support.cpp','consumer096106.cpp'):shutil.copyfile(R/'qa'/n,base/'qa'/n)
 return base
if mode=='oracle':
 B=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
 if not B.exists():run('restore',[sys.executable,R/'tools/restore-base1750.py',B],'ORIGINAL1750_RESTORED_PASS')
 original={x['path']:x['new_sha256']for x in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 for corpus,tool,marker in [('foundation1750-164','oracle-foundation164.cjs','FOUNDATION164_ORIGINAL1750_PASS'),('survey1750-163','oracle-survey163.cjs','SURVEY163_ORIGINAL1750_PASS')]:
  for module,h in json.loads((R/'reference'/corpus/'provenance.json').read_text())['source_sha256'].items():assert sha(B/module)==h==original[module]
  out=S/corpus;run(corpus,['node','--experimental-vm-modules',R/'tools'/tool,B,out],marker)
  for n in ('oracle.jsonl.gz','provenance.json'):assert (out/n).read_bytes()==(R/'reference'/corpus/n).read_bytes(),n
 scene=B/'src/game/scene_game.js';assert 'this.hab.t+dt/STRUCTURE_TIME' in scene.read_text()
elif mode in ('native','i686','sanitizers'):
 base=frozen();tree=ast.parse((R/'tools/check-rooms158.py').read_text());codes=[n.value for n in ast.walk(tree)if isinstance(n,ast.Constant)and isinstance(n.value,str)and n.value.startswith('#define VY157_NO_MAIN\n#include')and 'int main('in n.value];assert len(codes)==1
 code=codes[0].replace('#define VY157_NO_MAIN\n#include "tests/vestiges157_tests.cpp"','#define VY160_NO_MAIN\n#include "tests/credits160_tests.cpp"')
 code=code.replace('int main(int argc,char**argv){',r'''int main(int argc,char**argv){
 for(auto kind:{"lab","dome"}){auto s=fixture158(kind);vy::surface::roomContext(s);std::ofstream(std::string(argv[1])+"/room-"+kind+".native")<<s.save(true,1);}
 {auto s=chestFixture159();vy::surface::chestChange(s,1);auto raw=s.save(true,1);std::ofstream(std::string(argv[1])+"/cashless33.native")<<raw;auto j=J88::openInitialSurface(raw);std::ofstream(std::string(argv[1])+"/cashless159.journey")<<Ar88::encode(*j);}
 {auto s=lab160();vy::surface::chestChange(s,1,0,1,0);vy::surface::chestChange(s,2,0,1,0);auto raw=s.save(true,1);std::ofstream(std::string(argv[1])+"/wallet160.native")<<raw;auto j=J88::openInitialSurface(raw);std::ofstream(std::string(argv[1])+"/wallet160.journey")<<Ar88::encode(*j);}
 for(int v:{27,28,29}){bool found=false;for(uint32_t seed:{41u,17u,28u,73u}){for(const auto&b:catalog::makeSystem(seed).bodies){catalog::Origin o{seed,b.id,2};if(v==28&&!meadow::available(o)||v==29&&!probes::available(o))continue;Config c;c.seed=seed;c.catalogStart=true;c.catalogBody=b.id;c.catalogIolite=true;c.catalogWatch=v==28;c.catalogProbe=v==29;auto s=surface::State::open(surface::freshNative(c));auto clean=regenerate(s.activeIdentity).world;heat::install(clean,s.heatVeins);io::install(clean,*s.ioliteVeins);s.world=std::move(clean);s.geodes.reset();auto raw=s.save(true,1);if(parsePrototype(raw).version!=v)continue;(void)surface::State::open(raw);std::ofstream(std::string(argv[1])+"/layout"+std::to_string(v)+".native")<<raw;found=true;break;}if(found)break;}if(!found)throw std::runtime_error("164 missing historical Native27/28/29");}
 ''')
 source=base/'export.cpp';source.write_text(code);exe=S/'baseline';run('baseline-build',['g++','-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288',source,'-lz','-o',exe]);run('baseline',[exe,base])
 run('cpu',[build('foundation164_tests'),S/'cpu',base],'FOUNDATION164_CPU_CASES_PASS')
 run('regression161',[build('gate161_tests'),S/'regression161',base],'GATE161_CPU_CASES_PASS')
 run('regression163',[build('survey163_tests'),S/'regression163'],'SURVEY163_CPU_CASES_PASS')
 if mode=='native':
  cflags=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();ldflags=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split();exe=S/'legacy-app';run('legacy-app-build',['g++',*flags,*cflags,R/'tests/foundation164_legacy_tests.cpp','-o',exe,*ldflags,'-lz']);run('legacy-app',[exe],'FOUNDATION164_LEGACY_APP_GATE_PASS')
elif mode=='sdl':
 base=frozen();run('frozen163-host',['xvfb-run','-a',build('frozen163-host',base/'tests/survey163_sdl_tests.cpp'),S/'frozen163-host-cases'],'SURVEY163_SDL_HOST_PASS')
 run('host',['xvfb-run','-a',build('foundation164_sdl_tests'),S/'host'],'FOUNDATION164_SDL_HOST_PASS')
else:
 prior=Path(sys.argv[2]).resolve()/'foundation164-sdl';binary=prior/'foundation164_sdl_tests';assert json.loads((prior/'inputs.json').read_text())==before and binary.read_bytes()[:5]==b'\x7fELF\x02'
 run('smoke',['xvfb-run','-a',binary,S/'host','--smoke'],'FOUNDATION164_SMOKE_HOST_PASS')
assert before==inputs(),'QA changed sources'
(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n')
print('FOUNDATION164_'+mode.upper()+'_PASS',flush=True)
