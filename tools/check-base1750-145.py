#!/usr/bin/env python3
"""145 reference adoption only: verified reconstruction, identity and unchanged gameplay smoke."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();assert mode in ('cpu','sdl','smoke')and not base.is_relative_to(R);S=base/('base1750-145-'+mode);S.mkdir(exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
inputs={str(p.relative_to(R)):sha(p)for d in ('src','tests')for p in(R/d).rglob('*')if p.is_file()}
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1')
rt=S/'runtime';rt.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(rt)
for key,folder in [('HOME','home'),('XDG_DATA_HOME','data'),('XDG_CONFIG_HOME','config'),('XDG_CACHE_HOME','cache')]:E[key]=str(S/folder)
def run(name,args,marker=None):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=1000);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,p.returncode,round(time.monotonic()-t,3),p.stdout[-1700:],p.stderr[-2000:],flush=True);assert p.returncode==0 and not p.stderr,name;assert not marker or marker in p.stdout,name
flags=['-std=c++17','-O0','-g0','-m64','-march=x86-64','-mtune=generic','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288'];libs=['-lz']
def build(name):
 b=S/name;run(name+'-build',['g++',*flags,R/'tests'/(name+'.cpp'),'-o',b,*libs]);assert b.read_bytes()[:5]==b'\x7fELF\x02';return b
if mode=='cpu':
 meta=json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text());active=json.loads((R/'reference/active-version.json').read_text());assert meta['version']==active['version']=='1.7.50'and active['port_source_version']=='0.145.0';assert meta['counts']=={'same':706,'changed':33,'new':16}and not meta['removed'];assert active['source_sha256']==meta['source_zip_sha256']and active['source_drive_id']==meta['source_drive_id'];assert active['gold_exchange1750'].startswith('PENDING')and active['menu_unification'].startswith('PROPOSAL_ONLY')
 changed=subprocess.check_output(['git','diff','--name-only','ronda-144','--','src'],cwd=R,text=True).splitlines();assert set(changed)=={'src/build_identity.hpp'},changed
 subset=R/'reference/base1750-source145'
 for row in meta['files']:
  p=subset/row['path']
  if p.exists():assert sha(p)==row['new_sha256']and row['status']!='same'
 run('restore-reference',[sys.executable,R/'tools/restore-base1750.py',S/'original1750'],'ORIGINAL1750_RESTORED_PASS files=755')
 for row in meta['files']:assert sha(S/'original1750'/row['path'])==row['new_sha256']
 assert json.loads((S/'original1750/package.json').read_text())['version']=='1.7.50'
 before=sha(S/'original1750/package.json');p=subprocess.run([sys.executable,str(R/'tools/restore-base1750.py'),str(S/'original1750')],cwd=R,capture_output=True,text=True);assert p.returncode!=0 and 'Need fresh destination' in p.stderr and before==sha(S/'original1750/package.json'),'Refuse overwriting historical/reference files'
 cpp=S/'identity.cpp';cpp.write_text('#include "src/build_identity.hpp"\n#include <string>\n#include <iostream>\nint main(){if(std::string(vy::build::base)!="1.7.50"||std::string(vy::build::version)!="0.145.0")return 1;std::cout<<VY_BUILD_TITLE<<" BASE1750_IDENTITY_PASS\\n";}\n');run('identity-build',['g++','-std=c++17','-I',R,cpp,'-o',S/'identity']);run('identity',[S/'identity'],'BASE1750_IDENTITY_PASS')
 run('native-regression',[build('atlas144_tests'),S/'native-case'],'ATLAS144_NATIVE_PASS')
elif mode=='sdl':
 flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
 run('host',['xvfb-run','-a',build('atlas144_sdl_tests'),S/'host'],'ATLAS144_HOST_PASS')
else:
 prior=base/'base1750-145-sdl';b=prior/'atlas144_sdl_tests';assert json.loads((prior/'inputs.json').read_text())==inputs and b.read_bytes()[:5]==b'\x7fELF\x02'
 run('host-save-resume',['xvfb-run','-a',b,S/'host','smoke'],'ATLAS144_HOST_PASS')
assert inputs=={str(p.relative_to(R)):sha(p)for d in ('src','tests')for p in(R/d).rglob('*')if p.is_file()},'QA changed source inputs'
(S/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n');print('BASE1750_145_'+mode.upper()+'_PASS',flush=True)
