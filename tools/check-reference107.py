#!/usr/bin/env python3
"""1.6.14 named stock integration, focused matrix; no fullgame distribution."""
from pathlib import Path
import os,sys,json,time,hashlib,subprocess
R=Path(__file__).resolve().parents[1];mode=sys.argv[1]if len(sys.argv)>1 else 'native';assert mode in ['native','i686','sanitizers','extracted'];Q=R/('qa/validation107-'+mode);Q.mkdir(parents=True,exist_ok=True);sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
m=json.loads((R/'reference/stock-107/manifest.json').read_text())
for n,h in m['source_sha256'].items():assert sha(R/'reference/original-1.6.14/src/game'/n)==h,n
for n,h in m['files'].items():assert sha(R/'reference/stock-107'/n)==h,n
inputs={str(p.relative_to(R)):sha(p)for d in ['src','tests']for p in (R/d).rglob('*')if p.is_file()};records=[]
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
f=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':f+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='sanitizers':f+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
def run(name,cmd,timeout=900):
 t=time.monotonic();p=subprocess.run(list(map(str,cmd)),cwd=R,env=E,capture_output=True,text=True,timeout=timeout);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);records.append(dict(name=name,command=list(map(str,cmd)),returncode=p.returncode,seconds=round(time.monotonic()-t,3)));(Q/'progress.json').write_text(json.dumps(dict(inputs=inputs,records=records),indent=2)+'\n');print(name,p.returncode,' | '.join(s for s in p.stdout.splitlines()if 'PASS'in s),p.stderr[-2000:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.stdout[-3000:],p.stderr[-4000:]);return p.stdout
out=run('cpu-build',['g++',*f,R/'tests/reference107_tests.cpp','-o',Q/'cpu','-lz']);out=run('cpu-run',[Q/'cpu',*(['--smoke']if mode=='extracted'else ['--small']if mode!='native'else [])]);assert 'REFERENCE107_CPU_PASS'in out
if mode=='i686':assert 'pointerBits=32'in out
if mode=='native':
 run('supply69-build',['g++',*f,R/'tests/supply69_tests.cpp','-o',Q/'supply69','-lz']);run('supply69-run',[Q/'supply69'])
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz'];sf=[('-O0'if x=='-O1'else x)for x in f];d=Q/'sdl-evidence';d.mkdir(exist_ok=True)
 run('sdl-build',['g++',*sf,*cf,R/'tests/reference107_sdl_tests.cpp','-o',Q/'sdl',*libs]);run('sdl-run',['xvfb-run','-a',Q/'sdl',d],300)
if mode=='extracted':
 p=Q/'identity.cpp';p.write_text('#include "build_identity.hpp"\n#include <string_view>\nstatic_assert(std::string_view(vy::build::version)=="0.107.0");\nstatic_assert(std::string_view(vy::build::base)=="1.6.14");\nint main(){}\n');run('identity-build',['g++','-std=c++17','-I'+str(R/'src'),p,'-o',Q/'identity']);run('identity-run',[Q/'identity'])
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,inputs=inputs,records=records,scope='Current native stable-item resources/book/economy/persistence/return.Old18IDs unchanged. Full5120case114corpus exceptextracted smoke. 096compact each;088089+supply69+SDLnew onprincipal. No geodes/miningtile16/newformat/completeJourneyEVA/playable/hardwareclaims.'),indent=2)+'\n');print('REFERENCE107_'+mode.upper()+'_PASS=1',flush=True)
