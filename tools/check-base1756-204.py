#!/usr/bin/env python3
"""Reference-only204: immutable inputs, exact original restoration and203 regression."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time,zipfile,importlib.util
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();assert mode in ('audit','native','sdl')and not base.is_relative_to(R);S=base/('base1756-204-'+mode);S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def inputs():return {str(p.relative_to(R)):sha(p)for d in ('src','tests','tools','reference','assets')for p in (R/d).rglob('*')if p.is_file()and '__pycache__'not in p.parts}
before=inputs();E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',PYTHONDONTWRITEBYTECODE='1');(S/'runtime').mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(S/'runtime')
for k,n in [('HOME','home'),('XDG_DATA_HOME','data'),('XDG_CONFIG_HOME','config')]:
 (S/n).mkdir();E[k]=str(S/n)
# The restorer may use HOME/.cache for generated temporary1750, never user data.
(S/'home/.cache').mkdir()
def run(name,args,marker=None,success=True):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=1500);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,2)),p.stdout[-1500:],p.stderr[-2000:]if success else '',flush=True)
 if success:assert p.returncode==0 and not p.stderr,name;assert not marker or marker in p.stdout,name
 else:assert p.returncode!=0,name
 return p
flags=['-std=c++17','-O1'if mode=='native'else '-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768'];libs=['-lz']
if mode=='sdl':flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
def build(name,source):
 out=S/name;run(name+'-build',['g++',*flags,source,'-o',out,*libs]);assert out.read_bytes()[:5]==b'\x7fELF\x02';return out
if mode=='audit':
 meta=json.loads((R/'reference/BASE-1756-DELTA-204.json').read_text());active=json.loads((R/'reference/active-version.json').read_text());assert meta['version']==active['version']=='1.7.56'and active['port_source_version']=='0.204.0';assert meta['counts']=={'same':728,'changed':23,'new':11}and len(meta['removed'])==4
 assert active['source_sha256']==meta['source_zip_sha256']and active['source_drive_id']==meta['source_drive_id'];assert active['base1756_adoption']['reference_only']is True
 changed=subprocess.check_output(['git','diff','--name-only','ronda-203','--','src','tests','assets'],cwd=R,text=True).splitlines();assert changed==['src/build_identity.hpp'],changed
 # Old references remain byteexact against prior closed source; no old oracle repointed.
 oldPaths=subprocess.check_output(['git','ls-tree','-r','--name-only','ronda-203','reference/base1750-source145','reference/BASE-1750-DELTA-145.json','reference/base1750-delta145.tar.xz','tools/oracle-pause202.cjs','tools/oracle-ui203.cjs'],cwd=R,text=True).splitlines()
 for n in oldPaths:assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-203:'+n],cwd=R),n
 subset=R/'reference/base1756-source204'
 if not subset.exists():
  subset=S/'retired-subset204';run('recover-retired-subset',[sys.executable,R/'tools/restore-reference204.py',subset],'REFERENCE204_RESTORED_PASS files=32')
 expected={r['path']:r['new_sha256']for r in meta['files']if r['status']!='same'and r['path']not in ('index.html','voyager.xdc')};got={str(p.relative_to(subset)):sha(p)for p in subset.rglob('*')if p.is_file()};assert expected==got and len(got)==32
 run('restore-offline-without-cache',[sys.executable,R/'tools/restore-base1756.py',S/'original1756'],'ORIGINAL1756_RESTORED_PASS files=762')
 output={str(p.relative_to(S/'original1756')):sha(p)for p in (S/'original1756').rglob('*')if p.is_file()};assert output=={r['path']:r['new_sha256']for r in meta['files']};assert json.loads((S/'original1756/package.json').read_text())['version']=='1.7.56'
 run('refuse-existing',[sys.executable,R/'tools/restore-base1756.py',S/'original1756'],success=False);assert output=={str(p.relative_to(S/'original1756')):sha(p)for p in (S/'original1756').rglob('*')if p.is_file()}
 (S/'dangling').symlink_to(S/'should-not-exist');run('refuse-symlink',[sys.executable,R/'tools/restore-base1756.py',S/'dangling'],success=False);assert not(S/'should-not-exist').exists()
 (S/'bad-old').mkdir();(S/'bad-old/README.md').write_text('wrong');run('refuse-unverified-old',[sys.executable,R/'tools/restore-base1756.py',S/'never-created',S/'bad-old'],success=False);assert not(S/'never-created').exists()
 spec=importlib.util.spec_from_file_location('restore204',R/'tools/restore-base1756.py');module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
 for name in ['../outside','/absolute','a\\b','a/../b','./a','a/']:
  try:module.safe(name)
  except RuntimeError:pass
  else:raise AssertionError(name)
 cpp=S/'identity.cpp';cpp.write_text('#include "src/build_identity.hpp"\n#include <string>\n#include <iostream>\nint main(){if(std::string(vy::build::base)!="1.7.56"||std::string(vy::build::version)!="0.204.0")return 1;std::cout<<VY_BUILD_TITLE<<" BASE1756_IDENTITY_PASS\\n";}\n');run('identity-build',['g++','-std=c++17','-I',R,cpp,'-o',S/'identity']);run('identity',[S/'identity'],'BASE1756_IDENTITY_PASS')
elif mode=='native':
 Z=R/'reference/frozen201-data-only.zip';assert sha(Z)=='9bf411712ae3b04e89690520671fa3fd07f141596f24546b20bee9049b5e4f84'
 with zipfile.ZipFile(Z)as z:
  for src,dst in [('selene.native','frozen201.native'),('selene.vyjourney','frozen201.journey')]:
   names=[n for n in z.namelist()if n.endswith('/demo/'+src)];assert len(names)==1;(S/dst).write_bytes(z.read(names[0]))
 run('regression203',[build('cpu',R/'tests/ui203_tests.cpp'),'test',S/'cases'],'UI203_CPU_PASS')
else:run('host-save-resume-and-selene',['xvfb-run','-a',build('host',R/'tests/ui203_sdl_tests.cpp'),S/'cases'],'UI203_SDL_HOST_PASS')
assert before==inputs(),'QA modified source/reference inputs';(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n');print('BASE1756_204_'+mode.upper()+'_PASS',flush=True)
