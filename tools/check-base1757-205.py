#!/usr/bin/env python3
"""Focused205: exact offline reference, bounded text-only scope, CPU203 + real App/Host.
No distribution/upload. All generated files stay in an explicit external scratch.
"""
from pathlib import Path
import ast,hashlib,json,os,subprocess,sys,time,zipfile
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();assert mode in ('native','sdl')and not base.is_relative_to(R);S=base/('ui205-'+mode);S.mkdir(parents=True,exist_ok=False)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def inputs():return {str(p.relative_to(R)):sha(p)for d in ('src','tests','tools','reference','assets')for p in(R/d).rglob('*')if p.is_file()and '__pycache__'not in p.parts}
before=inputs();E=os.environ.copy();E.update(PYTHONDONTWRITEBYTECODE='1',NODE_NO_WARNINGS='1',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1')
for k,n in [('HOME','home'),('XDG_RUNTIME_DIR','runtime'),('XDG_DATA_HOME','data'),('XDG_CONFIG_HOME','config')]:
 (S/n).mkdir(mode=0o700);E[k]=str(S/n)
(S/'home/.cache').mkdir()
def run(name,args,marker=None,success=True):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=R,env=E,capture_output=True,text=True,timeout=1500);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,2)),p.stdout[-1400:],p.stderr[-2600:]if success else '',flush=True)
 if success:assert p.returncode==0 and not p.stderr,name;assert not marker or marker in p.stdout,name
 else:assert p.returncode!=0,name
 return p
flags=['-std=c++17','-O1'if mode=='native'else '-O0','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768'];libs=['-lz']
if mode=='sdl':flags+=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs+=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
def build(name,source):
 out=S/name;run(name+'-build',['g++',*flags,source,'-o',out,*libs]);assert out.read_bytes()[:5]==b'\x7fELF\x02';return out
if mode=='native':
 meta=json.loads((R/'reference/BASE-1757-DELTA-205.json').read_text());active=json.loads((R/'reference/active-version.json').read_text());assert meta['counts']=={'changed':7,'same':754,'new':2}and len(meta['removed'])==1 and len(meta['files'])==763
 assert active['version']==meta['version']=='1.7.57'and active['source_sha256']==meta['source_zip_sha256']and active['port_source_version']=='0.205.0'
 # Only the reviewed text-only mutations are allowed in runtime; preset IDs/values unchanged.
 mutations={
 'src/build_identity.hpp':[('0.204.0','0.205.0'),('1.7.56','1.7.57')],
 'src/frontend.hpp':[('uiText(c,nav.es()?"EDICION NATIVA":"NATIVE EDITION",f.m+8,22,"#d6d6bc");','uiText(c,nav.es()?"Descubre el universo":"Discover the universe",f.m+8,22,"#d6d6bc");')],
 'src/quality.hpp':[('\n};\n}','\n};\n//205 Display only: stable quality IDs and every preset parameter stay unchanged.\ninline const char* qualityLabel(int i){return i==5?"original":qualities[i].id;}\n}')],
 'src/settings_ui.hpp':[('"SUPREME"','"ORIGINAL"'),('"SUPREMO"','"ORIGINAL"')],
 'src/pause202.hpp':[('qualities[cfg.quality].id','qualityLabel(cfg.quality)')]}
 changed=subprocess.check_output(['git','diff','--name-only','ronda-204','--','src'],cwd=R,text=True).splitlines();assert set(changed)==set(mutations),changed
 for n,replacements in mutations.items():
  prior=subprocess.check_output(['git','show','ronda-204:'+n],cwd=R,text=True)
  for a,b in replacements:assert prior.count(a)==1,(n,a);prior=prior.replace(a,b)
  assert(R/n).read_text()==prior,n
 assert subprocess.check_output(['git','diff','--name-only','ronda-204','--','assets','tests/pause202_tests.cpp','tests/ui203_tests.cpp','tests/ui203_sdl_tests.cpp'],cwd=R,text=True)==''
 for p in [R/'tools/restore-base1757.py',R/'tools/restore-reference204.py']:ast.parse(p.read_text())
 B=S/'original1757';run('offline-reference',[sys.executable,R/'tools/restore-base1757.py',B],'ORIGINAL1757_RESTORED_PASS files=763')
 assert{str(p.relative_to(B)):sha(p)for p in B.rglob('*')if p.is_file()}=={r['path']:r['new_sha256']for r in meta['files']}
 for n,h in [('docs/PRUEBAS-1.7.57.md','9dcf3f7242b0f0156bba22e8e03c802b'),('docs/IMPLEMENTACION-1.7.37-1.7.57.md','7a729e666c0aca522bc852f7839938a4')]:assert hashlib.md5((B/n).read_bytes()).hexdigest()==h
 run('refuse-existing',[sys.executable,R/'tools/restore-base1757.py',B],success=False);(S/'dangling').symlink_to(S/'not-created');run('refuse-link',[sys.executable,R/'tools/restore-base1757.py',S/'dangling'],success=False);assert not(S/'not-created').exists()
 (S/'bad-old').mkdir();run('refuse-corrupt-old',[sys.executable,R/'tools/restore-base1757.py',S/'not-created',S/'bad-old'],success=False);assert not(S/'not-created').exists()
 run('recover-retired204',[sys.executable,R/'tools/restore-reference204.py',S/'recovered204'],'REFERENCE204_RESTORED_PASS files=32')
 subset=R/'reference/base1757-source205';assert{str(p.relative_to(subset)):sha(p)for p in subset.rglob('*')if p.is_file()}=={r['path']:r['new_sha256']for r in meta['files']if r['status']!='same'and r['path']not in ('index.html','voyager.xdc')}
 run('oracle-original1757',['node','--experimental-vm-modules',R/'tools/oracle-ui205.cjs',B,S/'original-ui.json'],'UI205_ORIGINAL_PASS')
 expected={r['path']:r['new_sha256']for r in meta['files']}
 for n,h in json.loads((S/'original-ui.json').read_text())['source_sha256'].items():assert h==expected[n]
 Z=R/'reference/frozen201-data-only.zip';fixture=json.loads((R/'reference/FROZEN201-DATA-ONLY.json').read_text());assert sha(Z)==fixture['fixture_zip_sha256']
 with zipfile.ZipFile(Z)as z:
  for src,dst in [('selene.native','frozen201.native'),('selene.vyjourney','frozen201.journey')]:
   ns=[n for n in z.namelist()if n.endswith('/demo/'+src)];assert len(ns)==1;b=z.read(ns[0]);assert hashlib.sha256(b).hexdigest()==fixture['members'][ns[0]]['sha256'];(S/dst).write_bytes(b)
 run('cpu203-regression',[build('cpu',R/'tests/ui203_tests.cpp'),'test',S/'cases'],'UI203_CPU_PASS')
else:
 prior=base/'ui205-native';assert before==json.loads((prior/'inputs.json').read_text())
 run('actual-title-app',['xvfb-run','-a',build('title-app',R/'tests/ui205_title_sdl_tests.cpp'),S/'title-cases',prior/'original-ui.json.tsv'],'UI205_TITLE_APP_PASS')
 run('save-resume-selene203',['xvfb-run','-a',build('host',R/'tests/ui203_sdl_tests.cpp'),S/'host-cases'],'UI203_SDL_HOST_PASS')
assert before==inputs(),'QA mutated input source/reference data';(S/'inputs.json').write_text(json.dumps(before,indent=2)+'\n');print('UI205_'+mode.upper()+'_PASS',flush=True)
