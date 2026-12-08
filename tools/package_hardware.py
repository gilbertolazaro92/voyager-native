#!/usr/bin/env python3
"""Source-matched i686 hardware-test delivery. No builds, uploads or pruning.
Run after tools/check-hardware108.py. Never replaces an existing deliverable.
"""
from pathlib import Path
import sys,json,hashlib,zipfile,shutil,subprocess,os
R=Path(__file__).resolve().parents[1];C=json.loads(Path(sys.argv[1]).read_text());Q=R/C['build_directory'];E=R.parent/'entregas';name='voyager-native-'+C['version']+'-linux-i686';D=E/name;Z=E/(name+'.zip');X=Q/'package-extracted';sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
assert not D.exists()and not Z.exists()and not X.exists(),'Inspect existing package before retrying'
proof=json.loads((Q/'smoke/results.json').read_text());assert proof['status']=='PASS'and proof['mode']=='i686'and proof['version']==C['version'];B=Q/'stage/bin/voyager-native-i686';assert sha(B)==proof['binary_sha256'];assert B.read_bytes()[:5]==b'\x7fELF\x01'
for n,h in proof['sources'].items():assert sha(R/n)==h,n
D.mkdir();(D/'bin').mkdir();shutil.copy2(B,D/'bin/voyager-native-i686');(D/'bin/voyager-native-i686').chmod(0o755)
for folder in ['src','assets']:shutil.copytree(R/folder,D/folder)
for n in ['Makefile','recompilar.sh','recompilar-i686.sh','probar-hardware.sh','COMPILAR-DEBIAN13.md']:shutil.copy2(R/n,D/n)
shutil.copy2(R/C['readme'],D/'README.md');shutil.copytree(Q/'demo',D/'demo');(D/'qa').mkdir();shutil.copy2(Q/'smoke/results.json',D/'qa/build-validation.json')
for n,s in {'jugar.sh':'exec "$BASE/bin/voyager-native-i686" "$@"','expedicion.sh':'exec "$BASE/bin/voyager-native-i686" "$@"','gestor-expediciones.sh':'exec "$BASE/bin/voyager-native-i686" --journey-menu "$@"'}.items():
 (D/n).write_text('#!/bin/sh\nset -eu\nBASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\n'+s+'\n')
(D/'probar-expedicion.sh').write_text('''#!/bin/sh
set -eu
BASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [ "$#" -lt 1 ] || [ "$#" -gt 2 ]; then echo "Uso: $0 CARPETA_NUEVA [journey|regreso|estacion]" >&2; exit 64; fi
DEMO=${2:-journey}
case "$DEMO" in journey|regreso|estacion) ;; *) echo 'Demo desconocida' >&2; exit 64;; esac
mkdir -- "$1"
cp -- "$BASE/demo/$DEMO.vyjourney" "$1/journey.vyjourney"
exec "$BASE/bin/voyager-native-i686" --journey-resume "$1"
''')
for p in D.glob('*.sh'):p.chmod(0o755)
files={str(p.relative_to(D)):sha(p)for p in sorted(D.rglob('*'))if p.is_file()};(D/'SHA256SUMS').write_text(''.join(h+'  '+n+'\n'for n,h in files.items()))
with zipfile.ZipFile(Z,'x',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
 for p in sorted(D.rglob('*')):
  if p.is_file():assert not p.is_symlink();z.write(p,str(p.relative_to(E)))
 assert z.testzip()is None
 for n,h in files.items():assert hashlib.sha256(z.read(name+'/'+n)).hexdigest()==h
 z.extractall(X)
T=X/name
for p in [T/'bin/voyager-native-i686',*T.glob('*.sh')]:p.chmod(0o755)
elf=[str(p.relative_to(T))for p in T.rglob('*')if p.is_file()and p.read_bytes()[:4]==b'\x7fELF'];assert elf==['bin/voyager-native-i686'],elf
p=subprocess.run(['sha256sum','-c','SHA256SUMS'],cwd=T,text=True,capture_output=True);assert p.returncode==0 and not p.stderr;(Q/'extracted-sha256sum.log').write_text(p.stdout)
env=os.environ.copy();env.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',HOME=str(X/'home'),XDG_DATA_HOME=str(X/'data'),XDG_CONFIG_HOME=str(X/'config'),XDG_CACHE_HOME=str(X/'cache'))
records=[]
commands=[('help',['./jugar.sh','--help']),('surface',['./jugar.sh','--game','--quality','1','--frames','3']),('manager',['./gestor-expediciones.sh','--journey-slots',str(X/'slots'),'--journey-browse',str(T/'demo'),'--journey-frames','2']),('script',['bash','./probar-hardware.sh',str(X/'hardware isolated'), '2'])]
for label,args in commands:
 cmd=args if label=='help'else ['xvfb-run','-a',*args];p=subprocess.run(cmd,cwd=T,env=env,capture_output=True,text=True,timeout=240);(Q/('extracted-'+label+'.log')).write_text(p.stdout);(Q/('extracted-'+label+'-stderr.log')).write_text(p.stderr);assert p.returncode==0 and not p.stderr,(label,p.stdout[-1500:],p.stderr[-3000:]);records.append(dict(name=label,returncode=p.returncode))
h=X/'hardware isolated';reports=list(h.glob('*.json'));assert len(reports)==13,len(reports)
for p in reports:
 v=json.loads(p.read_text());assert v['port_version']==C['version']and v['pointer_bits']==32 and v['gl']['errors_observed']==0
for n in ['journey','regreso','estacion']:assert sha(h/('demo-'+n)/'journey.vyjourney')==sha(T/'demo'/(n+'.vyjourney'))
for n,v in files.items():assert sha(T/n)==sha(D/n)==v,n
kept=Q/'extracted-hardware-evidence';kept.mkdir()
for p in h.iterdir():
 if p.is_file():shutil.copy2(p,kept/p.name)
v=dict(status='PASS_I686_ONLY_BUILD_AND_PACKAGE',version=C['version'],guide='1.6.14',name=Z.name,bytes=Z.stat().st_size,sha256=sha(Z),md5=hashlib.md5(Z.read_bytes()).hexdigest(),members=len(files)+1,binary_sha256=sha(B),elf_members=elf,CRC='PASS',all_members_identical='PASS',extracted_launcher_checks=records,isolated_hardware_script_actual_cases=13,sources=proof['sources'],limits=proof['limits'])
(E/(name+'-verification.json')).write_text(json.dumps(v,indent=2)+'\n');(E/(name+'.sha256')).write_text(v['sha256']+'  '+Z.name+'\n');(Q/'package-verification.json').write_text(json.dumps(v,indent=2)+'\n')
print('HARDWARE_I686_PACKAGE_PASS',json.dumps({k:v[k]for k in ['name','bytes','sha256','members']}),flush=True)
