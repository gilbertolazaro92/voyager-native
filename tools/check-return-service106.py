#!/usr/bin/env python3
"""106 targeted actual owner service; no routine fullgame distribution."""
from pathlib import Path
import sys,json,hashlib,os,subprocess,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1]if len(sys.argv)>1 else 'native';assert mode in ['native','i686','sanitizers','extracted','resume-native'];resume=mode=='resume-native';mode='native'if resume else mode;Q=R/('qa/validation106-'+mode);Q.mkdir(parents=True,exist_ok=True);sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
manifest=json.loads((R/'reference/return-service-106/manifest.json').read_text());assert sha(R/'reference/return-service-106/vectors.txt.gz')==manifest['sha256']
for n,h in manifest['sources'].items():assert sha(R/'reference/original-1.6.11/src/game'/n)==h
inputs={str(p.relative_to(R)):sha(p)for d in ['src','tests']for p in (R/d).rglob('*')if p.is_file()};records=[]
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
f=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':f+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode=='sanitizers':f+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
def run(name,cmd,timeout=900):
 t=time.monotonic();p=subprocess.run(list(map(str,cmd)),cwd=R,env=E,capture_output=True,text=True,timeout=timeout);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);records.append(dict(name=name,command=list(map(str,cmd)),returncode=p.returncode,seconds=round(time.monotonic()-t,3)));(Q/'progress.json').write_text(json.dumps(dict(inputs=inputs,records=records),indent=2)+'\n');print(name,p.returncode,' | '.join(s for s in p.stdout.splitlines()if 'PASS'in s),p.stderr[-3000:],flush=True);assert p.returncode==0 and not p.stderr,(name,p.stdout[-3000:],p.stderr[-4000:]);return p.stdout
if resume:
 previous=json.loads((Q/'cpu-completed.json').read_text());assert sha(Q/'cpu')==previous['binary_sha256']
 for n,h in previous['inputs'].items():
  if n!='tests/return_service106_sdl_tests.cpp':assert inputs[n]==h,n
 records=previous['records'];assert 'RETURN_SERVICE106_CPU_PASS'in(Q/'cpu-run.log').read_text();print('CPU106_NATIVE_REUSED_VERIFIED=1',flush=True)
elif mode=='extracted':
 p=Q/'smoke.cpp';p.write_text('#define VY106_NO_MAIN\n#include "'+str(R/'tests/return_service106_tests.cpp')+'"\nint main(){try{auto raw=fixture106(base106(true),1,.05,7.5,1.25);auto j=Ar88::decode(raw);j->stepFlight(1);j->stepFlight(1);auto active=Ar88::encode(*j);j->stepFlight(.025);sync106(*j);ck(near106(j->returning().resources().state().shieldRechargeDelay,.025),"extracted current suit service");auto saved=Ar88::encode(*j);auto re=Ar88::decode(saved);ck(Ar88::encode(*re)==saved,"extracted reload");failures106(active);std::cout<<"RETURN_SERVICE106_EXTRACTED_OWNER_PASS checks="<<checks<<" CORPUS_HASH_ONLY=1\\n";return 0;}catch(const std::exception&e){std::cerr<<e.what();return 1;}}\n')
 run('cpu-build',['g++',*f,p,'-o',Q/'cpu','-lz']);out=run('cpu-run',[Q/'cpu']);assert 'RETURN_SERVICE106_EXTRACTED_OWNER_PASS'in out
else:
 run('cpu-build',['g++',*f,R/'tests/return_service106_tests.cpp','-o',Q/'cpu','-lz']);out=run('cpu-run',[Q/'cpu',*(['--service-only']if mode=='native'else [])]);assert 'RETURN_SERVICE106_CPU_PASS'in out
 if mode=='i686':assert 'pointerBits=32'in out
if mode=='native':
 sf=[('-O0'if x=='-O1'else x)for x in f];cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 for source,name in [(R/'tests/return_service106_sdl_tests.cpp','sdl'),(R/'qa/return106-regression-sdl.cpp','sdl-regression')]:
  d=Q/(name+'-evidence');d.mkdir(exist_ok=True);run(name+'-build',['g++',*sf,*cf,source,'-o',Q/name,*libs]);run(name+'-run',['xvfb-run','-a',Q/name,d],300)
if mode=='extracted':
 p=Q/'identity.cpp';p.write_text('#include "build_identity.hpp"\n#include <string_view>\nstatic_assert(std::string_view(vy::build::version)=="0.106.0");\nint main(){}\n');run('identity-build',['g++','-std=c++17','-I'+str(R/'src'),p,'-o',Q/'identity']);run('identity-run',[Q/'identity'])
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,inputs=inputs,records=records,scope=('Extracted current-owner/caps/physics/reload/OOM smoke + identity106. Original corpus HASH VERIFIED only; no repeated7200tickrun.'if mode=='extracted'else '24original cases/7200ticks+current actual owner,OOM/corruption/IO;096 immediate consumer (native fullprefix096+088/089 reused by hash; newserviceCPU retained by hash across unrelatedSDLharness fixes). SDLnew+regression on principal. NoEVA/newformat/playable/hardwareclaims.')),indent=2)+'\n');print('RETURN_SERVICE106_'+mode.upper()+'_PASS=1',flush=True)
