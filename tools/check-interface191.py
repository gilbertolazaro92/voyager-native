#!/usr/bin/env python3
"""Integrated191: exact render-only main boundary, CPU ABIs/san, actual App+Host."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('interface191-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64:thread_local_quarantine_size_kb=256:malloc_context_size=20',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None,cwd=R):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd,env=E,capture_output=True,text=True,timeout=2100);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2400:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout

def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
def cwd_for_apps():
 p=S/'app-cwd';p.mkdir();(p/'assets').symlink_to(R/'assets',target_is_directory=True);(p/'qa').mkdir();return p
if mode=='focused':
 plan=json.loads((R/'rounds/000191-integrated-interface.json').read_text())
 for n,h in plan['protect_files'].items():assert sha(Path(n))==h,n
 old=lambda n:subprocess.check_output(['git','show','ronda-190:'+n],cwd=R,text=True)
 allowed={'src/main.cpp','src/frontend.hpp','src/classic_hud.hpp','src/startup_console.hpp','src/build_identity.hpp'}
 for folder in ('src','tests'):
  for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-190',folder],cwd=R,text=True).splitlines():
   if n not in allowed:assert (R/n).read_text()==old(n),n
 s=(R/'src/main.cpp').read_text();a='    if(!startup::ClassicHUD::recoveryLayer(front.nav.page==startup::Page::Game,help,settings))return;';assert s.count(a)==1;assert s.replace(a,'    if(front.nav.page!=startup::Page::Game)return;')==old('src/main.cpp'),'App outside one drawReturnHUD guard changed'
 s=(R/'src/classic_hud.hpp').read_text();a=' static constexpr bool recoveryLayer(bool game,bool help,bool settings){return game&&!help&&!settings;}\n';assert s.count(a)==1;assert s.replace(a,'')==old('src/classic_hud.hpp')
 s=(R/'src/startup_console.hpp').read_text();a=' static std::string menuHint(bool es,bool pad){return std::string(pad?(es?"CRUCETA / A":"D-PAD / A"):(es?"FLECHAS / ENTER":"ARROWS / ENTER"))+(pad?" / B":" / ESC");}\n';assert s.count(a)==1;assert s.replace(a,'')==old('src/startup_console.hpp')
 s=(R/'src/frontend.hpp').read_text()
 for a,b in [('std::string key = lang + std::to_string(int(saved)) + std::to_string(int(openingPad));','std::string key = lang + std::to_string(int(saved));'),('||(e.type==SDL_MOUSEMOTION&&(e.motion.xrel||e.motion.yrel))||e.type==SDL_MOUSEBUTTONDOWN)openingPad=false;','||e.type==SDL_MOUSEMOTION||e.type==SDL_MOUSEBUTTONDOWN)openingPad=false;'),('    if(openingPad&&pads.handles.empty())openingPad=false;\n',''),('uiText(c,StartupConsole::menuHint(nav.es(),openingPad),240,260,"#f7ecd1",1);','uiText(c,nav.es()?"FLECHAS / ENTER / ESC":"ARROWS / ENTER / ESC",240,260,"#f7ecd1",1);')]:
  assert s.count(a)==1,a;s=s.replace(a,b)
 assert s==old('src/frontend.hpp'),'Frontend actions, gates, IO, timeline or owners changed'
 for n,h in json.loads((R/'assets/RUNTIME-SHA256.json').read_text()).items():assert sha(R/'assets'/n)==h,n
 original=Path('/home/user/.cache/voyager-original190')
 if not(original/'src/game/texts.js').exists():run('restore1750',[sys.executable,R/'tools/restore-base1750.py',original],'ORIGINAL1750_RESTORED_PASS')
 expected={r['path']:r['new_sha256']for r in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 for n,h in expected.items():assert sha(original/n)==h,n
 (S/'original-hashes.json').write_text(json.dumps({n:sha(original/n)for n in expected},indent=2)+'\n')
 run('footer-oracle',['node',R/'tools/interface191-oracle.mjs',original,S/'oracle'],'INTERFACE191_ORIGINAL_ORACLE_PASS footer_labels=4');run('hud-oracle',['node',R/'tools/classic186-oracle.mjs',original,S/'oracle'],'CLASSIC186_ORIGINAL_ORACLE_PASS rows=44')
 (S/'inputs.json').write_text(json.dumps(inputs(),indent=2)+'\n');run('diff-check',['git','diff','--check'])
elif mode in ('native','i686','sanitizers'):
 assert json.loads((base/'interface191-focused/inputs.json').read_text())==inputs()
 extra={'native':[],'i686':['-m32','-march=atom','-msse2','-mfpmath=sse'],'sanitizers':['-fsanitize=address,undefined','-fno-omit-frame-pointer']}[mode]
 run('cpu-build',['g++',*flags,*extra,R/'tests/interface191_tests.cpp','-o',S/'cpu','-lz']);r=run('cpu',[S/'cpu',base/'interface191-focused/oracle'],'INTERFACE191_CPU_PASS');assert ('bits=32'if mode=='i686'else'bits=64')in r and 'CLASSIC186_CPU_PASS'in r
elif mode=='sdl':
 frozen=inputs();assert json.loads((base/'interface191-focused/inputs.json').read_text())==frozen
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 # Entry names and identity are adapters in scratch ONLY; every old assertion
 # and fixture remains literal. No old checkers, absent goldens or source writes.
 def rename(src,name):
  needle='int main(int argc,char**argv)';assert src.count(needle)==1;return src.replace(needle,'int '+name+'(int argc,char**argv)')
 src=rename((R/'tests/title119_app_tests.cpp').read_text(),'entry119_regression')
 r185=(R/'tests/entry185_sdl_tests.cpp').read_text();assert r185.count('std::string(build::version)=="0.185.0"')==1;r185=rename(r185.replace('std::string(build::version)=="0.185.0"','std::string(build::version)=="0.191.0"'),'entry185_regression190')
 r188=rename((R/'tests/secondary188_sdl_tests.cpp').read_text(),'secondary188_regression190')
 r190=(R/'tests/opening190_sdl_tests.cpp').read_text();assert r190.count('std::string(build::version)=="0.190.0"')==1;r190=rename(r190.replace('std::string(build::version)=="0.190.0"','std::string(build::version)=="0.191.0"'),'opening190_regression191')
 def unwrap(src):
  prefix='#define main voyager_application_entry\n#include "../src/main.cpp"\n#undef main\n';assert src.startswith(prefix);return src[len(prefix):]
 guide=unwrap((R/'tests/pc_guide_game_tests.cpp').read_text());assert guide.count('int main()')==1;guide=guide.replace('int main()','int guide_regression191()');marker='<< " bits=" << sizeof(void *) * 8 << " GL_ERRORS=0\\n";';assert guide.count(marker)==1;guide=guide.replace(marker,marker+'\n    return 0;')
 pointer=unwrap((R/'tests/pack_pointer_game_tests.cpp').read_text());assert pointer.count('int main(int argc, char **argv)')==1;pointer=pointer.replace('int main(int argc, char **argv)','int pointer187_regression(int argc, char **argv)');assert pointer.count(marker)==1;pointer=pointer.replace(marker,marker+'\n    return 0;')
 r187=rename((R/'tests/classic187_sdl_tests.cpp').read_text(),'classic187_regression191')
 combined=S/'combined.cpp';combined.write_text(src+'\n#define ENTRY185_COMBINED\n'+r185+'\n#define SECONDARY188_COMBINED\n'+r188+'\n#define OPENING190_COMBINED\n'+r190+'\n'+guide+'\n'+pointer+'\n#define CLASSIC187_COMBINED\n'+r187+'\n#define INTERFACE191_COMBINED\n#include "'+str(R/'tests/interface191_sdl_tests.cpp')+'"\n')
 run('app-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),combined,'-o',S/'app',*libs]);r=run('app',['xvfb-run','-a',S/'app',S/'app-cases'],'INTERFACE191_SDL_PASS',cwd_for_apps());assert all(m in r for m in ('OPENING190_SDL_PASS','ENTRY185_SDL_PASS','TITLE119_APP_PASS','SECONDARY188_SDL_PASS','PC_GUIDE_APP_PASS','CLASSIC187_SDL_PASS','PASS pack pointer App'))
 # Normal Host's actual routes/checkpoints/overlays remain a separate consumer.
 src=(R/'tests/console182_sdl_tests.cpp').read_text();needle='std::string(build::version)=="0.182.0"';assert src.count(needle)==1;host=S/'host182.cpp';host.write_text(src.replace(needle,'std::string(build::version)=="0.191.0"'))
 run('host-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),host,'-o',S/'host',*libs]);run('host',['xvfb-run','-a',S/'host',S/'host-cases'],'CONSOLE182_SDL_PASS')
 assert frozen==inputs();(S/'binaries.json').write_text(json.dumps({n:sha(S/n)for n in ('app','host')},indent=2)+'\n')
elif mode=='smoke':
 assert json.loads((base/'interface191-focused/inputs.json').read_text())==inputs();old=base/'interface191-sdl'
 for n,h in json.loads((old/'binaries.json').read_text()).items():assert sha(old/n)==h
 run('smoke',['xvfb-run','-a',old/'app',S/'cases','--smoke'],'INTERFACE191_SMOKE_CASES_PASS',cwd_for_apps())
else:raise ValueError(mode)
print('INTERFACE191_'+mode.upper()+'_PASS')
