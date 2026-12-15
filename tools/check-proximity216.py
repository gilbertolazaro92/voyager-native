#!/usr/bin/env python3
"""216 ephemeral column batches. Pinned215 kernels, full CPU/32/SAN and real SDL/App."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time,zipfile
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve()
assert mode in ('focused','native','i686','san','sdl','smoke') and not base.is_relative_to(R)
S=base/('proximity216-'+mode);S.mkdir(parents=True,exist_ok=False);P=base/'proximity216-focused'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def inputs():return {str(p.relative_to(R)):sha(p) for d in ('src','tests','tools','assets','reference') for p in (R/d).rglob('*') if p.is_file() and '__pycache__' not in p.parts}
frozen=inputs();E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',PYTHONDONTWRITEBYTECODE='1',VOYAGER_DIAGNOSTICS='0',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
(S/'runtime').mkdir(mode=0o700);E.update(XDG_RUNTIME_DIR=str(S/'runtime'),XDG_CONFIG_HOME=str(S/'config'),XDG_DATA_HOME=str(S/'data'),TMPDIR=str(S/'runtime'))
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=2800);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-3000:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,name;assert marker is None or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384','-I'+str(P),'-I'+str(R/'src'),'-I'+str(R/'tests')]
if mode=='native':flags[1]='-O2'
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='san':flags[1]='-O0';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
def build(name,source,graphics=False):
 out=S/name;cflags=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split() if graphics else [];libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz'] if graphics else ['-lz'];run(name+'-build',['g++',*flags,*cflags,source,'-o',out,*libs]);return out
old=lambda n:subprocess.check_output(['git','show','ronda-215:'+n],cwd=R)
if mode=='focused':
 assert subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip()=='4a8250f8033ed3f819839677f995a190ed0339c0'
 plan=json.loads((R/'rounds/000216-column-proximity.json').read_text());allowed=set(plan['changes']);audited={}
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-215','--','src','tests','assets'],cwd=R,text=True).splitlines():
  if n not in allowed:assert (R/n).read_bytes()==old(n),n;audited[n]=sha(R/n)
 for n in subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-215','--','src'],cwd=R,text=True).splitlines():
  p=S/'baseline215'/n;p.parent.mkdir(parents=True,exist_ok=True);p.write_bytes(old(n))
 (S/'baseline215/src/build_identity.hpp').write_bytes((R/'src/build_identity.hpp').read_bytes())
 provenance={'baseline':'ronda-215/4a8250f8033ed3f819839677f995a190ed0339c0','unaltered_source_assets_prior_tests':audited,'transform':'Only namespace vy::cultivation/ship renamed in pinned215 headers. All code bodies literal. No expected results from optimized mask. App baseline full215 except same216 displayed identity.','reference_headers':{}}
 for filename,namespace,output in [('cultivation.hpp','cultivation','reference216-cultivation.hpp'),('ship_surface.hpp','ship','reference216-ship.hpp')]:
  data=old('src/'+filename);text=data.decode();needle='namespace vy::'+namespace;assert text.count(needle)>=1;text=text.replace(needle,'namespace vy::reference216'+namespace);(S/output).write_text(text);provenance['reference_headers'][filename]={'original_sha256':hashlib.sha256(data).hexdigest(),'transformed_sha256':sha(S/output)}
 (S/'oracle-provenance.json').write_text(json.dumps(provenance,indent=2)+'\n')
else:
 assert frozen==json.loads((P/'inputs.json').read_text())
 if mode in ('native','i686','san'):
  exe=build('proximity',R/'tests/proximity216_tests.cpp');run('proximity',[exe,*(['bench'] if mode=='native' else [])],'PROXIMITY216_CPU_PASS')
  Z=R/'reference/frozen201-data-only.zip';assert sha(Z)=='9bf411712ae3b04e89690520671fa3fd07f141596f24546b20bee9049b5e4f84'
  with zipfile.ZipFile(Z) as z:
   for src,dst in [('selene.native','frozen201.native'),('selene.vyjourney','frozen201.journey')]:
    names=[n for n in z.namelist() if n.endswith('/demo/'+src)];assert len(names)==1;(S/dst).write_bytes(z.read(names[0]))
  run('ui203-regression',[build('ui203',R/'tests/ui203_tests.cpp'),'test',S/'ui203-cases'],'UI203_CPU_PASS')
 elif mode=='sdl':
  run('planting-app',['xvfb-run','-a',build('planting-app',R/'tests/cultivation_game_tests.cpp',True)],'GL_ERRORS=0')
  run('ui203-host',['xvfb-run','-a',build('ui203',R/'tests/ui203_sdl_tests.cpp',True),S/'ui203-cases'],'UI203_SDL_HOST_PASS')
  entry=build('entry-harness',R/'src/main.cpp',True);prior=build('entry215-harness',P/'baseline215/src/main.cpp',True)
  (S/'entry-sha256.json').write_text(json.dumps({str(p):sha(p) for p in [entry,prior]},indent=2)+'\n')
 else:
  prior=base/'proximity216-sdl';entry=prior/'entry-harness';oldentry=prior/'entry215-harness'
  assert all(sha(Path(p))==h for p,h in json.loads((prior/'entry-sha256.json').read_text()).items())
  config=S/'config/voyager-native-prototype/settings.txt';config.parent.mkdir(parents=True,exist_ok=True);frames=0
  for quality in range(1,7):
   for rid in [3,5,6]:
    config.write_text(f'quality {quality-1}\nfps 0\nzoom 100\ninternalResolution {rid}\n');shots=[]
    for name,exe in [('before',oldentry),('after',entry)]:
     image=S/f'app-{quality}-{rid}-{name}.bmp';run(f'app-{quality}-{rid}-{name}',['xvfb-run','-a',exe,'--assets',R/'assets','--game','--freeze','--frames','2','--planet-seed','27','--planet-type','garden','--quality',quality,'--capture',image],'FRAMES=2 MINED=0 GL_ERRORS=0');shots.append(image.read_bytes())
    assert shots[0]==shots[1],('App215 default framebuffer differs',quality,rid);frames+=1
  for page,args in [('title',['--menu-time','7']),('intro',['--intro-time','17'])]:
   shots=[]
   for name,exe in [('before',oldentry),('after',entry)]:
    image=S/f'{page}-{name}.bmp';run(f'{page}-{name}',['xvfb-run','-a',exe,'--assets',R/'assets','--start-page',page,*args,'--freeze','--frames','2','--language','en','--capture',image],'GL_ERRORS=0');shots.append(image.read_bytes())
   assert shots[0]==shots[1],page
  (S/'app-parity.json').write_text(json.dumps({'status':'PASS','complete_app_capture_pairs':frames,'baseline':'ronda-215 fullsrc literal except same216 displayed identity','three_resolution_disk_ids':[3,5,6],'six_presets':True,'title_intro_pair_count':2,'frozen':True,'physical_hardware_FPS':False},indent=2)+'\n')
  run('resolution203-regression',['xvfb-run','-a',sys.executable,R/'tests/resolution203_interactive.py',entry,S/'resolutions'],'RESOLUTION203_INTERACTIVE_PASS')
assert frozen==inputs(),'QA altered source/reference';(S/'inputs.json').write_text(json.dumps(frozen,indent=2)+'\n');print('PROXIMITY216_'+mode.upper()+'_PASS',flush=True)
