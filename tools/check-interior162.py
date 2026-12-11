#!/usr/bin/env python3
"""162 focused presentation QA, immutable inputs and fresh external scratch."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];S=Path(sys.argv[2]).resolve()/('interior162-'+mode)
assert mode in ('cpu','sdl','smoke') and not S.is_relative_to(R)
S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000162-interior-feedback.json').read_text());allowed=set(plan['changes'])|{plan['closure']}
changed=set(subprocess.check_output(['git','diff','--name-only','ronda-161','--'],cwd=R,text=True).splitlines());assert changed<=allowed,changed-allowed
before={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/interior1750-162','reference/soundscape1750-150')for p in (R/d).rglob('*')if p.is_file()}
# The161 regression may only gain an include guard around main, never weakened.
historical=subprocess.check_output(['git','show','ronda-161:tests/gate161_sdl_tests.cpp'],cwd=R,text=True)
assert (R/'tests/gate161_sdl_tests.cpp').read_text().replace('#ifndef VY161_SDL_NO_MAIN\n','').removesuffix('\n#endif\n')==historical
B=Path('/home/user/.cache/voyager-1.7.50-original/voyager')
if not B.exists():subprocess.run([sys.executable,R/'tools/restore-base1750.py',B],cwd=R,check=True)
original={x['path']:x['new_sha256']for x in json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text())['files']}
for n,h in json.loads((R/'reference/interior1750-162/provenance.json').read_text())['source_sha256'].items():assert sha(B/n)==h==original[n]
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64:thread_local_quarantine_size_kb=256:malloc_context_size=20',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',NODE_NO_WARNINGS='1',PYTHONDONTWRITEBYTECODE='1')
runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=1500);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-2000:],p.stderr[-3500:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.returncode);assert not marker or marker in p.stdout,name
flags=['-std=c++17','-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288'];libs=['-lz']
if mode in ('sdl','smoke'):
 flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
def build(name,extra=(),suffix=''):
 out=S/(name+suffix);run(name+suffix+'-build',['g++',*flags,*extra,R/'tests'/(name+'.cpp'),'-o',out,*libs]);assert out.read_bytes()[:5]==b'\x7fELF\x02';return out
if mode=='cpu':
 out=S/'regenerated';run('original1750',['node','--experimental-vm-modules',R/'tools/oracle-interior162.cjs',B,out],'INTERIOR162_ORIGINAL1750_PASS')
 for n in ('oracle.jsonl.gz','pcm.gz','provenance.json'):assert (out/n).read_bytes()==(R/'reference/interior1750-162'/n).read_bytes(),n
 assert (out/'interior_audio_data.hpp').read_bytes()==(R/'src/interior_audio_data.hpp').read_bytes()
 run('cpu',[build('interior162_tests')],'INTERIOR162_CPU_CASES_PASS')
 run('audio',[build('interior162_audio_tests')],'INTERIOR162_AUDIO_CASES_PASS')
 run('sanitizers',[build('interior162_audio_tests',['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie'],'-san')],'INTERIOR162_AUDIO_CASES_PASS')
elif mode=='sdl':
 run('host',['xvfb-run','-a',build('interior162_sdl_tests'),S/'host'],'INTERIOR162_SDL_HOST_PASS')
else:
 prior=Path(sys.argv[2]).resolve()/'interior162-sdl';binary=prior/'interior162_sdl_tests';assert json.loads((prior/'inputs.json').read_text())==before and binary.read_bytes()[:5]==b'\x7fELF\x02'
 run('smoke',['xvfb-run','-a',binary,S/'host','--smoke'],'INTERIOR162_SMOKE_HOST_PASS')
assert before=={str(p.relative_to(R)):sha(p)for d in ('src','tests','reference/interior1750-162','reference/soundscape1750-150')for p in (R/d).rglob('*')if p.is_file()},'QA changed sources'
(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n')
print('INTERIOR162_'+mode.upper()+'_PASS',flush=True)
