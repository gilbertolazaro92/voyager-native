#!/usr/bin/env python3
"""104 final affected matrix. No fullgame build, newgame package or corpus regeneration.
Native: CPU104+088/089/096+103compat, pre104 CPU/SDL strict comparison.
i686/sanitizers: same compact CPU. Sanitized SDL deliberately not repeated: no
renderer/input changes, actual changed resource code instrumented in CPU instead.
"""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time,shutil
R=Path(__file__).resolve().parents[1];p=argparse.ArgumentParser(description=__doc__);p.add_argument('mode',choices=['native','i686','sanitizers','extracted']);a=p.parse_args();Q=R/'qa'/('validation104-'+a.mode);Q.mkdir(parents=True,exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
flags=['-std=c++17','-O1','-g0','-ffp-contract=off','-Werror=return-type','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768']
if a.mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
if a.mode=='sanitizers':flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'))
# Adapt only the entrypoint to reuse accepted-codec cases and096 definitions
# already included by test104. The historical test and evidence stay frozen.
s=(R/'tests/return_surface103_compat_tests.cpp').read_text();s=s[s.index('static std::string envelope103'):].replace('int main(){try{','int compatibility104(){try{').replace('return96_current103','return96_regression103');adapter=R/'qa/compat104-regression.cpp';adapter.write_text(s)
# Reuse103 support definitions only; do not nest its main macro over another main.
support=(R/'tests/return_surface103_tests.cpp').read_text().split('int main(int argc,char**argv){try{',1)[0]
for n in ['return96_tests.cpp','suit98_current_support.hpp']:support=support.replace('#include "'+n+'"','#include "../tests/'+n+'"')
(R/'qa/return104-support.cpp').write_text(support)
inputs={str(f.relative_to(R)):sha(f)for d in ['src','tests']for f in (R/d).rglob('*')if f.is_file()};inputs[str(Path(__file__).relative_to(R))]=sha(Path(__file__));inputs['qa/compat104-regression.cpp']=sha(adapter);(Q/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n');records=[]
def run(cmd,name,gui=False,cwd=R):
 actual=['xvfb-run','-a','-s','-screen 0 1280x1024x24 -noreset',*map(str,cmd)]if gui else list(map(str,cmd));t=time.monotonic();o=subprocess.run(actual,cwd=cwd,env=E,capture_output=True,text=True,timeout=1200)
 (Q/(name+'.log')).write_text(o.stdout);(Q/(name+'-stderr.log')).write_text(o.stderr);records.append(dict(name=name,command=actual,returncode=o.returncode,seconds=round(time.monotonic()-t,3)));(Q/'progress.json').write_text(json.dumps(records,indent=2)+'\n');print(name,'rc='+str(o.returncode),' | '.join(x for x in o.stdout.splitlines()if 'PASS'in x),flush=True);assert o.returncode==0 and not o.stderr,(name,o.stdout[-2500:],o.stderr[-6000:]);return o.stdout
b=Q/'cpu';d=Q/'cpu-evidence';d.mkdir(exist_ok=True)
# Extraction verifies packaged sources/current-resource compatibility and identity,
# not another allocation-failure campaign already covered on the same core hashes.
test=R/('tests/return_surface103_compat_tests.cpp'if a.mode=='extracted'else 'tests/return_resources104_tests.cpp')
define='-DVY103_CURRENT_VIEW'if a.mode=='extracted'else '-DVY104_TYPED_PUBLICATION'
run(['g++',*flags,define,test,'-o',b,'-lz'],'cpu-build');out=run([b,d,*(['--full']if a.mode=='native'else [])],'cpu-run');assert ('RETURN_SURFACE103_COMPAT_PASS'if a.mode=='extracted'else 'RETURN_RESOURCES104_CPU_PASS')in out
if a.mode=='i686':assert 'pointerBits=32'in out
if a.mode=='native':
 before=Q/'before';(before/'qa').mkdir(parents=True);shutil.copytree(R/'src',before/'src');shutil.copytree(R/'tests',before/'tests')
 for f in (R/'qa/before104/src').iterdir():shutil.copy2(f,before/'src'/f.name)
 shutil.copy2(adapter,before/'qa'/adapter.name);shutil.copy2(R/'qa/return104-support.cpp',before/'qa/return104-support.cpp')
 bb=Q/'before-cpu';bd=Q/'before-cpu-evidence';bd.mkdir()
 run(['g++',*flags,before/'tests/return_resources104_tests.cpp','-o',bb,'-lz'],'before-cpu-build');run([bb,bd],'before-cpu-run')
 comparisons=[]
 def compare(left,right,kind):
  for f in sorted(left.iterdir()):
   if not f.is_file():continue
   r=right/f.name;assert r.is_file()and f.read_bytes()==r.read_bytes(),str(f)
   comparisons.append(dict(kind=kind,name=f.name,sha256=sha(f),exact=True))
 compare(d,bd,'CPU resource trajectory')
 # No rendering algorithm changes: normal SDL actual consumer and strict prior
 # artifact equivalence once, not another sanitized graphics campaign.
 cf=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz'];sf=[('-O0'if x=='-O1'else x)for x in flags];sdl=R/'qa/return-surface103-sdl.cpp';shutil.copy2(sdl,before/'qa'/sdl.name)
 for root,name in [(R,'sdl'),(before,'before-sdl')]:
  exe=Q/name;dest=Q/(name+'-evidence');dest.mkdir();run(['g++',*sf,'-DVY103_SURFACE_ASSERTIONS',*cf,root/'qa'/sdl.name,'-o',exe,*libs],name+'-build');assert 'JOURNEY96_SDL_GL_PASS'in run([exe,dest],name+'-run',True)
 compare(Q/'sdl-evidence',Q/'before-sdl-evidence','SDL resource+draw')
 (Q/'comparison.json').write_text(json.dumps(dict(status='PASS',reference='Pre104 three changed production headers and prior identity; unchanged remaining dependencies; not a new originalJSoracle',artifacts=comparisons),indent=2)+'\n')
 # Allocation counts have a deliberately narrow scope, not total game/RAM/FPS.
 def allocs(path):return {x.split()[1]:int(x.split()[2])for x in path.read_text().splitlines()if x.startswith('RETURN_RESOURCE104_ALLOCS ')}
 old=allocs(Q/'before-cpu-run.log');new=allocs(Q/'cpu-run.log');assert old.keys()==new.keys()and all(new[k]<old[k]for k in old)
 (Q/'allocations.json').write_text(json.dumps(dict(status='PASS',metric='throwing operator new calls in six successful returned resource operations; optional nothrow buffers excluded',previous103=old,current104=new,no_fps_or_hardware_claim=True),indent=2)+'\n');print('PRE104_STRICT_ARTIFACTS_EXACT',len(comparisons),flush=True)
if a.mode=='extracted':
 source=Q/'identity.cpp';source.write_text('#include "../../src/build_identity.hpp"\n#include <iostream>\nint main(){std::cout<<VY_BUILD_TITLE<<"\\n";}\n');i=Q/'identity';run(['g++','-std=c++17',source,'-o',i],'identity-build');assert '0.104.0'in run([i],'identity-run')
(Q/'results.json').write_text(json.dumps(dict(status='PASS',mode=a.mode,inputs=inputs,records=records,scope='Typed prepare and joint resource-only commit; full096 on principal, compact096/103compat+station088/089 everymode; no EVA/schema/fullgame/newplayable'),indent=2)+'\n');print('RETURN_RESOURCES104_'+a.mode.upper()+'_PASS=1',flush=True)
