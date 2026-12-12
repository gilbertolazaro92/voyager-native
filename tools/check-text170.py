#!/usr/bin/env python3
"""170 presentation-only focused CPU64/32/san + realSDL64/32 and save/reload smoke."""
from pathlib import Path
import os,sys,subprocess,time,json,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('text170-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(runtime),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),XDG_CACHE_HOME=str(S/'cache'))
def run(name,args,marker=None,env=None,cwd=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd or R,env=env or E,capture_output=True,text=True,timeout=3000);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2200:],p.stderr[-2500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert marker is None or marker in p.stdout,name;return p.stdout
def audit():
 p=json.loads((R/'rounds/000170-small-window-text.json').read_text())
 for n,h in p['protect_files'].items():assert sha(Path(n))==h,n
 assert subprocess.check_output(['git','rev-parse','ronda-169'],cwd=R,text=True).strip()=='7e25d803e69f7ac4bb1e20c5600cebfe45f1e83a'
 for n in ('src/main.cpp','src/state.hpp','src/presentation_view.hpp','src/frontend.hpp','src/journey_panel.hpp','src/journey_scene.hpp','src/journey.hpp','src/surface_flight_owner.hpp','src/return_flight.hpp'):
  assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-169:'+n],cwd=R),n
 old=subprocess.check_output(['git','show','ronda-169:tests/name167_sdl_tests.cpp'],cwd=R,text=True)
 assert (R/'tests/name167_sdl_tests.cpp').read_text().replace('#ifndef VY167_SDL_ENTRY\n#define VY167_SDL_ENTRY main\n#endif\nint VY167_SDL_ENTRY(', 'int main(')==old
 for n,h in json.loads((R/'assets/RUNTIME-SHA256.json').read_text()).items():assert sha(R/'assets'/n)==h
 run('diff-check',['git','diff','--check'])
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests')for p in(R/folder).glob('*')if p.is_file()}
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
if mode=='cpu':
 audit()
 for arch in ('native','i686','sanitizers'):
  f=list(flags);env=E.copy()
  if arch=='i686':f+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
  if arch=='sanitizers':f+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie'];env.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64:thread_local_quarantine_size_kb=256:malloc_context_size=20',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
  B=S/arch;run(arch+'-build',['g++',*f,R/'tests/text170_tests.cpp','-o',B],env=env);run(arch,[B],'TEXT170_CPU_CASES_PASS',env)
 print('TEXT170_CPU_MATRIX_PASS')
elif mode=='sdl':
 manifest=inputs();(S/'inputs.json').write_text(json.dumps(manifest,indent=2)+'\n')
 for arch in ('native','i686'):
  f=list(flags);f[1]='-O0';env=E.copy()
  if arch=='i686':f+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse'];env['PKG_CONFIG_LIBDIR']='/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig'
  else:env.pop('PKG_CONFIG_LIBDIR',None)
  sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],env=env,text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],env=env,text=True).split()+['-lz'];B=S/arch
  run(arch+'-build',['g++',*f,*sdl,R/'tests/text170_sdl_tests.cpp','-o',B,*libs],env=env)
  assert B.read_bytes()[:5]==(b'\x7fELF\x01'if arch=='i686'else b'\x7fELF\x02')
  run(arch,['xvfb-run','-a',B,S/(arch+'-cases')],'TEXT170_SDL_CASES_PASS',env)
 assert manifest==inputs();(S/'binaries.json').write_text(json.dumps({a:sha(S/a)for a in ('native','i686')},indent=2)+'\n')
 print('TEXT170_SDL_MATRIX_PASS')
elif mode=='smoke':
 old=base/'text170-sdl';assert json.loads((old/'inputs.json').read_text())==inputs();B=old/'native';assert sha(B)==json.loads((old/'binaries.json').read_text())['native']
 run('save-reload-smoke',['xvfb-run','-a',B,S/'cases','--smoke'],'TEXT170_SMOKE_CASES_PASS')
 print('TEXT170_SMOKE_PASS')
else:raise ValueError(mode)
