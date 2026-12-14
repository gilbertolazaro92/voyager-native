#!/usr/bin/env python3
"""Shared saved-geometry matrix199. All executables are test harnesses, not deliverables."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time,shutil,io,tarfile
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];parent=Path(sys.argv[2]).resolve();S=parent/('beacon199-'+mode)
assert mode in ('oracle','native','i686','sanitizers','sdl','smoke') and not S.is_relative_to(R)
S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000199-beacon-signals.json').read_text());allowed=set(plan['changes'])|{plan['closure']}
changed=set(subprocess.check_output(['git','diff','--name-only','ronda-198','--'],cwd=R,text=True).splitlines());assert changed<=allowed,changed-allowed
folders=('src','tests','tools','reference','qa')
def inputs():return {str(p.relative_to(R)):sha(p)for d in folders for p in (R/d).rglob('*')if p.is_file()}
before=inputs();E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64:thread_local_quarantine_size_kb=256:malloc_context_size=20',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',NODE_NO_WARNINGS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=3200);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2400:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert not marker or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768'];libs=['-lz']
if mode in ('sanitizers','sdl'):flags[1]='-O0'
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='sanitizers':flags=[x.replace('ggc-min-expand=10','ggc-min-expand=3').replace('ggc-min-heapsize=32768','ggc-min-heapsize=12288')for x in flags];flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
if mode in ('sdl','smoke'):
 flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
def build(name,src):
 out=S/name;run(name+'-build',['g++',*flags,src,'-o',out,*libs]);assert out.read_bytes()[:5]==(b'\x7fELF\x01'if mode=='i686'else b'\x7fELF\x02');return out
if mode=='oracle':
 exe=build('cpu',R/'tests/beacon199_tests.cpp');run('export',[exe,'export',S/'snapshots.jsonl'],'BEACON199_CPU_PASS')
 B=Path('/home/user/.cache/voyager-original198')
 if not B.exists():run('restore',[sys.executable,R/'tools/restore-base1750.py',B],'ORIGINAL1750_RESTORED_PASS')
 run('oracle',['node','--experimental-vm-modules',R/'tools/oracle-beacon199.cjs',B,S/'snapshots.jsonl',S/'oracle.json'],'BEACON199_ORIGINAL1750_PASS')
 hashes=json.loads((S/'oracle.json').read_text())['source_sha256'];original={x['path']:x['new_sha256']for x in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 for n,h in hashes.items():assert sha(B/n)==h==original[n],n
elif mode=='native':
 old=S/'tag198';old.mkdir();blob=subprocess.check_output(['git','archive','ronda-198'],cwd=R)
 with tarfile.open(fileobj=io.BytesIO(blob),mode='r:')as tar:tar.extractall(old,filter='data')
 shutil.copyfile(R/'tests/beacon199_frozen_export.cpp',old/'tests/beacon199_frozen_export.cpp');base=S/'frozen198';base.mkdir();exe=build('frozen-export',old/'tests/beacon199_frozen_export.cpp');run('frozen-export',[exe,base],'BEACON199_FROZEN198_PASS')
 fixtures={p.name:sha(p)for p in base.iterdir()};assert len(fixtures)>=16;(S/'frozen-sha256.json').write_text(json.dumps(fixtures,indent=2)+'\n')
 prior=parent/'beacon199-oracle';assert json.loads((prior/'inputs.json').read_text())==before
 run('cpu',[prior/'cpu','test',S/'cases',base],'BEACON199_CPU_PASS')
elif mode in ('i686','sanitizers'):
 prior=parent/'beacon199-native';assert json.loads((prior/'inputs.json').read_text())==before;base=prior/'frozen198';assert {p.name:sha(p)for p in base.iterdir()}==json.loads((prior/'frozen-sha256.json').read_text())
 run('cpu',[build('cpu',R/'tests/beacon199_tests.cpp'),'test',S/'cases',base],'BEACON199_CPU_PASS')
elif mode=='sdl':
 run('host',['xvfb-run','-a',build('sdl',R/'tests/beacon199_sdl_tests.cpp'),S/'cases'],'BEACON199_SDL_HOST_PASS')
 source=(R/'tests/console182_sdl_tests.cpp').read_text();assert source.count('std::string(build::version)=="0.182.0"')==1
 ref=S/'console182.cpp';ref.write_text(source.replace('std::string(build::version)=="0.182.0"','std::string(build::version)=="0.199.0"'));flags+=['-I',str(R/'tests')]
 run('console182-regression',['xvfb-run','-a',build('console182',ref),S/'console182-cases','--smoke'],'CONSOLE182_SMOKE_CASES_PASS')
else:
 prior=parent/'beacon199-sdl';assert json.loads((prior/'inputs.json').read_text())==before
 run('app-syntax',['g++',*flags,'-fsyntax-only',R/'src/main.cpp'])
 assert 'if(meta.rooms||meta.credits||meta.habitat||meta.beacon)throw' in (R/'src/main.cpp').read_text()
 run('smoke',['xvfb-run','-a',prior/'sdl',S/'cases','--smoke'],'BEACON199_SMOKE_HOST_PASS')
assert before==inputs(),'QA changed sources'
(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n');print('BEACON199_'+mode.upper()+'_PASS',flush=True)
