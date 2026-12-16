#!/usr/bin/env python3
"""233: corpus aves55 1.6.7 — equivalencia byte de la implementación Nativa.

Decisión del usuario 2026-12-16: versionar el corpus (crowns.txt, routes.gz, art.txt,
rgba.gz ≈ 2,6 MB) y cablear la replay en CI. Equivalencia verificada en local:
PASS sails 64bit checks=24313965 crowns=192 steps=28800 bird_states=115200 poses=896
RGBA=exact. El corpus se regeneró del original 1.6.7 con node --experimental-vm-modules
tools/export_sails.cjs y los SHA256 coinciden con reference/sails-1.6.7/report.json.
CI (.github/workflows/sdl-tests.yml): step "Run sails_tests (aves55 1.6.7 corpus byte)".

Modos: focused (baseline+conjunto de cambios) o native (compila y ejecuta
tests/sails_tests.cpp y la regresión clásica: panorama232/231/230, travel229/221/223).
i686 y san disponibles.
Baseline: bbb94593fe3b53c412f327df17e61fcc3d3a989e (merge PR #5 en main, fuentes 0.232.0; tag v0.232.0).

Variables de entorno:
  TRAVEL233_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  TRAVEL233_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
  TRAVEL233_SCRATCH       directorio scratch aislado
"""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
MODE=sys.argv[1] if len(sys.argv)>1 else 'native'
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('TRAVEL233_SCRATCH'):
 S=Path(os.environ['TRAVEL233_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='sails233-'))
BASELINE='bbb94593fe3b53c412f327df17e61fcc3d3a989e'  # merge PR #5 en main (ronda-232, tag v0.232.0)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000233-aves55-corpus.json').read_text())
allowed=set(plan['changes'])
head=subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip()
if subprocess.run(['git','merge-base','--is-ancestor',BASELINE,'HEAD'],cwd=R).returncode!=0:
 assert False,f'HEAD {head} no desciende de la baseline {BASELINE}'
dirty=set()
for ln in subprocess.check_output(['git','status','--porcelain','-uall'],cwd=R,text=True).splitlines():
 name=ln[3:]
 if ' -> ' in name: name=name.split(' -> ',1)[1]
 if name: dirty.add(name)
for name in dirty:
 assert name in allowed,f'cambio local no previsto: {name}'
inputs={str(p.relative_to(R)):sha(p) for d in ('src','tests','tools','assets','reference','qa-external') for p in (R/d).rglob('*') if p.is_file()}
t=time.monotonic()
flags=['-std=c++17','-O2','-ffp-contract=off','-I'+str(S),'-I'+str(R/'src')]
zinc=os.environ.get('TRAVEL233_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('TRAVEL233_ZLIB_LIB')
libs=[zliblib] if zliblib else ['-lz']
def run(args,marker):
 p=subprocess.run(list(map(str,args)),cwd=R,capture_output=True,text=True,timeout=2800)
 (S/'run.log').write_text(p.stdout);(S/'run-stderr.log').write_text(p.stderr)
 print('exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)))
 print(p.stdout[-2500:]);print(p.stderr[-1500:],file=sys.stderr)
 assert p.returncode==0,'run falló'
 assert marker in p.stdout,marker
 return p
if MODE=='focused':
 print('TRAVEL233_FOCUSED_PASS baseline='+BASELINE)
 sys.exit(0)
regressions=[('tests/sails_tests.cpp','sails233','PASS sails'),
              ('tests/panorama232_tests.cpp','panorama232','PANORAMA232_CPU_PASS'),
              ('tests/panorama231_tests.cpp','panorama231','PANORAMA231_CPU_PASS'),
              ('tests/panorama230_cpu_tests.cpp','panorama230','PANORAMA230_CPU_PASS'),
              ('tests/travel229_tests.cpp','travel229','TRAVEL229_CPU_PASS'),
              ('tests/travel221_tests.cpp','travel221','TRAVEL221_CPU_PASS'),
              ('tests/travel223_tests.cpp','travel223','TRAVEL223_CPU_PASS')]
if MODE=='native':
 regressions+=[('tests/journey79_tests.cpp','journey79','JOURNEY79_CPU_PASS'),
               ('tests/journey80_tests.cpp','journey80','JOURNEY80_CPU_PASS')]
for source,name,marker in regressions:
 out=S/name
 if name=='journey80':
  ef=['-std=c++17','-O0','-g0','-ffp-contract=off','-I'+str(S),'-I'+str(R/'src'),'-I'+str(R/'tests')]
  zinc=os.environ.get('TRAVEL233_ZLIB_INCLUDE')
  if zinc: ef+=['-I',zinc]
  build=subprocess.run(['g++',*ef,str(R/source),'-o',str(out),*libs],capture_output=True,text=True,timeout=2400)
  (S/(name+'-build.log')).write_text(build.stdout+'\n'+build.stderr)
  assert build.returncode==0,build.stderr
  if MODE in ('native','san','i686'):
   # El binario deja qa/journey80-temp-* residuales; limpiarlos mantiene el árbol limpio.
   import shutil
   p=subprocess.run([out],cwd=R,capture_output=True,text=True,timeout=2800)
   (S/'run-journey80.log').write_text(p.stdout);(S/'run-journey80-stderr.log').write_text(p.stderr)
   for leftover in (R/'qa').glob('journey80-temp-*'):
    shutil.rmtree(leftover,ignore_errors=True)
   print('journey80 exit='+str(p.returncode));print(p.stdout[-400:])
   assert p.returncode==0,'journey80 falló'
   assert marker in p.stdout,marker
  continue
 build=subprocess.run(['g++',*flags,str(R/source),'-o',str(out),*libs],capture_output=True,text=True,timeout=1800)
 (S/(name+'-build.log')).write_text(build.stdout+'\n'+build.stderr)
 assert build.returncode==0,build.stderr
 run([out],marker)
assert {n:sha(R/n) for n in inputs}==inputs,'entradas modificadas durante la ejecución'
print('TRAVEL233_'+MODE.upper()+'_PASS')
