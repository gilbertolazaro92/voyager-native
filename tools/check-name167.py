#!/usr/bin/env python3
"""167 shared environment/stock-owner matrix; binaries are QA, not distribution."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time,shutil,io,tarfile,ast
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];S=Path(sys.argv[2]).resolve()/('name167-'+mode)
assert mode in ('oracle','native','i686','sanitizers','sdl','smoke') and not S.is_relative_to(R)
S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000167-habitat-name.json').read_text());allowed=set(plan['changes'])|{plan['closure']}
changed=set(subprocess.check_output(['git','diff','--name-only','ronda-166','--'],cwd=R,text=True).splitlines());assert changed<=allowed,changed-allowed
folders=('reference/name1750-167','reference/locker1750-166','src','tests','qa','reference/interior1750-165','reference/foundation1750-164','reference/survey1750-163')
def inputs():return {str(p.relative_to(R)):sha(p)for d in folders for p in (R/d).rglob('*')if p.is_file()}
before=inputs();historical=subprocess.check_output(['git','show','ronda-163:tests/survey163_sdl_tests.cpp'],cwd=R,text=True)
assert (R/'tests/survey163_sdl_tests.cpp').read_text().replace('#ifndef VY163_SDL_NO_MAIN\n','').removesuffix('\n#endif\n')==historical
for file,macro in [('foundation164_tests.cpp','VY164_ENTRY'),('foundation164_sdl_tests.cpp','VY164_SDL_ENTRY')]:
 historical164=subprocess.check_output(['git','show','ronda-164:tests/'+file],cwd=R,text=True)
 assert (R/'tests'/file).read_text().replace('#ifndef '+macro+'\n#define '+macro+' main\n#endif\nint '+macro+'(', 'int main(')==historical164
for file,macro in [('interior165_tests.cpp','VY165_ENTRY'),('interior165_sdl_tests.cpp','VY165_SDL_ENTRY')]:
 old165=subprocess.check_output(['git','show','ronda-165:tests/'+file],cwd=R,text=True)
 assert (R/'tests'/file).read_text().replace('#ifndef '+macro+'\n#define '+macro+' main\n#endif\nint '+macro+'(', 'int main(')==old165
for file,macro in [('locker166_tests.cpp','VY166_ENTRY'),('locker166_sdl_tests.cpp','VY166_SDL_ENTRY')]:
 old166=subprocess.check_output(['git','show','ronda-166:tests/'+file],cwd=R,text=True)
 assert (R/'tests'/file).read_text().replace('#ifndef '+macro+'\n#define '+macro+' main\n#endif\nint '+macro+'(', 'int main(')==old166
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
 for corpus,tool,marker in [('name1750-167','oracle-name167.cjs','NAME167_ORIGINAL1750_PASS'),('locker1750-166','oracle-locker166.cjs','LOCKER166_ORIGINAL1750_PASS'),('interior1750-165','oracle-interior165.cjs','INTERIOR165_ORIGINAL1750_PASS'),('foundation1750-164','oracle-foundation164.cjs','FOUNDATION164_ORIGINAL1750_PASS'),('survey1750-163','oracle-survey163.cjs','SURVEY163_ORIGINAL1750_PASS')]:
  for module,h in json.loads((R/'reference'/corpus/'provenance.json').read_text())['source_sha256'].items():assert sha(B/module)==h==original[module]
  out=S/corpus;run(corpus,['node','--experimental-vm-modules',R/'tools'/tool,B,out],marker)
  for n in ('oracle.jsonl.gz','provenance.json'):assert (out/n).read_bytes()==(R/'reference'/corpus/n).read_bytes(),n
 run('unicode-generator',[sys.executable,R/'tools/generate-name167-unicode.py',S/'unicode.hpp'],'UNICODE167_GENERATED_PASS');assert (S/'unicode.hpp').read_bytes()==(R/'src/unicode_name_data.hpp').read_bytes()
 scene=B/'src/game/scene_game.js';assert 'this.hab.t+dt/STRUCTURE_TIME' in scene.read_text()
elif mode in ('native','i686','sanitizers'):
 if mode=='native':
  base=frozen();tree=ast.parse((R/'tools/check-rooms158.py').read_text());codes=[n.value for n in ast.walk(tree)if isinstance(n,ast.Constant)and isinstance(n.value,str)and n.value.startswith('#define VY157_NO_MAIN\n#include')and 'int main('in n.value];assert len(codes)==1
  code=codes[0].replace('#define VY157_NO_MAIN\n#include "tests/vestiges157_tests.cpp"','#define VY160_NO_MAIN\n#include "tests/credits160_tests.cpp"')
  code=code.replace('int main(int argc,char**argv){',r'''int main(int argc,char**argv){
  for(auto kind:{"lab","dome"}){auto s=fixture158(kind);vy::surface::roomContext(s);std::ofstream(std::string(argv[1])+"/room-"+kind+".native")<<s.save(true,1);}
  {auto s=chestFixture159();vy::surface::chestChange(s,1);auto raw=s.save(true,1);std::ofstream(std::string(argv[1])+"/cashless33.native")<<raw;auto j=J88::openInitialSurface(raw);std::ofstream(std::string(argv[1])+"/cashless159.journey")<<Ar88::encode(*j);}
  {auto s=lab160();vy::surface::chestChange(s,1,0,1,0);vy::surface::chestChange(s,2,0,1,0);auto raw=s.save(true,1);std::ofstream(std::string(argv[1])+"/wallet160.native")<<raw;auto j=J88::openInitialSurface(raw);std::ofstream(std::string(argv[1])+"/wallet160.journey")<<Ar88::encode(*j);}
  for(int v:{27,28,29}){bool found=false;for(uint32_t seed:{41u,17u,28u,73u}){for(const auto&b:catalog::makeSystem(seed).bodies){catalog::Origin o{seed,b.id,2};if(v==28&&!meadow::available(o)||v==29&&!probes::available(o))continue;Config c;c.seed=seed;c.catalogStart=true;c.catalogBody=b.id;c.catalogIolite=true;c.catalogWatch=v==28;c.catalogProbe=v==29;auto s=surface::State::open(surface::freshNative(c));auto clean=regenerate(s.activeIdentity).world;heat::install(clean,s.heatVeins);io::install(clean,*s.ioliteVeins);s.world=std::move(clean);s.geodes.reset();auto raw=s.save(true,1);if(parsePrototype(raw).version!=v)continue;(void)surface::State::open(raw);std::ofstream(std::string(argv[1])+"/layout"+std::to_string(v)+".native")<<raw;found=true;break;}if(found)break;}if(!found)throw std::runtime_error("164 missing historical Native27/28/29");}
  ''')
  source=base/'export.cpp';source.write_text(code);exe=S/'baseline';run('baseline-build',['g++','-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288',source,'-lz','-o',exe]);run('baseline',[exe,base])
  # Frozen164 exporter remains independent of current headers.
  assert subprocess.check_output(['git','rev-parse','ronda-164'],cwd=R,text=True).strip()=='07b7f4a08ac983e402ac692d899df0e6d48519f6'
  old=S/'tag164';old.mkdir();blob=subprocess.check_output(['git','archive','ronda-164'],cwd=R)
  with tarfile.open(fileobj=io.BytesIO(blob),mode='r:')as t:t.extractall(old,filter='data')
  export=old/'export165.cpp';export.write_text('#include "src/journey_archive.hpp"\nusing namespace vy;\n#include "tests/foundation164_fixture.hpp"\nint main(int argc,char**argv){auto s=fixture164();vy::surface::foundHabitat(s,0,93);s.habitat->t=1;std::ofstream(std::string(argv[1])+"/hab.native")<<s.save(true,1);auto j=vy::expedition::Journey::openInitialSurface(s.save(true,1));std::ofstream(std::string(argv[1])+"/hab.journey")<<vy::expedition::JourneyArchive::encode(*j);}')
  current=S/'frozen164-current';current.mkdir();exe=S/'frozen164-export';run('frozen164-build',['g++','-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288',export,'-lz','-o',exe]);run('frozen164-export',[exe,current])
  # Frozen165 exporter writes Native35/36 and Journeys without any current header.
  assert subprocess.check_output(['git','rev-parse','ronda-165'],cwd=R,text=True).strip()=='a514617738111783af2f4b02c460ac95d1ef9126'
  old165=S/'tag165';old165.mkdir();blob=subprocess.check_output(['git','archive','ronda-165'],cwd=R)
  with tarfile.open(fileobj=io.BytesIO(blob),mode='r:')as t:t.extractall(old165,filter='data')
  source=old165/'export166.cpp';source.write_text('#include "src/journey_archive.hpp"\nusing namespace vy;\n#include "tests/foundation164_fixture.hpp"\nint main(int argc,char**argv){auto s=fixture164();vy::surface::foundHabitat(s,0,93);s.habitat->t=1;s.player.putOnSurface(s.world,s.habitat->x-56);s.vital.fall=s.player.y;for(int v:{35,36}){if(v==36)vy::surface::habitatContext(s);auto raw=s.save(true,1);std::ofstream(std::string(argv[1])+"/hab"+std::to_string(v)+".native")<<raw;auto j=vy::expedition::Journey::openInitialSurface(raw);std::ofstream(std::string(argv[1])+"/hab"+std::to_string(v)+".journey")<<vy::expedition::JourneyArchive::encode(*j);}}')
  frozen165=S/'frozen165-current';frozen165.mkdir();exe=S/'frozen165-export';run('frozen165-build',['g++','-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288',source,'-lz','-o',exe]);run('frozen165-export',[exe,frozen165])
  # Frozen166 includes a real deposited protected per-world locker, no names.
  assert subprocess.check_output(['git','rev-parse','ronda-166'],cwd=R,text=True).strip()=='f2b7f13a805000cd8c360dd98cf0654bf57a66ad'
  old166=S/'tag166';old166.mkdir();blob=subprocess.check_output(['git','archive','ronda-166'],cwd=R)
  with tarfile.open(fileobj=io.BytesIO(blob),mode='r:')as t:t.extractall(old166,filter='data')
  source=old166/'export167.cpp';source.write_text('#include "src/journey_archive.hpp"\nusing namespace vy;\n#include "tests/foundation164_fixture.hpp"\nint main(int argc,char**argv){auto s=fixture164();vy::surface::foundHabitat(s,0,93);s.habitat->t=1;s.player.putOnSurface(s.world,s.habitat->x-56);s.vital.fall=s.player.y;for(int v:{35,36,37}){if(v==36)vy::surface::habitatContext(s);if(v==37){s.habitatVisit->bunk=true;s.habitatVisit->x=186;s.habitatVisit->flash=0;vy::surface::lockerChange(s,1);vy::surface::lockerChange(s,3,0,1);vy::surface::lockerChange(s,4,0);}auto raw=s.save(true,1);std::ofstream(std::string(argv[1])+"/hab"+std::to_string(v)+".native")<<raw;auto j=vy::expedition::Journey::openInitialSurface(raw);std::ofstream(std::string(argv[1])+"/hab"+std::to_string(v)+".journey")<<vy::expedition::JourneyArchive::encode(*j);}}')
  frozen166=S/'frozen166-current';frozen166.mkdir();exe=S/'frozen166-export';run('frozen166-build',['g++','-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288',source,'-lz','-o',exe]);run('frozen166-export',[exe,frozen166])
  fixtures={str(p.relative_to(S)):sha(p)for d in (base,current,frozen165,frozen166)for p in d.iterdir()if p.suffix in ('.native','.journey')}
  assert len(fixtures)>=39 and all(fixtures.get(n)for n in ('frozen164-current/hab.native','frozen165-current/hab35.native','frozen165-current/hab36.native','frozen165-current/hab35.journey','frozen165-current/hab36.journey','frozen166-current/hab37.native','frozen166-current/hab37.journey'))
  (S/'frozen-fixtures.json').write_text(json.dumps(fixtures,sort_keys=True,indent=2)+'\n')
 else:
  # Same literal historical bytes are read by every architecture. Their original
  # exporters are always x64, so build them ONCE, never redefine expected data.
  prior=Path(sys.argv[2]).resolve()/'name167-native';assert json.loads((prior/'inputs.json').read_text())==before
  base=prior/'tag163';current=prior/'frozen164-current';frozen165=prior/'frozen165-current';frozen166=prior/'frozen166-current'
  actual={str(p.relative_to(prior)):sha(p)for d in (base,current,frozen165,frozen166)for p in d.iterdir()if p.suffix in ('.native','.journey')}
  assert len(actual)>=39 and actual==json.loads((prior/'frozen-fixtures.json').read_text())
  print('FROZEN166_LITERAL_REUSE_PASS files='+str(len(actual)),flush=True)
 run('cpu',[build('name167_tests'),S/'cpu',base,current,frozen165,frozen166,*(['regression']if mode=='native'else[])],'NAME167_CPU_CASES_PASS')
 if mode=='native':
  cflags=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();ldflags=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split();exe=S/'legacy-app';run('legacy-app-build',['g++',*flags,*cflags,R/'tests/name167_legacy_tests.cpp','-o',exe,*ldflags,'-lz']);run('legacy-app',[exe],'NAME167_LEGACY_APP_GATE_PASS')
elif mode=='sdl':
 base=frozen();run('frozen163-host',['xvfb-run','-a',build('frozen163-host',base/'tests/survey163_sdl_tests.cpp'),S/'frozen163-host-cases'],'SURVEY163_SDL_HOST_PASS')
 run('host',['xvfb-run','-a',build('name167_sdl_tests'),S/'host'],'NAME167_SDL_HOST_PASS')
else:
 prior=Path(sys.argv[2]).resolve()/'name167-sdl';binary=prior/'name167_sdl_tests';assert json.loads((prior/'inputs.json').read_text())==before and binary.read_bytes()[:5]==b'\x7fELF\x02'
 run('smoke',['xvfb-run','-a',binary,S/'host','--smoke'],'NAME167_SMOKE_HOST_PASS')
assert before==inputs(),'QA changed sources'
(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n')
print('NAME167_'+mode.upper()+'_PASS',flush=True)
