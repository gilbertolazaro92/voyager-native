#!/usr/bin/env python3
"""213 complete consumer matrix: exact classic212 graphics, contexts/32/SAN, real App save/load."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time,zipfile,statistics
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();assert mode in ('focused','native','i686','san','sdl','smoke')and not base.is_relative_to(R)
S=base/('classic213-'+mode);S.mkdir(parents=True,exist_ok=False);P=base/'classic213-focused'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def inputs():return {str(p.relative_to(R)):sha(p)for d in ('src','tests','tools','assets','reference')for p in(R/d).rglob('*')if p.is_file()and '__pycache__'not in p.parts}
frozen=inputs();E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1',VOYAGER_DIAGNOSTICS='0',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'))
def run(name,args,marker=None,env=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=env or E,capture_output=True,text=True,timeout=2400);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2200:],p.stderr[-2500:],flush=True);assert p.returncode==0 and not p.stderr,name;assert marker is None or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384','-I'+str(P),'-I'+str(R/'src'),'-I'+str(R/'tests')]
if mode=='native':flags[1]='-O2'
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='san':flags[1]='-O0';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
def build(name,source,graphics=False):
 out=S/name;sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split()if graphics else [];libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']if graphics else ['-lz'];run(name+'-build',['g++',*flags,*sdl,source,'-o',out,*libs]);return out
old=lambda n:subprocess.check_output(['git','show','ronda-212:src/'+n],cwd=R,text=True)
if mode=='focused':
 assert subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip()=='4d8d9d385e7e3ab05288d1842784bb2e86134044';plan=json.loads((R/'rounds/000213-classic-render-context.json').read_text());allowed=set(plan['changes'])
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-212','--','src','tests','assets'],cwd=R,text=True).splitlines():
  if n not in allowed:assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-212:'+n],cwd=R),n
 art=old('visual_renderer.hpp');a=art.index('  void sky(');b=art.index('  int currentStars=',a);c=art.index('  void foliage(');d=art.index('\n};',c);(S/'reference-sceneart213.hpp').write_text('#pragma once\nstruct ReferenceSceneArt213:SceneArt{\n'+art[a:b]+art[c:d]+'\n};\n');(S/'baseline-visual_renderer213.hpp').write_text(art);(S/'baseline-entry.cpp').write_text(old('main.cpp').replace('#include "visual_renderer.hpp"','#include "baseline-visual_renderer213.hpp"'))
 (S/'oracle-provenance.json').write_text(json.dumps({'baseline':'4d8d9d385e7e3ab05288d1842784bb2e86134044','literal212_sha256':{n:hashlib.sha256(old(n).encode()).hexdigest()for n in ['main.cpp','visual_renderer.hpp','native_background.hpp','flora_spatial_index.hpp']},'SDL_reference':'Literal sky+foliage212 methods inherited unchanged image/terrain helpers; complete entry212 has literal visual_renderer212; all other src/tests/assets audited literal212 except version/context/current SceneArt','CPU_reference':'Unchanged background::sky212 and independent flat original-order flora loop'},indent=2)+'\n')
else:
 assert frozen==json.loads((P/'inputs.json').read_text())
 if mode in ('native','i686','san'):
  run('contexts',[build('contexts',R/'tests/classic213_tests.cpp'),*(['bench']if mode=='native'else [])],'CLASSIC213_CPU_PASS')
  Z=R/'reference/frozen201-data-only.zip';assert sha(Z)=='9bf411712ae3b04e89690520671fa3fd07f141596f24546b20bee9049b5e4f84'
  with zipfile.ZipFile(Z)as z:
   for src,dst in [('selene.native','frozen201.native'),('selene.vyjourney','frozen201.journey')]:
    names=[n for n in z.namelist()if n.endswith('/demo/'+src)];assert len(names)==1;(S/dst).write_bytes(z.read(names[0]))
  run('ui203-regression',[build('ui203',R/'tests/ui203_tests.cpp'),'test',S/'ui203-cases'],'UI203_CPU_PASS')
 elif mode=='sdl':
  run('sdl',['xvfb-run','-a',build('sdl',R/'tests/classic213_sdl_tests.cpp',True),S/'cases'],'CLASSIC213_SDL_PASS')
  run('ui203-host',['xvfb-run','-a',build('ui203',R/'tests/ui203_sdl_tests.cpp',True),S/'ui203-cases'],'UI203_SDL_HOST_PASS')
  entry=build('entry-harness',R/'src/main.cpp',True);prior=build('entry212-harness',P/'baseline-entry.cpp',True);(S/'entry-sha256.json').write_text(json.dumps({str(p):sha(p)for p in [entry,prior]},indent=2)+'\n')
 else:
  prior=base/'classic213-sdl';entry=prior/'entry-harness';oldentry=prior/'entry212-harness';assert all(sha(Path(p))==h for p,h in json.loads((prior/'entry-sha256.json').read_text()).items())
  # Complete real App render parity, independent processes, same explicit settings and frozen model.
  config=S/'config/voyager-native-prototype/settings.txt';config.parent.mkdir(parents=True,exist_ok=True);frames=0
  for quality in range(1,7):
   for rid in [3,5,6]:
    config.write_text(f'quality {quality-1}\nfps 0\nzoom 100\ninternalResolution {rid}\n');shots=[]
    for name,exe in [('before',oldentry),('after',entry)]:
     image=S/f'app-{quality}-{rid}-{name}.bmp';run(f'app-{quality}-{rid}-{name}',['xvfb-run','-a',exe,'--assets',R/'assets','--game','--freeze','--frames','2','--planet-seed','27','--planet-type','garden','--quality',quality,'--capture',image],'FRAMES=2 MINED=0 GL_ERRORS=0');shots.append(image.read_bytes())
    assert shots[0]==shots[1],('App212 framebuffer differs',quality,rid);frames+=1
  (S/'app-parity.json').write_text(json.dumps({'status':'PASS','complete_app_capture_pairs':frames,'baseline':'ronda-212 literal SceneArt/main','three_resolution_disk_ids':[3,5,6],'six_presets':True,'frozen':True,'not_a_physical_FPS_test':True},indent=2)+'\n')
  # Same complete frozen App, five alternating process pairs; 1s warmup then
  # 1s measured in single-thread llvmpipe. Report CPU submit+swap, NOT hardware FPS.
  config.write_text('quality 1\nfps 0\nzoom 100\ninternalResolution 3\n');bench={'before':[],'after':[]}
  for pair in range(5):
   order=[('before',oldentry),('after',entry)];order=order if pair%2==0 else order[::-1]
   for name,exe in order:
    report=S/f'bench-{pair}-{name}.json';run(f'bench-{pair}-{name}',['xvfb-run','-a',exe,'--assets',R/'assets','--game','--freeze','--planet-seed','27','--planet-type','garden','--probe-seconds','2','--hardware-report',report],'GL_ERRORS=0');d=json.loads(report.read_text());draw=d['timings']['draw_cpu_submission'];swap=d['timings']['swap_wait'];assert draw['samples']>5 and swap['samples']>5;bench[name].append(draw['mean_ms']+swap['mean_ms'])
  result={'method':'five alternating separate-process pairs; frozen complete App, quality1,480x272, cap0,GL1.4 single-thread llvmpipe;1s warmup,1s measured','cpu_draw_plus_swap_ms':bench,'median_ms':{n:statistics.median(v)for n,v in bench.items()},'physical_hardware_FPS':False};(S/'app-bench.json').write_text(json.dumps(result,indent=2)+'\n');print('CLASSIC213_APP_BENCH',result['median_ms'],flush=True)
  run('entry211-regression',['xvfb-run','-a',sys.executable,R/'tests/pacing211_interactive.py',entry,S/'interactive',prior/'cases/world'],'PACING211_INTERACTIVE_PASS')
  run('resolution203-regression',['xvfb-run','-a',sys.executable,R/'tests/resolution203_interactive.py',entry,S/'resolutions'],'RESOLUTION203_INTERACTIVE_PASS')
assert frozen==inputs(),'QA altered source/reference';(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n');print('CLASSIC213_'+mode.upper()+'_PASS',flush=True)
