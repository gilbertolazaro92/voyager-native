#!/usr/bin/env python3
"""Explicit source backup after a closed round. No upload, deletion, rebuild or game binary.
Run with root, NEW zip path and optional complete original137 directory. Refuses
symlinks and existing output. Includes a Git bundle, all retained code/reference/QA
except generated/credential paths, and SHA256 manifest. Verifies every ZIP member.
"""
from pathlib import Path
import hashlib,json,os,re,subprocess,sys,tempfile,zipfile
SKIP={'.git','.cache','.arena','.local','.npm','.venv','node_modules','__pycache__','bin','build','dist','out','target','coverage'}
CREDENTIAL={'.env','.netrc','.git-credentials','credentials.json','token.json','tokens.json'}
def sha(data):return hashlib.sha256(data).hexdigest()
def files(root,archival=False):
 for base,dirs,names in os.walk(root,followlinks=False):
  dirs[:]=sorted(d for d in dirs if d not in (SKIP-({'__pycache__'} if archival else set())))
  for n in [*dirs,*names]:
   if (Path(base)/n).is_symlink():raise RuntimeError('Refuse symlink '+str(Path(base)/n))
  for n in sorted(names):
   if n in CREDENTIAL or n.startswith('.env.') or (not archival and n.endswith(('.pyc','.o','.a','.so'))):continue
   p=Path(base)/n;yield p.relative_to(root).as_posix(),p

def pack(root,dest,original=None):
 root=root.resolve();dest=dest.resolve()
 if dest.exists() or dest.is_relative_to(root):raise RuntimeError('Output must be a new path outside project')
 def git(*args):return subprocess.check_output(['git',*args],cwd=root,text=True).strip()
 if git('diff','--name-only','HEAD') or git('diff','--cached','--name-only'):raise RuntimeError('Tracked worktree must be closed and clean')
 head=git('rev-parse','HEAD')
 identity=root/'src/build_identity.hpp'
 if identity.exists():
  versions=re.findall(r'^#define VY_PORT_VERSION "(0\.\d+\.0)"$',identity.read_text(),re.M)
  if len(versions)!=1:raise RuntimeError('Invalid authoritative build identity')
  version=versions[0]
 else:version=json.loads((root/'package.json').read_text())['version']
 active=root/'reference/active-version.json'
 if active.exists() and json.loads(active.read_text()).get('port_source_version')!=version:raise RuntimeError('Active/source identity mismatch')
 tag='ronda-'+str(int(version.split('.')[1]))
 if git('rev-parse','refs/tags/'+tag)!=head:raise RuntimeError('Missing exact version tag')
 closure='cierres/RONDA-'+str(int(version.split('.')[1]))+'.md'
 if not (root/closure).is_file():raise RuntimeError('Closed round required')
 source=dict(files(root));
 if original:
  original=original.resolve()
  if json.loads((original/'package.json').read_text())['version']!='1.7.37':raise RuntimeError('Not the complete1.7.37 reference')
  for row in json.loads((root/'reference/BASE-1750-DELTA-145.json').read_text())['files']:
   if row['old_sha256'] is not None and sha((original/row['path']).read_bytes())!=row['old_sha256']:raise RuntimeError('Original137 dependency mismatch '+row['path'])
  for n,p in files(original,archival=True):
   key='reference/original-1.7.37/'+n
   if key in source:raise RuntimeError('Reference name collision')
   source[key]=p
 with tempfile.TemporaryDirectory(prefix='voyager-source-bundle-') as tmp:
  bundle=Path(tmp)/'VERSION-GIT.bundle';subprocess.run(['git','bundle','create',str(bundle),'--all'],cwd=root,check=True,capture_output=True)
  subprocess.run(['git','bundle','verify',str(bundle)],cwd=root,check=True,capture_output=True)
  source['VERSION-GIT.bundle']=bundle
  manifest={n:sha(p.read_bytes()) for n,p in sorted(source.items())}
  info={'format':'VoyagerSourceSnapshot','version':version,'target_guide':'1.7.50','adoption':'PARTIAL_FROM_1.6.14','head':head,'tag':tag,'closure':closure,'playable_included':False,'reference137_complete':bool(original),'files_sha256':manifest}
  readme=('FUENTES Voyager Native '+version+' / guia1.7.50 PARCIAL desde1.6.14\n'
    +'NO incluye jugable: las entregas ejecutables son paquetes separados. Las entregas historicas no se modifican.\n'
    +'Fortalezas/oleadas/F0 aplazados. Ver '+closure+' y PLAN-1x1-1.7.50.md.\n'
    +'MANIFEST-SNAPSHOT.json verifica todos los archivos conservados. VERSION-GIT.bundle contiene historia/etiquetas Git.\n'
    +'Para reconstruir repositorio: git clone VERSION-GIT.bundle proyecto-git; luego recuperar referencias/QA no versionadas de este ZIP si se requieren.\n'
    +'Para compilar/pruebas seguir README y tools de esta version; requiere entorno Linux de desarrollo SDL2/OpenGL/zlib, no runtimeJS al jugar.\n'
    +'La referencia137 completa de reconstruccion esta en reference/original-1.7.37; usar tools/restore-base1750.py con esa ruta y el delta1750 incluido. Original137 si reference137_complete=true; source_complete_workspace de active-version es la procedencia local original, no una dependencia obligatoria del ZIP.\n'
    +'Algunos corpus historicos ausentes NO se regeneran ni se declaran probados. No contiene binarios de juego, caches, .git ni operativos externos.\n')
  dest.parent.mkdir(parents=True,exist_ok=True)
  with zipfile.ZipFile(dest,'x',compression=zipfile.ZIP_DEFLATED,compresslevel=6) as z:
   for n,p in sorted(source.items()):
    data=p.read_bytes()
    if sha(data)!=manifest[n]:raise RuntimeError('Input changed '+n)
    z.writestr('voyager-native/'+n,data)
   z.writestr('voyager-native/MANIFEST-SNAPSHOT.json',json.dumps(info,indent=2,ensure_ascii=False)+'\n');z.writestr('voyager-native/LEEME-SNAPSHOT.txt',readme)
  with zipfile.ZipFile(dest) as z:
   if z.testzip() is not None:raise RuntimeError('CRC failure')
   if len(z.namelist())!=len(manifest)+2 or len(set(z.namelist()))!=len(z.namelist()):raise RuntimeError('ZIP inventory mismatch')
   for n,want in manifest.items():
    if sha(z.read('voyager-native/'+n))!=want:raise RuntimeError('ZIP content differs '+n)
  if git('rev-parse','HEAD')!=head or git('diff','--name-only','HEAD'):raise RuntimeError('Worktree changed during pack')
 data=dest.read_bytes();result={'path':str(dest),'version':version,'head':head,'tag':tag,'size':len(data),'md5':hashlib.md5(data).hexdigest(),'sha256':sha(data),'members':len(manifest)+2,'all_member_sha256_verified':True,'reference137_complete':bool(original)}
 print('SOURCE_SNAPSHOT_PASS '+json.dumps(result),flush=True);return result
if __name__=='__main__':
 if len(sys.argv) not in (3,4):raise SystemExit('root new.zip [original137]')
 pack(Path(sys.argv[1]),Path(sys.argv[2]),Path(sys.argv[3]) if len(sys.argv)==4 else None)
