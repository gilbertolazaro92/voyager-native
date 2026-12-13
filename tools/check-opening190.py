#!/usr/bin/env python3
"""190: original1750 fresh cabin/control oracle, frozen gameplay, actual App/regressions."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('opening190-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None,cwd=R):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2300:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout

def inputs():return {str(p.relative_to(R)):sha(p) for folder in ('src','tests') for p in(R/folder).glob('*') if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
def cwd_for_apps():
 p=S/'app-cwd';p.mkdir();(p/'assets').symlink_to(R/'assets',target_is_directory=True);(p/'qa').mkdir();return p
if mode=='focused':
 plan=json.loads((R/'rounds/000190-opening-interface.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 allowed={'src/frontend.hpp','src/startup_film.hpp','src/build_identity.hpp'}
 old=lambda n:subprocess.check_output(['git','show','ronda-189:'+n],cwd=R,text=True)
 for folder in ('src','tests'):
  for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-189',folder],cwd=R,text=True).splitlines():
   if n not in allowed:assert (R/n).read_text()==old(n),n
 # Reverse the exact presentation substitutions, then compare ENTIRE files:
 # all preexisting event handlers, save IO, commands, startup gates, audio and
 # gameplay remain literal189. Only a three-line last-input legend prelude is new.
 s=(R/'src/frontend.hpp').read_text()
 for a,b in [
 ('  bool openingPad = false; // Last deliberate input; transient legend only.\n',''),
 ('    if(e.type==SDL_CONTROLLERBUTTONDOWN)openingPad=true;\n    else if((e.type==SDL_KEYDOWN&&!e.key.repeat)||e.type==SDL_MOUSEMOTION||e.type==SDL_MOUSEBUTTONDOWN)openingPad=false;\n    else if(e.type==SDL_CONTROLLERDEVICEREMOVED)openingPad=false;\n',''),
 ('return i == 2 ? OpeningUI::cabin(480,270,false).sound : OpeningUI::cabin(480,270,false).keys[i];','return i == 2 ? choose_sound[0] : choose_keys[i];'),
 ('return i == 1 ? OpeningUI::cabin(480,270,true).sound : OpeningUI::cabin(480,270,true).keys[0];','return i == 1 ? ready_sound[0] : ready_keys[0];'),
 ('return i == 1 ? OpeningUI::keys(480,270,nav.es(),openingPad).sound : OpeningUI::keys(480,270,nav.es(),openingPad).skip;','return i == 1 ? filmSound : (nav.es() ? skip_es : skip_en);'),
 ('&cachedFilmMenu,openingPad);','&cachedFilmMenu);')]:
  assert s.count(a)==1,a;s=s.replace(a,b)
 assert s==old('src/frontend.hpp'),'Frontend non-presentation code changed'
 a=old('src/startup_film.hpp');b=(R/'src/startup_film.hpp').read_text().replace('#include "opening_ui.hpp"\n','').replace('Canvas *menu = nullptr, bool pad = false)','Canvas *menu = nullptr)')
 start=a.index('    p->draw(c,\n            std::string("filmKeys_")');end=a.index('    if (t >= 30',start)
 b=b.replace('    OpeningUI::drawKeys(c,OpeningUI::keys(480,270,es,pad),index,muted,hold);\n',a[start:end]);assert a==b,'Film landscape/captions/timeline/transition changed'
 for n,h in json.loads((R/'assets/RUNTIME-SHA256.json').read_text()).items():assert sha(R/'assets'/n)==h,n
 original=Path('/home/user/.cache/voyager-original190')
 if not(original/'src/game/intro_cabin.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 expected={r['path']:r['new_sha256'] for r in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 # Verify complete original tree manifest before any VM loads transitive modules.
 for n,h in expected.items():assert sha(original/n)==h,n
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/n) for n in expected},indent=2)+'\n')
 same=['intro_cabin','intro_film','intro_land','intro_type','intro_score','intro_state','title_signal','land_ink','land_horizon','land_flora','prairie_art','wheel_art','eva_model','supply_art','selene_art','celestial','alondra_model','equipment_ink']
 for n in same:assert (original/'src/game'/(n+'.js')).read_bytes()==(R/'reference/original-1.6.7/src/game'/(n+'.js')).read_bytes(),n
 for n in ('font.py','font_extra.py','assets/logo.png'):assert (original/n).read_bytes()==(R/'reference/original-1.6.7'/n).read_bytes(),n
 # Generate font data in scratch, not historical startup.json or generated assets.
 run('font',[sys.executable,'-c',"import sys,json;sys.path.insert(0,sys.argv[1]);import art;open(sys.argv[2],'w').write(json.dumps(art.build_assets()['font']))",original,S/'font.json'])
 oracle=S/'oracle';run('original-oracle',['node','--experimental-vm-modules','--no-warnings',R/'tools/opening190-oracle.mjs',original,oracle,S/'font.json'],'OPENING190_ORIGINAL_ORACLE_PASS')
 run('cpu-build',['g++',*flags,R/'tests/opening190_tests.cpp','-o',S/'cpu','-lz']);run('cpu',[S/'cpu',oracle],'OPENING190_CPU_PASS')
 # Old startup test keeps all assertions; only its missing old gate/signal input
 # is supplied afresh by unchanged original1750 functions, explicitly labelled.
 golden=S/'startup-original1750';(golden/'reference').mkdir(parents=True)
 script='''import fs from 'node:fs';import vm from 'node:vm';const [r,o]=process.argv.slice(1);const read=n=>fs.readFileSync(r+'/src/game/'+n+'.js','utf8').replace(/^import[\\s\\S]*?;/gm,'').replace(/export /g,'');const c=vm.createContext({});vm.runInContext(read('intro_state')+';globalThis.Opening=FirstOpening;'+read('title_signal')+';globalThis.signal=titleSignal;',c);let lines=[];for(const mark of ['', 'done','pending:es','pending:en','bad'])for(const lang of ['', 'es','en','bad'])for(const has of [false,true]){const a=new c.Opening({getItem(k){return k==='voyager.presentation.v1'?mark:lang}});lines.push(['gate',mark||'_',lang||'_',+has,a.gate({hasAny(){return has},cross:false})].join(' '));}for(const t of [-1,0,.999,1,1.5,1.999,2,3.999,4,4.124,4.125,4.249,4.25,24.99,25,26,28,28.25,100]){const a=c.signal(t);lines.push(['signal',t,['idle','deploy','show','glitch'].indexOf(a.phase),a.u,+a.ac].join(' '));}fs.writeFileSync(o,lines.join('\\n')+'\\n');'''
 run('startup-vectors',['node','--input-type=module','-e',script,original,golden/'reference/startup-golden.txt'])
 run('startup-build',['g++',*flags,R/'tests/startup_tests.cpp','-o',S/'startup','-lz','-lSDL2']);run('startup',[S/'startup'],'startup checks',golden)
 frozen=inputs();(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 src=(R/'tests/title119_app_tests.cpp').read_text().replace('int main(int argc,char**argv)','int entry119_regression(int argc,char**argv)')
 reg185=(R/'tests/entry185_sdl_tests.cpp').read_text().replace('std::string(build::version)=="0.185.0"','std::string(build::version)=="0.190.0"').replace('int main(int argc,char**argv)','int entry185_regression190(int argc,char**argv)')
 reg188=(R/'tests/secondary188_sdl_tests.cpp').read_text().replace('int main(int argc,char**argv)','int secondary188_regression190(int argc,char**argv)')
 combined=S/'combined.cpp';combined.write_text(src+'\n#define ENTRY185_COMBINED\n'+reg185+'\n#define SECONDARY188_COMBINED\n'+reg188+'\n#define OPENING190_COMBINED\n#include "'+str(R/'tests/opening190_sdl_tests.cpp')+'"\n')
 run('app-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),combined,'-o',S/'app',*libs]);r=run('app',['xvfb-run','-a',S/'app',S/'app-cases'],'OPENING190_SDL_PASS',cwd_for_apps());assert all(m in r for m in ('ENTRY185_SDL_PASS','TITLE119_APP_PASS','SECONDARY188_SDL_PASS'))
 assert frozen==inputs();(S/'binaries.json').write_text(json.dumps({'app':sha(S/'app')},indent=2)+'\n');run('diff-check',['git','diff','--check'])
elif mode=='smoke':
 old=base/'opening190-focused';assert json.loads((old/'inputs.json').read_text())==inputs()
 for n,h in json.loads((old/'binaries.json').read_text()).items():assert sha(old/n)==h
 run('smoke',['xvfb-run','-a',old/'app',S/'cases','--smoke'],'OPENING190_SMOKE_CASES_PASS',cwd_for_apps())
else:raise ValueError(mode)
print('OPENING190_'+mode.upper()+'_PASS')
