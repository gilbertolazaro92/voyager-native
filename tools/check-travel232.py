#!/usr/bin/env python3
"""232: Fase1 §5.2 composición circular byte-exacta del panorama clásico.

Decisión del usuario 2026-12-16: implementación §5.2 (depués de la ronda de medición 231):
composición circular/parcial en CPU, byte-equivalente, sin tocar blend ni GL. Por capa se
conserva una extensión cíclica ext[i] = src[i mod w] (construida sólo si cambia la banda o el
ancho interno); la composición es una copia lineal que sustituye al bucle wrapi por segmentos
(mismo resultado incluido el paso de premultiplicación y el stack de capas). Oráculo:
tests/panorama232_tests.cpp (PANORAMA232_CPU_PASS, comparación byte a byte contra el bucle
wrapi histórico, anchos menores/iguales/mayores que el viewport, varios shifts y tras update).
src/main.cpp amplía la línea PANORAMA_* con PANORAMA_EXT_BUILDS=. Cero cambio visual.

Modos: focused o native (compila y ejecuta tests/panorama232_tests.cpp,
tests/panorama231_tests.cpp, tests/panorama230_cpu_tests.cpp, tests/travel229_tests.cpp,
tests/travel221_tests.cpp, tests/travel223_tests.cpp, tests/journey79_tests.cpp y
tests/journey80_tests.cpp). i686 y san disponibles (san cubre panorama232/231/230 + travel229/221/223).
Baseline: ae3d514db805f7a8c2d7283dc7b1cf565723d35c (ronda-230, fuentes 0.230.0, tag v0.230.0).
Sin dependencias GL: la construcción circular corre sólo en el App (CI Ubuntu).

Variables de entorno:
  TRAVEL232_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  TRAVEL232_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
  TRAVEL232_SCRATCH       directorio scratch aislado
"""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
MODE=sys.argv[1] if len(sys.argv)>1 else 'native'
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('TRAVEL232_SCRATCH'):
 S=Path(os.environ['TRAVEL232_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='travel232-'))
BASELINE='a97fa81d9f46b1deef267b66409af2eec026e5e8'  # ronda-231: instrumentación §5.2 (fuentes 0.231.0); merged a main en a47afd0
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000232-classic-panorama-circular.json').read_text())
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
zinc=os.environ.get('TRAVEL232_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('TRAVEL232_ZLIB_LIB')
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
 print('TRAVEL232_FOCUSED_PASS baseline='+BASELINE)
 sys.exit(0)
regressions=[('tests/panorama232_tests.cpp','panorama232','PANORAMA232_CPU_PASS'),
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
  zinc=os.environ.get('TRAVEL232_ZLIB_INCLUDE')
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
print('TRAVEL232_'+MODE.upper()+'_PASS')
