#!/usr/bin/env python3
"""210 bounded graphics preferences, literal209 rendering, real SDL pause controls."""
from pathlib import Path
import os,sys,subprocess,json,hashlib,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();assert mode in ('focused','smoke')and not base.is_relative_to(R)
S=base/('graphics210-'+mode);S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests','assets','tools','reference')for p in(R/folder).rglob('*')if p.is_file()and '__pycache__'not in p.parts}
frozen=inputs();E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1',VOYAGER_DIAGNOSTICS='0',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2000);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-3000:],p.stderr[-3000:],flush=True);assert p.returncode==0 and not p.stderr,name;assert marker is None or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384','-I'+str(S),'-I'+str(R/'src'),'-I'+str(R/'tests')]
def build(name,source,extra=(),graphics=False):
 out=S/name;libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']if graphics else ['-lz'];sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split()if graphics else [];run(name+'-build',['g++',*flags,*extra,*sdl,source,'-o',out,*libs]);return out
if mode=='focused':
 plan=json.loads((R/'rounds/000210-graphics-effects.json').read_text());allowed=set(plan['changes'])
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-209','--','src','tests','assets'],cwd=R,text=True).splitlines():
  if n not in allowed:assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-209:'+n],cwd=R),n
 literal={}
 def old(n):
  text=subprocess.check_output(['git','show','ronda-209:src/'+n],cwd=R,text=True);literal[n]=hashlib.sha256(text.encode()).hexdigest();return text
 def write(n,s):(S/('reference-'+n+'210.hpp')).write_text(s)
 write('background',old('journey_background.hpp').replace('JourneyBackground','ReferenceBackground210'))
 write('terrain',old('journey_terrain.hpp').replace('JourneyTerrain','ReferenceTerrain210'))
 write('weather',old('weather.hpp').replace('namespace vy::weather','namespace vy::referenceweather210'))
 write('terrain-gl',old('journey_terrain_gl.hpp').replace('JourneyTerrainGL','REFGL').replace('JourneyTerrain','ReferenceTerrain210').replace('REFGL','ReferenceTerrainGL210'))
 write('clouds',old('journey_clouds_gl.hpp').replace('JourneyCloudsGL','ReferenceCloudsGL210'))
 env=old('journey_environment.hpp');write('environment',env[:env.index('// Private presentation preference')].replace('JourneyEnvironment','ReferenceEnvironment210')+'}\n')
 h=old('journey_host.hpp');h=h[:h.index('inline std::string readJourneyNative')].replace('JourneyHost','ReferenceHost210').replace('JourneyTerrainGL','REFGL').replace('JourneyTerrain','ReferenceTerrain210').replace('REFGL','ReferenceTerrainGL210').replace('JourneyBackground','ReferenceBackground210').replace('JourneyCloudsGL','ReferenceCloudsGL210').replace('JourneyEnvironment','ReferenceEnvironment210')
 write('host',''.join('#include "reference-'+n+'210.hpp"\n'for n in ['background','terrain','terrain-gl','clouds','environment'])+h+'\n}\n')
 for name,extra in [('cpu',[]),('i686',['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']),('san',['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie'])]:run(name,[build(name,R/'tests/graphics210_tests.cpp',extra),S/(name+'-cases')],'GRAPHICS210_CPU_PASS')
 run('app-syntax',['g++',*flags,*subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split(),'-fsyntax-only',R/'src/main.cpp'])
 exe=build('sdl',R/'tests/graphics210_sdl_tests.cpp',graphics=True);run('sdl',['xvfb-run','-a',exe,S/'cases'],'GRAPHICS210_SDL_PASS')
 regression=build('ui203',R/'tests/ui203_sdl_tests.cpp',graphics=True);(S/'ui203-sha256.txt').write_text(sha(regression)+'\n')
 (S/'oracle-provenance.json').write_text(json.dumps({'baseline':'20444f78832bc47b72b1ef344d0100d0cc8539b5','literal209_sha256':literal,'adaptation':'Only class/namespace identifiers and extracted environment struct; historical defaults are not regenerated with new profiles.'},indent=2)+'\n')
else:
 prior=base/'graphics210-focused';assert frozen==json.loads((prior/'inputs.json').read_text());exe=prior/'ui203';assert sha(exe)==(prior/'ui203-sha256.txt').read_text().strip();run('ui203-regression-real-save-auto-legacy-selene',['xvfb-run','-a',exe,S/'cases'],'UI203_SDL_HOST_PASS')
assert frozen==inputs(),'QA altered source/reference';(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n');print('GRAPHICS210_'+mode.upper()+'_PASS',flush=True)
