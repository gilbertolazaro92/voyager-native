#!/usr/bin/env python3
"""192 proportionate CPU/actual SDL + unchanged190 regression, no source writes."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('presentation192-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None,cwd=R):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd,env=E,capture_output=True,text=True,timeout=1800);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2000:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
def inputs():return {str(p.relative_to(R)):sha(p) for folder in ('src','tests','assets') for p in(R/folder).rglob('*') if p.is_file()}
def cwd_apps():
 p=S/'app-cwd';p.mkdir();(p/'assets').symlink_to(R/'assets',target_is_directory=True);(p/'qa').mkdir();return p
SWAPS={'src/frontend.hpp': [['#include "settings_ui.hpp"', '#include "settings_ui.hpp"\n#include "presentation_preferences.hpp"'], ['  bool openingPad = false;', '  PresentationPreferences presentation;\n  bool openingPad = false;'], ['    nav.opening.load(openingPath);', '    nav.opening.load(openingPath);\n    presentation.load(openingPath.parent_path() / "presentation.txt");'], ['    } else {\n      if (id >= 1 && id <= 6)', '    } else {\n      if (id == 10) {\n        presentation.reducedTitle = !presentation.reducedTitle;\n        settingsUI.status = presentation.reducedTitle\n            ? (es ? "Solo portada: sin despliegue, franjas ni vaivén."\n                  : "Title only: no deployment, tearing or bobbing.")\n            : (es ? "Animación de portada restaurada. No cambia la introducción."\n                  : "Title animation restored. Intro is unchanged.");\n        if (!diagnostic)\n          try {\n            presentation.save(openingPath.parent_path() / "presentation.txt");\n          } catch (const std::exception &) {\n            settingsUI.status = es ? "Aplicado; no se pudo guardar la preferencia de portada."\n                                   : "Applied; could not save the title preference.";\n          }\n        return;\n      }\n      if (id >= 1 && id <= 6)'], ['    // Original dynamic console:', '    if (presentation.reducedTitle)\n      card = ac ? "shipOpen" : "shipIdle";\n    // Original dynamic console:'], ['102+jr(std::sin(tm*.75))', '102+(presentation.reducedTitle ? 0 : jr(std::sin(tm*.75)))'], ['settingsUI.render(cfg, nav.opening.muted, nav.es())', 'settingsUI.render(cfg, nav.opening.muted, nav.es(), presentation.reducedTitle)']], 'src/settings_ui.hpp': [['      r.push_back({8, {326, 223, 132, 20}});', '      r.push_back({8, {326, 223, 132, 20}});\n      r.push_back({10, {22, 223, 294, 20}});'], ['Canvas render(const Config &cfg, bool muted, bool es) const', 'Canvas render(const Config &cfg, bool muted, bool es, bool reducedTitle = false) const'], ['      uiText(c, tr(es, "Base 480x270; no cambia la ventana", "480x270 base; window size unchanged"),\n             22, 229, "#7f8db0");', '      button(c, control(10).box,\n             reducedTitle ? tr(es, "Portada: reducida", "Title motion: reduced")\n                          : tr(es, "Portada: animada", "Title motion: animated"),\n             focus == 10, reducedTitle);']]}

if mode=='focused':
 old=lambda n:subprocess.check_output(['git','show','ronda-191:'+n],cwd=R)
 for n,h in json.loads((R/'rounds/000192-title-motion.json').read_text())['protect_files'].items():assert sha(Path(n))==h,n
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-191','--','src','tests','assets'],cwd=R,text=True).splitlines():
  current=(R/n).read_bytes()
  if n in SWAPS:
   text=current.decode()
   for before,after in reversed(SWAPS[n]):assert text.count(after)==1,(n,after);text=text.replace(after,before)
   current=text.encode()
  if n=='src/build_identity.hpp':current=current.replace(b'0.192.0',b'0.191.0')
  assert current==old(n),('changed outside exact presentation substitutions',n)
 frozen=inputs();(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n')
 original=Path('/home/user/.cache/voyager-original190')
 manifest=json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())
 for row in manifest['files']:assert sha(original/row['path'])==row['new_sha256'],row['path']
 run('oracle',['node',R/'tools/presentation192-oracle.mjs',original,S/'oracle.txt'],'PRESENTATION192_ORACLE_PASS')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 run('cpu-build',['g++',*flags,*sdl,R/'tests/presentation192_tests.cpp','-o',S/'cpu','-lz'])
 run('cpu',[S/'cpu',S/'cpu-cases',S/'oracle.txt'],'PRESENTATION192_CPU_PASS')
 # Historical settings test retained byte-for-byte; cwd and oracle are scratch.
 run('settings-build',['g++',*flags,*sdl,R/'tests/settings_tests.cpp','-o',S/'settings','-lSDL2','-lz'])
 run('settings-oracle',['node','--no-warnings','--experimental-vm-modules',R/'tools/entry185-oracle.mjs',original,S/'settings-oracle'],'ENTRY185_SETTINGS_ORIGINAL1750_PASS')
 wd=S/'settings-cwd';(wd/'qa').mkdir(parents=True);(wd/'reference').mkdir()
 for n in ('settings-golden.txt','wind-golden.f32'):(wd/'reference'/n).write_bytes((S/'settings-oracle'/n).read_bytes())
 run('settings',[S/'settings'],'settings/audio/view checks',wd)
 src=(R/'tests/opening190_sdl_tests.cpp').read_text();assert src.count('int main(int argc,char**argv)')==1;src=src.replace('int main(int argc,char**argv)','int opening190_regression192(int argc,char**argv)');needle='std::string(build::version)=="0.190.0"';assert src.count(needle)==1;src=src.replace(needle,'std::string(build::version)=="0.192.0"')
 combined=S/'combined.cpp';combined.write_text(src+'\n#define PRESENTATION192_COMBINED\n#include "'+str(R/'tests/presentation192_sdl_tests.cpp')+'"\n')
 run('app-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),combined,'-o',S/'app',*libs])
 r=run('app',['xvfb-run','-a',S/'app',S/'app-cases'],'PRESENTATION192_SDL_PASS',cwd_apps());assert 'OPENING190_SDL_PASS' in r
 assert frozen==inputs();(S/'app-sha256.txt').write_text(sha(S/'app')+'\n')
elif mode=='smoke':
 old=base/'presentation192-focused';assert json.loads((old/'inputs.json').read_text())==inputs();assert sha(old/'app')==(old/'app-sha256.txt').read_text().strip()
 run('smoke',['xvfb-run','-a',old/'app',S/'cases','--smoke'],'PRESENTATION192_SMOKE_CASES_PASS',cwd_apps())
else:raise ValueError(mode)
print('PRESENTATION192_'+mode.upper()+'_PASS')
