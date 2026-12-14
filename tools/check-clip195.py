#!/usr/bin/env python3
"""195 alpha fast path; rejected scissor reproducer, exact194 oracle, actual Host."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('clip195-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None,cwd=R):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd,env=E,capture_output=True,text=True,timeout=1800);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2400:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
flags=['-std=c++17','-O2','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
def inputs():return {str(p.relative_to(R)):sha(p) for folder in ('src','tests','assets') for p in(R/folder).rglob('*') if p.is_file()}
PINNED={'src/journey_host.hpp': 'c46242313e2c677a065f4ca7526419c15bbe31721212a74ee6e899ea0c520509', 'src/journey_rect_alpha.hpp': '93fc7cd3c1fadae759ef0ef0e8d7beab74506621392f24a69045312c5cf1194c', 'src/build_identity.hpp': '3cff667ad6bdcc5e2adc386b5947eaf2ff5e94da6b9a562527c71ec28db870f6'}


if mode=='focused':
 old=lambda n:subprocess.check_output(['git','show','ronda-194:'+n],cwd=R)
 for n,h in PINNED.items():assert sha(R/n)==h,('product changed since measured candidate',n)
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-194','--','src','tests','assets'],cwd=R,text=True).splitlines():
  if n in PINNED:continue
  current=(R/n).read_bytes()
  if n=='src/build_identity.hpp':current=current.replace(b'0.195.0',b'0.194.0')
  assert current==old(n),('owner/format/input/old test changed',n)
 assert not any(b'clip195_rejected' in p.read_bytes() for p in (R/'src').rglob('*') if p.is_file()),'rejected candidate leaked into runtime'
 frozen=inputs();(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n')
 for name,extra in [('cpu',[]),('i686',['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']),('san',['-fsanitize=address,undefined','-fno-omit-frame-pointer','-no-pie'])]:
  run(name+'-build',['g++',*flags,*extra,R/'tests/clip195_tests.cpp',*subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split(),'-o',S/name,'-lz'])
  run(name,[S/name]+(['--bench'] if name=='cpu' else []),'CLIP195_CPU_PASS')
 src=(R/'tests/console182_sdl_tests.cpp').read_text();needle='int main(int argc,char**argv)';assert src.count(needle)==1;src=src.replace(needle,'int console182_regression195(int argc,char**argv)');needle='std::string(build::version)=="0.182.0"';assert src.count(needle)==1;src=src.replace(needle,'std::string(build::version)=="0.195.0"')
 replacements={'JourneyCloudsGL':'ReferenceClouds195','JourneyLightingGL':'ReferenceLight195','JourneySurfaceFXGL':'ReferenceFX195','JourneyHarvestGL':'ReferenceHarvest195'}
 headers=[]
 for name in ('journey_clouds_gl.hpp','journey_lighting_gl.hpp','journey_surface_fx_gl.hpp','journey_harvest_gl.hpp'):
  data=old('src/'+name).decode()
  for x,y in replacements.items():data=data.replace(x,y)
  dest=S/('reference-'+name);dest.write_text(data);headers.append(dest)
 ref=old('src/journey_host.hpp').decode();ref=ref[:ref.index('inline std::string readJourneyNative')]
 for x,y in replacements.items():ref=ref.replace(x,y)
 ref=ref.replace('JourneyHost','ReferenceHost195')+'\n} // namespace vy::expedition\n';(S/'reference-host.hpp').write_text(ref)
 combined=S/'combined.cpp';combined.write_text(src+'\n'+''.join('#include "'+str(h)+'"\n' for h in headers)+'#include "'+str(S/'reference-host.hpp')+'"\n#include "'+str(R/'tests/clip195_sdl_tests.cpp')+'"\n')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 run('sdl-build',['g++',*flags,*sdl,'-I'+str(R/'tests'),'-I'+str(R/'src'),combined,'-o',S/'sdl',*libs])
 run('sdl',['xvfb-run','-a',S/'sdl',S/'sdl-cases','unused'],'RENDER195_SDL_PASS')
 E['GALLIUM_DRIVER']='softpipe'
 run('softpipe',['xvfb-run','-a',S/'sdl',S/'softpipe-cases','unused'],'RENDER195_SDL_PASS')
 E.pop('GALLIUM_DRIVER')
 assert frozen==inputs();(S/'sdl-sha256.txt').write_text(sha(S/'sdl')+'\n')
elif mode=='smoke':
 old=base/'clip195-focused';assert json.loads((old/'inputs.json').read_text())==inputs();assert sha(old/'sdl')==(old/'sdl-sha256.txt').read_text().strip()
 run('smoke',['xvfb-run','-a',old/'sdl',S/'cases','unused','--smoke'],'RENDER195_SMOKE_CASES_PASS')
else:raise ValueError(mode)
print('CLIP195_'+mode.upper()+'_PASS')
