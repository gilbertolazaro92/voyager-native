#!/usr/bin/env python3
"""196 presentation-clock FPS, occupied HUD layout and exact outside-badge195 oracle."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('fps196-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None,cwd=R):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd,env=E,capture_output=True,text=True,timeout=1800);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2400:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
flags=['-std=c++17','-O2','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
def inputs():return {str(p.relative_to(R)):sha(p) for folder in ('src','tests','assets') for p in(R/folder).rglob('*') if p.is_file()}
PINNED={'src/journey_host.hpp': '26fb17ec28ba46ddcac2231586b61da3bd7e01c162dc3ad623c923f3ba290f64', 'src/journey_hud.hpp': '40a018edd0f11c369ecaf4816827dda6ed323c46b318258a000527883d08e697', 'src/classic_hud.hpp': 'e646bf6f29109f1e7c66fc96540f377c6137f8ac54a0d340faa74224ccf91669', 'src/fps_counter.hpp': '69da3828d683074f4896d345dd85d4903a1f79e19e3d29a50a4b654b72999401', 'src/fps_hud.hpp': '940ef962f741269af5ef656ba6a780e89a8da69f1b57d0ae6de106f42ddfa9cb', 'src/build_identity.hpp': 'b75a764477a91b80c0bf5f3f24f0b612faf1d01b0dbb69f431ceae29a629689e'}


if mode=='focused':
 old=lambda n:subprocess.check_output(['git','show','ronda-195:'+n],cwd=R)
 for n,h in PINNED.items():assert sha(R/n)==h,('product changed since measured candidate',n)
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-195','--','src','tests','assets'],cwd=R,text=True).splitlines():
  if n in PINNED:continue
  current=(R/n).read_bytes()
  if n=='src/build_identity.hpp':current=current.replace(b'0.196.0',b'0.195.0')
  assert current==old(n),('owner/format/input/old test changed',n)
 frozen=inputs();(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n')
 for name,extra in [('cpu',[]),('i686',['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']),('san',['-fsanitize=address,undefined','-fno-omit-frame-pointer','-no-pie'])]:
  run(name+'-build',['g++',*flags,*extra,R/'tests/fps196_tests.cpp',*subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split(),'-o',S/name,'-lz'])
  run(name,[S/name],'FPS196_CPU_PASS')
 src=(R/'tests/console182_sdl_tests.cpp').read_text();needle='int main(int argc,char**argv)';assert src.count(needle)==1;src=src.replace(needle,'int console182_regression196(int argc,char**argv)');needle='std::string(build::version)=="0.182.0"';assert src.count(needle)==1;src=src.replace(needle,'std::string(build::version)=="0.196.0"')
 hud=old('src/journey_hud.hpp').decode().replace('JourneyHUD {','ReferenceHUD196 {');(S/'reference-hud.hpp').write_text(hud)
 ref=old('src/journey_host.hpp').decode();ref=ref[:ref.index('inline std::string readJourneyNative')];ref=ref.replace('JourneyHUD::','ReferenceHUD196::').replace('JourneyHost','ReferenceHost196')+'\n} // namespace vy::expedition\n';(S/'reference-host.hpp').write_text(ref)
 combined=S/'combined.cpp';combined.write_text(src+'\n#include "'+str(S/'reference-hud.hpp')+'"\n#include "'+str(S/'reference-host.hpp')+'"\n#include "'+str(R/'tests/fps196_sdl_tests.cpp')+'"\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 run('sdl-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),'-I'+str(R/'src'),combined,'-o',S/'sdl',*libs])
 run('sdl',['xvfb-run','-a',S/'sdl',S/'sdl-cases','unused'],'FPS196_SDL_PASS')

 assert frozen==inputs();(S/'sdl-sha256.txt').write_text(sha(S/'sdl')+'\n')
elif mode=='smoke':
 old=base/'fps196-focused';assert json.loads((old/'inputs.json').read_text())==inputs();assert sha(old/'sdl')==(old/'sdl-sha256.txt').read_text().strip()
 run('smoke',['xvfb-run','-a',old/'sdl',S/'cases','unused','--smoke'],'FPS196_SMOKE_CASES_PASS')
else:raise ValueError(mode)
print('FPS196_'+mode.upper()+'_PASS')
