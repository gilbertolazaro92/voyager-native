#!/usr/bin/env python3
"""189 classic reference UI, frozen owners/actions/shared Chart; isolated regressions."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('catalog189-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None,cwd=R):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1800:],p.stderr[-2800:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout

def inputs():return {str(p.relative_to(R)):sha(p) for folder in ('src','tests') for p in(R/folder).glob('*') if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
def cwd_for_apps():
 p=S/'app-cwd';p.mkdir();(p/'assets').symlink_to(R/'assets',target_is_directory=True);(p/'qa').mkdir();return p
if mode=='focused':
 plan=json.loads((R/'rounds/000189-classic-catalog.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 allowed={'src/catalog_console.hpp','src/build_identity.hpp'}
 for folder in ('src','tests'):
  for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-188',folder],cwd=R,text=True).splitlines():
   if n not in allowed:assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-188:'+n],cwd=R),n
 old=subprocess.check_output(['git','show','ronda-188:src/catalog_console.hpp'],cwd=R,text=True);now=(R/'src/catalog_console.hpp').read_text().replace('#include "classic_catalog_ui.hpp"\n','');mark=' template<class RectFn,class TextFn,class Line>void draw('
 assert old[:old.index(mark)]==now[:now.index(mark)],'Console input/hit/controls/projection/commands/model changed'
 assert now[now.index(mark):]==''' template<class RectFn,class TextFn,class Line>void draw(bool es,RectFn rect,TextFn text,Line line)const{
  if(!open||!system)return;
  if(galaxyView)ClassicCatalogUI::galaxy(*this,es,rect,text);
  else ClassicCatalogUI::local(*this,es,rect,text,line);
 }
};
} // namespace vy::survey
''','Console render delegate has unexpected side effects'
 for n,h in json.loads((R/'assets/RUNTIME-SHA256.json').read_text()).items():assert sha(R/'assets'/n)==h,n
 original=Path('/home/user/.cache/voyager-original187')
 if not(original/'src/game/starmap_ui.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 expected={r['path']:r['new_sha256'] for r in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 sources=['src/game/'+n+'.js' for n in ('starsystem','starmap_ui','atlas_chart','galaxy_ui','util','celestial','yard_plan','meadow_watch')]
 for n in sources:assert sha(original/n)==expected[n],n
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/n) for n in sources},indent=2)+'\n')
 oracle=S/'oracle';run('original-oracle',['node','--experimental-vm-modules','--no-warnings',R/'tools/catalog189-oracle.mjs',original,oracle],'CATALOG189_ORIGINAL_ORACLE_PASS rows=22')
 run('cpu-build',['g++',*flags,R/'tests/catalog189_tests.cpp','-o',S/'cpu','-lz']);run('cpu',[S/'cpu',oracle],'CATALOG189_CPU_PASS')
 # Literal historical CPU assertions, original preserved1.6.11 corpus, no regenerated goldens.
 manifest=json.loads((R/'reference/stellar-1.6.11/manifest.json').read_text())
 for n,h in manifest['files'].items():assert sha(R/'reference/stellar-1.6.11'/n)==h,n
 for name,source,marker in [('reg59cpu','catalog_console_tests.cpp','CONSOLE59_CPU_PASS'),('reg66cpu','stellar66_tests.cpp','STELLAR66_CPU_PASS')]:
  run(name+'-build',['g++',*flags,R/'tests'/source,'-o',S/name,'-lz']);run(name,[S/name],marker)
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 frozen=inputs();(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n')
 # Both historical App suites keep literal assertions. Entry names and their
 # implicit main return0 are source adapters outside the repository; historical
 # persistence fixtures are supplied explicitly below without changing assertions.
 s59=(R/'tests/catalog_console_game_tests.cpp').read_text();needle='int main(){try{';assert s59.count(needle)==1;s59=s59.replace(needle,'int reg59app189(){try{');needle=' NO_TRAVEL=1\\n";';assert s59.count(needle)==1;s59=s59.replace(needle,needle+'\n return 0;')
 s66=(R/'tests/stellar66_game_tests.cpp').read_text();prefix='#define main voyager_application_entry\n#include "../src/main.cpp"\n#undef main\n';assert s66.startswith(prefix);s66=s66[len(prefix):];needle='int main(){try{';assert s66.count(needle)==1;s66=s66.replace(needle,'int reg66app189(){try{');needle=' NO_TRAVEL_OR_FUEL=1\\n";';assert s66.count(needle)==1;s66=s66.replace(needle,needle+'\n return 0;')
 # Fresh geology has emitted Native30 since115; do not weaken version27..29
 # assertions or regenerate old saves. Load genuine preserved App066/072 fixtures.
 fixture=R/'reference/handoff-native-072';fm=json.loads((fixture/'manifest.json').read_text())
 for n,h in fm['files'].items():assert sha(fixture/n)==h,n
 needle='auto persistence=[&](int version){';assert s66.count(needle)==1
 s66=s66.replace(needle,needle+'a.restoreRecord(readPrototype(std::filesystem::path("'+str(fixture)+'")/("native"+std::to_string(version)+".vyn")));')

 combined=S/'combined.cpp';combined.write_text(s59+'\n'+s66+'\n#define CATALOG189_COMBINED\n#include "'+str(R/'tests/catalog189_sdl_tests.cpp')+'"\n')
 run('app-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),combined,'-o',S/'app',*libs]);cwd=cwd_for_apps();r=run('app',['xvfb-run','-a',S/'app',S/'app-cases'],'CATALOG189_SDL_PASS',cwd);assert 'CONSOLE59_APP_PASS' in r and 'STELLAR66_APP_PASS' in r
 # Shared Chart is byte-literal188; actual normal-game consumer remains valid.
 src=(R/'tests/navigation179_sdl_tests.cpp').read_text();needle='std::string(build::version)=="0.179.0"';assert src.count(needle)==1;adapter=S/'reg179.cpp';adapter.write_text(src.replace(needle,'std::string(build::version)=="0.189.0"'))
 run('reg179-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),adapter,'-o',S/'reg179',*libs]);run('reg179',['xvfb-run','-a',S/'reg179',S/'reg179-cases'],'NAVIGATION179_SDL_PASS')
 assert frozen==inputs();(S/'binaries.json').write_text(json.dumps({n:sha(S/n) for n in ('app','reg179')},indent=2)+'\n');run('diff-check',['git','diff','--check'])
elif mode=='smoke':
 old=base/'catalog189-focused';assert json.loads((old/'inputs.json').read_text())==inputs()
 for n,h in json.loads((old/'binaries.json').read_text()).items():assert sha(old/n)==h
 run('smoke',['xvfb-run','-a',old/'app',S/'cases','--smoke'],'CATALOG189_SMOKE_CASES_PASS',cwd_for_apps())
else:raise ValueError(mode)
print('CATALOG189_'+mode.upper()+'_PASS')
