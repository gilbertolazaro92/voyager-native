#!/usr/bin/env python3
"""215: classic world raster/adaptation, literal214 default frames, complete shared-owner QA."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time,zipfile
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve()
assert mode in ('focused','native','i686','san','sdl','smoke') and not base.is_relative_to(R)
S=base/('classic215-'+mode);S.mkdir(parents=True,exist_ok=False);P=base/'classic215-focused'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def inputs():return {str(p.relative_to(R)):sha(p) for d in ('src','tests','tools','assets','reference') for p in (R/d).rglob('*') if p.is_file() and '__pycache__' not in p.parts}
frozen=inputs();E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1',VOYAGER_DIAGNOSTICS='0',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'))
def run(name,args,marker=None,env=None,cwd=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd or R,env=env or E,capture_output=True,text=True,timeout=2400);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2000:],p.stderr[-2500:],flush=True);assert p.returncode==0 and not p.stderr,name;assert marker is None or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384','-I'+str(P),'-I'+str(R/'src'),'-I'+str(R/'tests')]
if mode=='native':flags[1]='-O2'
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='san':flags[1]='-O0';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
def build(name,source,graphics=False):
 out=S/name;cflags=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split() if graphics else [];libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz'] if graphics else ['-lz'];run(name+'-build',['g++',*flags,*cflags,source,'-o',out,*libs]);return out
old=lambda n:subprocess.check_output(['git','show','ronda-214:'+n],cwd=R)
if mode=='focused':
 assert subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip()=='a1f7464882cfbbaa469182d5105b44dd2483f5ea'
 plan=json.loads((R/'rounds/000215-classic-resolution.json').read_text());allowed=set(plan['changes']);audited={}
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-214','--','src','tests','assets'],cwd=R,text=True).splitlines():
  if n not in allowed:assert (R/n).read_bytes()==old(n),n;audited[n]=sha(R/n)
 # Freeze all old headers rather than accidentally combining a214 main with215 Frontend.
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-214','--','src'],cwd=R,text=True).splitlines():
  p=S/'baseline214'/n;p.parent.mkdir(parents=True,exist_ok=True);p.write_bytes(old(n))
 # Presentation identity intentional215 on both sides, no graphics normalization.
 (S/'baseline214/src/build_identity.hpp').write_bytes((R/'src/build_identity.hpp').read_bytes())
 diff=subprocess.check_output(['git','diff','--unified=0','ronda-214','--','src/main.cpp'],cwd=R,text=True);(S/'main-diff.txt').write_text(diff)
 before=old('src/main.cpp').decode();after=(R/'src/main.cpp').read_text()
 # Shared simulation/save/draw kernel stays literal214. Only render wrapper,
 # Painter target lifetime and presentation-loop feedback are changed in App.
 def body(text,marker):
  a=text.index(marker);b=text.index('{',a);depth=1;e=b+1
  while depth:
   depth+=(text[e]=='{')-(text[e]=='}');e+=1
  return text[a:e]
 for marker in ['  void stepGame(', '  SaveMeta snapshot()', '  void installPlanet(', '  void drawWorld()', '  void background()', '  void worldDraw()']:
  assert body(before,marker)==body(after,marker),marker
 # Reuse immutable target/HUD resource fixtures212 and actual effect/UI/F5 fixtures214.
 src=(R/'tests/render212_sdl_tests.cpp').read_text();a=src.index('static std::vector<uint8_t> pixels212()');b=src.index('// Swap after resize',a);(S/'target212-reference.hpp').write_text(src[a:b])
 src=(R/'tests/effects214_sdl_tests.cpp').read_text();(S/'effects214-reference.hpp').write_text(src[:src.index('\nint main(')])
 # Independent list/history oracle212 source literal, no policy imports.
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
 (S/'oracle.tsv').write_text(''.join(rows))
 run('restore-original1750',[sys.executable,R/'tools/restore-base1750.py',S/'original1750'])
 run('settings-oracle',['node','--no-warnings','--experimental-vm-modules',R/'tools/entry185-oracle.mjs',S/'original1750',S/'settings-oracle'],'ENTRY185_SETTINGS_ORIGINAL1750_PASS')
 (S/'oracle-provenance.json').write_text(json.dumps({'baseline':'ronda-214/a1f7464882cfbbaa469182d5105b44dd2483f5ea','target_policy212_unchanged':{n:sha(R/'src'/n)for n in ['journey_world_target_gl.hpp','journey_render_policy.hpp']},'source_assets_tests_unmodified_except_declared':audited,'App_STEP_save_install_world_kernel_literal214':True,'frame_oracle':'all src214 literal, build identity215 on both sides only'},indent=2)+'\n')
else:
 assert frozen==json.loads((P/'inputs.json').read_text())
 if mode in ('native','i686','san'):
  run('effects',[build('effects',R/'tests/classic215_tests.cpp'),P/'oracle.tsv',S/'cases'],'CLASSIC215_CPU_PASS')
  Z=R/'reference/frozen201-data-only.zip';assert sha(Z)=='9bf411712ae3b04e89690520671fa3fd07f141596f24546b20bee9049b5e4f84'
  with zipfile.ZipFile(Z)as z:
   for src,dst in [('selene.native','frozen201.native'),('selene.vyjourney','frozen201.journey')]:
    names=[n for n in z.namelist()if n.endswith('/demo/'+src)];assert len(names)==1;(S/dst).write_bytes(z.read(names[0]))
  run('ui203-regression',[build('ui203',R/'tests/ui203_tests.cpp'),'test',S/'ui203-cases'],'UI203_CPU_PASS')
  # Settings/audio historical CPU test also links the SDL audio helper symbols.
  # Historical SDL-linked settings regression remains CPU64 native/SAN;
  # all new render policy/UI tests and UI203 run on actual i686 as above.
  if mode!='i686':
   settings=S/'settings-regression';settings.mkdir();(settings/'reference').mkdir()
   for n in ('settings-golden.txt','wind-golden.f32'):(settings/'reference'/n).write_bytes((P/'settings-oracle'/n).read_bytes())
   run('settings-build',['g++',*flags,*subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split(),R/'tests/settings_tests.cpp','-o',S/'settings',*subprocess.check_output(['pkg-config','--libs','sdl2'],text=True).split(),'-lz'])
   run('settings-regression',[S/'settings'],'settings/audio/view checks',cwd=settings)
 elif mode=='sdl':
  run('effects-sdl',['xvfb-run','-a',build('effects-sdl',R/'tests/classic215_sdl_tests.cpp',True),S/'cases'],'CLASSIC215_SDL_PASS')
  run('ui203-host',['xvfb-run','-a',build('ui203',R/'tests/ui203_sdl_tests.cpp',True),S/'ui203-cases'],'UI203_SDL_HOST_PASS')
  entry=build('entry-harness',R/'src/main.cpp',True);prior=build('entry214-harness',P/'baseline214/src/main.cpp',True)
  (S/'entry-sha256.json').write_text(json.dumps({str(p):sha(p)for p in [entry,prior]},indent=2)+'\n')
 else:
  prior=base/'classic215-sdl';entry=prior/'entry-harness';oldentry=prior/'entry214-harness'
  assert all(sha(Path(p))==h for p,h in json.loads((prior/'entry-sha256.json').read_text()).items())
  config=S/'config/voyager-native-prototype/settings.txt';config.parent.mkdir(parents=True,exist_ok=True);frames=0
  for quality in range(1,7):
   for rid in [3,5,6]:
    config.write_text(f'quality {quality-1}\nfps 0\nzoom 100\ninternalResolution {rid}\n');shots=[]
    for name,exe in [('before',oldentry),('after',entry)]:
     image=S/f'app-{quality}-{rid}-{name}.bmp';run(f'app-{quality}-{rid}-{name}',['xvfb-run','-a',exe,'--assets',R/'assets','--game','--freeze','--frames','2','--planet-seed','27','--planet-type','garden','--quality',quality,'--capture',image],'FRAMES=2 MINED=0 GL_ERRORS=0');shots.append(image.read_bytes())
    assert shots[0]==shots[1],('App214 default framebuffer differs',quality,rid);frames+=1
  for page,args in [('title',['--menu-time','7']),('intro',['--intro-time','17'])]:
   shots=[]
   for name,exe in [('before',oldentry),('after',entry)]:
    image=S/f'{page}-{name}.bmp';run(f'{page}-{name}',['xvfb-run','-a',exe,'--assets',R/'assets','--start-page',page,*args,'--freeze','--frames','2','--language','en','--capture',image],'GL_ERRORS=0');shots.append(image.read_bytes())
   assert shots[0]==shots[1],page
  (S/'app-parity.json').write_text(json.dumps({'status':'PASS','complete_app_capture_pairs':frames,'baseline':'ronda-214 all sources literal except presentation identity215','three_resolution_disk_ids':[3,5,6],'six_presets':True,'title_intro_pair_count':2,'frozen':True,'physical_hardware_FPS':False},indent=2)+'\n')
  run('entry211-regression',['xvfb-run','-a',sys.executable,R/'tests/pacing211_interactive.py',entry,S/'interactive',prior/'cases/world'],'PACING211_INTERACTIVE_PASS')
  run('resolution203-regression',['xvfb-run','-a',sys.executable,R/'tests/resolution203_interactive.py',entry,S/'resolutions'],'RESOLUTION203_INTERACTIVE_PASS')
assert frozen==inputs(),'QA altered source/reference';(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n');print('CLASSIC215_'+mode.upper()+'_PASS',flush=True)
