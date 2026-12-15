#!/usr/bin/env python3
"""212 proportional render QA: policy CPU64/32/SAN, literal211 RGBA, real GL/input/smoke."""
from pathlib import Path
import os,sys,subprocess,json,hashlib,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();assert mode in ('focused','smoke')and not base.is_relative_to(R)
S=base/('render212-'+mode);S.mkdir(parents=True,exist_ok=False);P=base/'render212-focused'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests','assets','tools','reference')for p in(R/folder).rglob('*')if p.is_file()and '__pycache__'not in p.parts}
frozen=inputs();E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1',VOYAGER_DIAGNOSTICS='0',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2400);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-3000:],p.stderr[-3000:],flush=True);assert p.returncode==0 and not p.stderr,name;assert marker is None or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384','-I'+str(P),'-I'+str(R/'src'),'-I'+str(R/'tests')]
def build(name,source,extra=(),graphics=False):
 out=S/name;libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']if graphics else ['-lz'];sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split()if graphics else [];run(name+'-build',['g++',*flags,*extra,*sdl,source,'-o',out,*libs]);return out
if mode=='focused':
 plan=json.loads((R/'rounds/000212-world-resolution.json').read_text());allowed=set(plan['changes']);assert subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip()=='bdeeb8e7ea148eec006db2517fd755aad7967748'
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-211','--','src','tests','assets'],cwd=R,text=True).splitlines():
  if n not in allowed:assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-211:'+n],cwd=R),n
 old=subprocess.check_output(['git','show','ronda-211:src/journey_host.hpp'],cwd=R,text=True);new=(R/'src/journey_host.hpp').read_text();start=' void frame(double dt,bool physical=true)';end=' // Fixed-function GL1.4 view';assert old[old.index(start):old.index(end)]==new[new.index(start):new.index(end)],'Host frame body changed'
 (S/'reference-host212.hpp').write_text(old[:old.index('inline std::string readJourneyNative')].replace('JourneyHost','ReferenceHost212')+'\n}\n')
 # Independent list-of-samples oracle; no product imports, no generated expected values from C++.
 rows=[];curr=100;ceiling=100;rate=30;warming=60;cool=0;history=[];bad=good=0
 segments=[(100,60,1,100,120),(100,60,1,100,120),(100,60,0,100,1000),(1,60,1,100,800),(100,30,1,200,800),(1,0,1,200,1000),(600,60,1,200,100),(1,60,1,50,200)]
 for work,fps,eligible,top,length in segments:
  for _ in range(length):
   if top!=ceiling:ceiling=curr=top;warming=60;cool=0;history=[];bad=good=0
   elif not eligible or work>500:history=[];bad=good=0
   else:
    if fps!=rate:rate=fps;history=[];bad=good=0;cool=0
    if warming:warming-=1
    elif cool:cool-=1;history=[];bad=good=0
    else:
     history.append(work)
     if len(history)==30:
      mean=sum(history)/30;history=[];budget=1000/(fps or 60)
      if mean>1.2*budget:bad=min(bad+1,2);good=0
      elif mean<.72*budget:good=min(good+1,6);bad=0
      else:bad=good=0
      desired=max(50,curr-25)if bad==2 else min(ceiling,curr+25)if good==6 else curr
      if desired!=curr:curr=desired;cool=60;history=[];bad=good=0
   rows.append(f'{work} {fps} {eligible} {top} {curr}\n')
 (S/'oracle.tsv').write_text(''.join(rows));(S/'oracle-provenance.json').write_text(json.dumps({'baseline':'bdeeb8e7ea148eec006db2517fd755aad7967748','host211_sha256':hashlib.sha256(old.encode()).hexdigest(),'oracle':'Independent Python list/history;4140 explicit eligible/ineligible/capped/unlimited/ceiling samples','defaults':'All other src/tests/assets literal211; Host frame body literal211; oldHost only renamed class/extracted before entry'},indent=2)+'\n')
 for name,extra in [('cpu',[]),('i686',['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']),('san',['-O0','-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie'])]:run(name,[build(name,R/'tests/render212_tests.cpp',extra),S/'oracle.tsv',S/(name+'-cases')],'RENDER212_CPU_PASS')
 run('sdl',['xvfb-run','-a',build('sdl',R/'tests/render212_sdl_tests.cpp',graphics=True),S/'cases'],'RENDER212_SDL_PASS')
 ui=build('ui203',R/'tests/ui203_sdl_tests.cpp',graphics=True);(S/'ui203-sha256.txt').write_text(sha(ui)+'\n')
 entry=build('entry-harness',R/'src/main.cpp',graphics=True);(S/'entry-sha256.txt').write_text(sha(entry)+'\n')
else:
 assert frozen==json.loads((P/'inputs.json').read_text());ui=P/'ui203';entry=P/'entry-harness';assert sha(ui)==(P/'ui203-sha256.txt').read_text().strip()and sha(entry)==(P/'entry-sha256.txt').read_text().strip()
 run('ui203-regression',['xvfb-run','-a',ui,S/'cases'],'UI203_SDL_HOST_PASS')
 run('entry211-regression',['xvfb-run','-a',sys.executable,R/'tests/pacing211_interactive.py',entry,S/'interactive',P/'cases/world'],'PACING211_INTERACTIVE_PASS')
 run('deterministic-App',['xvfb-run','-a',entry,'--assets',R/'assets','--start-page','title','--freeze','--frames','4'],'FRAMES=4 MINED=0 GL_ERRORS=0')
assert frozen==inputs(),'QA altered source/reference';(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n');print('RENDER212_'+mode.upper()+'_PASS',flush=True)
