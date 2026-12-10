#!/usr/bin/env python3
"""153 shared-owner matrix. QA binaries only, no playable or parallel reports."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time,shutil
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];S=Path(sys.argv[2]).resolve()/('crossing153-'+mode)
assert mode in ('oracle','native','i686','sanitizers','sdl','sdl-san','smoke') and not S.is_relative_to(R)
S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000153-interstellar-crossing.json').read_text());allowed=set(plan['changes'])|{plan['closure']}
changed=set(subprocess.check_output(['git','diff','--name-only','ronda-152','--'],cwd=R,text=True).splitlines());assert changed<=allowed,changed-allowed
before={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/crossing1750-153','reference/navigation1750-152') for p in (R/d).rglob('*') if p.is_file()}
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',NODE_NO_WARNINGS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
def run(name,args,marker=None,gl=False):
 t=time.monotonic();env=E.copy()
 if gl:env['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1' # Mesa process-global allocations; CPU keeps LSan enabled.
 p=subprocess.run(list(map(str,args)),cwd=R,env=env,capture_output=True,text=True,timeout=1500);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1800:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert not marker or marker in p.stdout,name
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288'];libs=['-lz']
if mode=='sdl-san':flags[1]='-O0' # Same ASan+UBSan/assertions, bounded compiler memory on 2GB.
if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','sdl-san'):flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
if mode in ('sdl','sdl-san','smoke'):
 flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
def build(name):
 out=S/name
 # Optional binary-only cache: all compiled inputs must be byte-identical and
 # the PREVIOUS whole suite must have passed its post-run integrity check.
 # Tests ALWAYS execute again; no reused pass markers or omitted assertions.
 prior=os.environ.get('CROSSING153_BUILD_CACHE')
 if prior and mode in ('native','i686','sanitizers','sdl'):
  cache=Path(prior).resolve()/('crossing153-'+mode);manifest=cache/'inputs.json';binary=cache/name
  assert json.loads(manifest.read_text())==before and binary.is_file() and not binary.is_symlink(),'Different binary inputs'
  assert binary.read_bytes()[:5]==(b'\x7fELF\x01' if mode=='i686' else b'\x7fELF\x02')
  shutil.copy2(binary,out);assert sha(out)==sha(binary)
  print(name+' BUILD_REUSE_ONLY sha256='+sha(out)+' source='+str(binary)+' TESTS_WILL_EXECUTE',flush=True);return out
 run(name+'-build',['g++',*flags,R/'tests'/(name+'.cpp'),'-o',out,*libs]);assert out.read_bytes()[:5]==(b'\x7fELF\x01' if mode=='i686' else b'\x7fELF\x02');return out
if mode=='oracle':
 B=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
 if not B.exists():run('restore',[sys.executable,R/'tools/restore-base1750.py',B],'ORIGINAL1750_RESTORED_PASS')
 original={x['path']:x['new_sha256']for x in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
 for module in json.loads((R/'reference/crossing1750-153/provenance.json').read_text())['modules']:assert sha(B/module['path'])==module['sha256']==original[module['path']]
 run('original1750',['node','--experimental-vm-modules',R/'tools/oracle-crossing153.cjs',B,S/'regenerated'],'ORIGINAL1750_CROSSING153_PASS')
 for n in ('oracle.jsonl.gz','provenance.json'):assert (S/'regenerated'/n).read_bytes()==(R/'reference/crossing1750-153'/n).read_bytes(),n
elif mode in ('native','i686','sanitizers'):
 run('cpu',[build('crossing153_tests'),S/'cpu-case'],'CROSSING153_CPU_CASES_PASS')
 run('legacy120',[build('local120_tests'),S/'legacy-case'],'LOCAL120_CPU_PASS')
elif mode in ('sdl','sdl-san'):
 run('host',['xvfb-run','-a',build('crossing153_sdl_tests'),S/'host'],'CROSSING153_SDL_HOST_PASS',gl=True)
 if mode=='sdl':run('legacy120',['xvfb-run','-a',build('local120_sdl_tests'),S/'legacy'],'LOCAL120_SDL_PASS')
else:
 prior=Path(sys.argv[2]).resolve()/'crossing153-sdl';binary=prior/'crossing153_sdl_tests';assert json.loads((prior/'inputs.json').read_text())==before and binary.read_bytes()[:5]==b'\x7fELF\x02'
 run('smoke',['xvfb-run','-a',binary,S/'host','--smoke'],'CROSSING153_SMOKE_HOST_PASS')
assert before=={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/crossing1750-153','reference/navigation1750-152') for p in (R/d).rglob('*') if p.is_file()},'QA changed sources'
(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n')
print('CROSSING153_'+mode.upper().replace('-','_')+'_PASS',flush=True)
