#!/usr/bin/env python3
"""Immutable focused/full UI203 matrix; no playable/Drive output."""
from pathlib import Path
import sys,os,json,hashlib,subprocess,zipfile,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];parent=Path(sys.argv[2]).resolve();S=parent/('ui203-'+mode);assert mode in ('oracle','native','i686','sanitizers','sdl','smoke')and not S.is_relative_to(R);S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def inputs():return {str(p.relative_to(R)):sha(p)for folder in ('src','tests','tools','reference','qa')for p in (R/folder).rglob('*')if p.is_file()and '__pycache__'not in p.parts}
before=inputs();E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',NODE_NO_WARNINGS='1',PYTHONDONTWRITEBYTECODE='1',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64:thread_local_quarantine_size_kb=256',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1');(S/'runtime').mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(S/'runtime');(S/'data').mkdir();(S/'config').mkdir();E['XDG_DATA_HOME']=str(S/'data');E['XDG_CONFIG_HOME']=str(S/'config')
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=3200);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,2)),p.stdout[-1800:],p.stderr[-3000:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert not marker or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768'];libs=['-lz']
if mode in ('sdl','sanitizers','smoke'):flags[1]='-O0'
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='sanitizers':flags=[x.replace('ggc-min-expand=10','ggc-min-expand=3').replace('ggc-min-heapsize=32768','ggc-min-heapsize=12288')for x in flags];flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
if mode in ('sdl','smoke'):
 flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
def build(name,source):
 out=S/name;run(name+'-build',['g++',*flags,source,'-o',out,*libs]);assert out.read_bytes()[:5]==(b'\x7fELF\x01'if mode=='i686'else b'\x7fELF\x02');return out
if mode=='oracle':
 exe=build('cpu',R/'tests/ui203_tests.cpp');run('export',[exe,'export',S/'radar.jsonl'],'UI203_CPU_PASS');B=Path('/home/user/.cache/voyager-original202')
 if not B.exists():run('restore',[sys.executable,R/'tools/restore-base1750.py',B],'ORIGINAL1750_RESTORED_PASS')
 run('oracle',['node','--experimental-vm-modules',R/'tools/oracle-pause202.cjs',B,S/'radar.jsonl',S/'oracle.json'],'PAUSE202_ORIGINAL_PASS');original={r['path']:r['new_sha256']for r in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 for n,h in json.loads((S/'oracle.json').read_text())['source_sha256'].items():assert sha(B/n)==h==original[n],n
 run('geometry',[exe,'geometry',S/'oracle.json.tsv'],'UI203_CPU_PASS')
 run('picker-oracle',['node','--experimental-vm-modules',R/'tools/oracle-ui203.cjs',B,S/'picker.json'],'UI203_ORIGINAL_PASS')
 for n,h in json.loads((S/'picker.json').read_text())['source_sha256'].items():assert sha(B/n)==h==original[n],n
 run('picker-geometry',[exe,'slots',S/'picker.json.tsv'],'UI203_CPU_PASS')
elif mode in ('native','i686','sanitizers'):
 prior=parent/'ui203-oracle';assert before==json.loads((prior/'inputs.json').read_text())
 # Frozen42 full records from the independently built/preserved201 distribution.
 Z=Path('/home/user/entregas/voyager-native-0.201.0-linux-x86_64.zip');assert sha(Z)=='729d7fc62f4688ac2e49c7f1343fc01473cdec4c200701edd524a68f55b736d0'
 with zipfile.ZipFile(Z)as z:
  for src,dst in [('selene.native','frozen201.native'),('selene.vyjourney','frozen201.journey')]:
   names=[n for n in z.namelist()if n.endswith('/demo/'+src)];assert len(names)==1;(S/dst).write_bytes(z.read(names[0]))
 exe=prior/'cpu'if mode=='native'else build('cpu',R/'tests/ui203_tests.cpp');run('cpu',[exe,'test',S/'cases'],'UI203_CPU_PASS')
elif mode=='sdl':run('host',['xvfb-run','-a',build('host',R/'tests/ui203_sdl_tests.cpp'),S/'cases'],'UI203_SDL_HOST_PASS')
else:
 prior=parent/'ui203-sdl';assert before==json.loads((prior/'inputs.json').read_text());exe=build('app',R/'src/main.cpp');run('interactive',['xvfb-run','-a',sys.executable,R/'tests/resolution203_interactive.py',exe,S/'interactive'],'RESOLUTION203_INTERACTIVE_PASS');run('smoke',['xvfb-run','-a',exe,'--assets',R/'assets','--start-page','title','--freeze','--frames','12'],'GL_ERRORS=0')

assert before==inputs(),'QA modified source files';(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n');print('UI203_'+mode.upper()+'_PASS',flush=True)
