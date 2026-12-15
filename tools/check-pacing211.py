#!/usr/bin/env python3
"""211 full proportional matrix for shared Config/App timing; no distribution."""
from pathlib import Path
from fractions import Fraction as F
import os,sys,subprocess,json,hashlib,time,zipfile
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();assert mode in ('focused','native','i686','san','sdl','smoke')and not base.is_relative_to(R)
S=base/('pacing211-'+mode);S.mkdir(parents=True,exist_ok=False);P=base/'pacing211-focused'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests','assets','tools','reference')for p in(R/folder).rglob('*')if p.is_file()and '__pycache__'not in p.parts}
frozen=inputs();E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1',VOYAGER_DIAGNOSTICS='0',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2400);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-3000:],p.stderr[-3000:],flush=True);assert p.returncode==0 and not p.stderr,name;assert marker is None or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384','-I'+str(P),'-I'+str(R/'src'),'-I'+str(R/'tests')]
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='san':flags[1]='-O0';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
def build(name,source,graphics=False):
 out=S/name;libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']if graphics else ['-lz'];sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split()if graphics else [];run(name+'-build',['g++',*flags,*sdl,source,'-o',out,*libs]);return out
if mode=='focused':
 plan=json.loads((R/'rounds/000211-presentation-pacing.json').read_text());allowed=set(plan['changes']);assert subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip()=='f6a03dcb7054a7b5b4bde8c69c8547eabfe7bc39'
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-210','--','src','tests','assets'],cwd=R,text=True).splitlines():
  if n not in allowed:assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-210:'+n],cwd=R),n
 oldapp=subprocess.check_output(['git','show','ronda-210:src/main.cpp'],cwd=R,text=True);newapp=(R/'src/main.cpp').read_text();start='      accum += elapsed;';end='      if(hardwareReport)measuredUpdate+=';assert oldapp[oldapp.index(start):oldapp.index(end)]==newapp[newapp.index(start):newapp.index(end)],'App accumulator changed'
 # Independent exact-rational simulation: deadlines and elapsed sums, no product imports.
 now=F(0);carry=F(0);target=None;deadline=F(0);lines=[]
 for n in range(28800):
  rate=[30,60,45,0][n//7200];dt=F(1,7200)if n%431 else F(1,5);now+=dt;carry+=min(dt,F(1,20));updates=carry//F(1,60);carry-=updates*F(1,60)
  if rate!=target:target=rate;deadline=now
  due=not rate or now>=deadline
  if due:deadline=now+(F(1,rate)if rate else 0)
  lines.append(f'{float(now):.17g} {float(dt):.17g} {rate} {updates} {int(due)}\n')
 (S/'oracle.tsv').write_text(''.join(lines));old=subprocess.check_output(['git','show','ronda-210:src/journey_host.hpp'],cwd=R,text=True);newhost=(R/'src/journey_host.hpp').read_text();begin=' void frame(double dt,bool physical=true)';end=' // Fixed-function GL1.4 view';assert old[old.index(begin):old.index(end)]==newhost[newhost.index(begin):newhost.index(end)],'Host frame body changed';(S/'reference-host211.hpp').write_text(old[:old.index('inline std::string readJourneyNative')].replace('JourneyHost','ReferenceHost211')+'\n}\n')
 (S/'oracle-provenance.json').write_text(json.dumps({'baseline':'f6a03dcb7054a7b5b4bde8c69c8547eabfe7bc39','host210_sha256':hashlib.sha256(old.encode()).hexdigest(),'timeline':'Python fractions rational; 28800 samples with .2s stalls capped .05, 4 rate segments','fixed_step':'1/60; no model owner changed'},indent=2)+'\n')
else:
 assert frozen==json.loads((P/'inputs.json').read_text())
 if mode in ('native','i686','san'):
  run('cpu',[build('cpu',R/'tests/pacing211_tests.cpp'),P/'oracle.tsv',S/'cases'],'PACING211_CPU_PASS')
  Z=R/'reference/frozen201-data-only.zip';assert sha(Z)=='9bf411712ae3b04e89690520671fa3fd07f141596f24546b20bee9049b5e4f84'
  with zipfile.ZipFile(Z)as z:
   for src,dst in [('selene.native','frozen201.native'),('selene.vyjourney','frozen201.journey')]:
    names=[n for n in z.namelist()if n.endswith('/demo/'+src)];assert len(names)==1;(S/dst).write_bytes(z.read(names[0]))
  run('ui203-regression',[build('ui203',R/'tests/ui203_tests.cpp'),'test',S/'ui203-cases'],'UI203_CPU_PASS')
 elif mode=='sdl':
  run('sdl',['xvfb-run','-a',build('sdl',R/'tests/pacing211_sdl_tests.cpp',True),S/'cases'],'PACING211_SDL_PASS')
  run('ui203-host',['xvfb-run','-a',build('ui203',R/'tests/ui203_sdl_tests.cpp',True),S/'ui203-cases'],'UI203_SDL_HOST_PASS')
  exe=build('entry-harness',R/'src/main.cpp',True);(S/'entry-sha256.txt').write_text(sha(exe)+'\n')
 else:
  prior=base/'pacing211-sdl';exe=prior/'entry-harness';assert sha(exe)==(prior/'entry-sha256.txt').read_text().strip()
  run('entry-interactive-probes',['xvfb-run','-a',sys.executable,R/'tests/pacing211_interactive.py',exe,S/'interactive',prior/'cases/world'],'PACING211_INTERACTIVE_PASS')
  run('resolution203-regression',['xvfb-run','-a',sys.executable,R/'tests/resolution203_interactive.py',exe,S/'resolutions'],'RESOLUTION203_INTERACTIVE_PASS')
  run('deterministic-App',['xvfb-run','-a',exe,'--assets',R/'assets','--start-page','title','--freeze','--frames','4'],'FRAMES=4 MINED=0 GL_ERRORS=0')
assert frozen==inputs(),'QA altered source/reference';(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n');print('PACING211_'+mode.upper()+'_PASS',flush=True)
