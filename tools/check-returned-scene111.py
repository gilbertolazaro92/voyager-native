#!/usr/bin/env python3
"""Risk-based scene/consumer integration; not a fullgame/distribution build."""
from pathlib import Path
import os,sys,json,time,subprocess,hashlib
R=Path(__file__).resolve().parents[1];mode=sys.argv[1] if len(sys.argv)>1 else 'native'
assert mode in ('native','i686','sanitizers','extracted','audio-final','audio-sanitizers')
Q=R/'qa/evidence111'/mode;Q.mkdir(parents=True,exist_ok=True)
B=Path.home()/'.cache/scene111'/mode;B.mkdir(parents=True,exist_ok=True)
E=os.environ.copy();E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true')
f=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if mode=='i686':f+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if mode in ('sanitizers','audio-sanitizers'):f[1]='-O0';f+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
prior=json.loads((Q/'progress.json').read_text()) if (Q/'progress.json').exists() else []
prior_inputs=json.loads((Q/'inputs.json').read_text()) if (Q/'inputs.json').exists() else None
records=[];sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p) for d in ('src','tests') for p in (R/d).rglob('*') if p.is_file()};(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n')
def run(name,cmd,marker=None,timeout=1200):
 cmd=list(map(str,cmd))
 old=next((x for x in prior if x['name']==name and x.get('command')==cmd and x['returncode']==0),None)
 if old and prior_inputs==inputs and (Q/(name+'.log')).exists() and (Q/(name+'-stderr.log')).exists() and not (Q/(name+'-stderr.log')).read_bytes() and (not marker or marker in (Q/(name+'.log')).read_text()):
  records.append(dict(old,reused_unchanged_inputs=True));print(name,'REUSED_PASS_UNCHANGED_INPUTS',flush=True)
  (Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');return (Q/(name+'.log')).read_text()
 t=time.monotonic();p=subprocess.run(list(map(str,cmd)),cwd=R,env=E,capture_output=True,text=True,timeout=timeout)
 (Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);records.append(dict(name=name,command=list(map(str,cmd)),returncode=p.returncode,seconds=round(time.monotonic()-t,3)))
 (Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,p.returncode,p.stdout[-2000:],p.stderr[-3500:],flush=True)
 assert p.returncode==0 and not p.stderr,(name,p.stdout[-2000:],p.stderr[-3500:])
 if marker:assert marker in p.stdout
 return p.stdout
cases=[] if mode.startswith('audio-') else [
 ('cpu','tests/returned_scene111_tests.cpp',[B/'cpu-profile'],'RETURNED_SCENE111_CPU_PASS'),
 *([] if mode=='extracted' else [('model110','tests/returned_surface110_tests.cpp',[] if mode=='native' else ['--small'],'RETURNED_SURFACE110_CPU_PASS')]),
 *([] if mode!='native' else [(str(n),'tests/journey'+str(n)+'_tests.cpp',[],'PASS') for n in (79,80,81)])]
for name,source,args,marker in cases:
 sourcePath=R/source
 if name=='79':
  old=sourcePath.read_text();assert old.count('=tool(')==1 and old.count('&&tool(')==1
  sourcePath=B/'journey79-qualified.cpp';sourcePath.write_text(old.replace('=tool(','=::tool(').replace('&&tool(','&&::tool('))
  (Q/'79-adaptation.json').write_text(json.dumps({'original_sha256':sha(R/source),'generated_sha256':sha(sourcePath),'change':'Only qualify two calls to historical global helper ::tool to avoid later namespace vy::tool ambiguity; all assertions unchanged.'},indent=2)+'\n')
 if name=='model110':
  old=sourcePath.read_text()
  a='ck(c->frame({c->view().generation,.05,1,-1,true,true}).code==Code88::Refused&&Ar88::encode(c->journey())==b&&!c->view().dirty,"110 imported ground archive cannot bypass old controller/UI fence");'
  b='ck(c->frame({c->view().generation,.05,1,-1,true,true}).code==Code88::Applied&&Ar88::encode(c->journey())!=b&&c->view().dirty,"111 imported complete ground owner accepts explicit fenced context");'
  assert old.count(a)==1
  sourcePath=B/'model110-adapted.cpp';sourcePath.write_text(old.replace(a,b))
  (Q/'model110-adaptation.json').write_text(json.dumps({'original':source,'original_sha256':sha(R/source),'replacement_before':a,'replacement_after':b,'generated_sha256':sha(sourcePath),'all_other_bytes_unchanged':True},indent=2)+'\n')
 cache=R/'qa/evidence111/development'/('cached-'+mode+'.json')
 if name=='cpu' and cache.exists() and (B/name).exists() and json.loads(cache.read_text())['inputs']==inputs and json.loads(cache.read_text())['executable_sha256']==sha(B/name):
  (Q/(name+'-build.log')).write_text('REUSED_VERIFIED_IDENTICAL_INPUTS_FROM '+str(cache)+'\n');(Q/(name+'-build-stderr.log')).write_text('')
  records.append(dict(name=name+'-build',returncode=0,reused_receipt=str(cache),sha256=sha(B/name)))
 else:run(name+'-build',['g++',*f,'-I',R/'tests',sourcePath,'-o',B/name,'-lz'])
 run(name+'-run',[B/name,*args],marker)
if mode in ('native','sanitizers','audio-final','audio-sanitizers'):
 if mode in ('sanitizers','audio-sanitizers'):E['ASAN_OPTIONS']='detect_leaks=0:halt_on_error=1' # CPU LSan remains on; external Mesa/DBus GL teardown only
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz']
 for name,source,marker in [('sdl','tests/returned_scene111_sdl_tests.cpp','RETURNED_SCENE111_SDL_PASS'),*([('audio84','tests/journey84_tests.cpp','PASS')] if mode in ('native','audio-final') else [])]:
  run(name+'-build',['g++',*['-O0' if x=='-O1' else x for x in f],*cf,R/source,'-o',B/name,*libs]);run(name+'-run',['xvfb-run','-a',B/name,Q],marker,300)
 from PIL import Image
 images={}
 for p in Q.glob('*.bmp'):
  out=p.with_suffix('.png');Image.open(p).save(out);images[p.name]={'source_sha256':sha(p),'png':out.name,'png_sha256':sha(out)};p.unlink()
 (Q/'images.json').write_text(json.dumps(images,indent=2)+'\n')
assert inputs=={str(p.relative_to(R)):sha(p) for d in ('src','tests') for p in (R/d).rglob('*') if p.is_file()},'Sources changed during matrix'
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=mode,records=records,inputs_sha256=sha(Q/'inputs.json'),scope='CPU ASanUBSanLSan where instrumented; SDL ASanUBSan with external Mesa/DBus teardown LSan disabled. Actual returned scene controls and current State/Session environment, PC fences and IO; model110 regressions; actual SDLGL1.4/audio where applicable. No fullgame/distribution or hardware claim.'),indent=2)+'\n');print('RETURNED_SCENE111_'+mode.upper()+'_PASS=1',flush=True)
