#!/usr/bin/env python3
"""229: tránsito/llegada — cancelar y aceptar AUTOGUARDAN siempre (decisión del usuario 2026-12-16).

Alinea CancelTransit y AcceptArrival con la semántica que BeginTransit/viaje ya tiene
desde la ronda-221: un solo gesto — autoguarda (checkpoint Fault::None) y exige durabilidad
confirmada antes de cruzar la frontera; si la publicación queda Uncertain, rechaza
NeedsCheckpoint sin publicar ni destruir bytes locales. Antes ambas fronteras rechazaban
NeedsCheckpoint en sesión sucia y el jugador debía pulsar F5 a mano (texto anterior
"Cancelar exige estado guardado", "Llegada pendiente: F5 guarda"). Los paneles ahora dicen
que Cancelar autoguarda y vuelve; la llegada dice que Enter guarda y acepta.

Cambios: src/journey_controller.hpp (autoguardado en transition() para
CancelTransit/AcceptArrival, espejo de BeginTransit; textos del frame() de fase Arrival),
src/journey_console.hpp (línea del panel de ruta activa: "Cancelar / autoguarda y vuelve"),
src/journey_visual.hpp (guía de tránsito en curso: cancelar guarda automáticamente),
tests/travel229_tests.cpp (NUEVO), tests/travel221_tests.cpp (aserciones de política
actualizadas: cancelar/llegar sucio autoguarda — antes fijaban NeedsCheckpoint),tests/travel229_tests.cpp (NUEVO), tests/travel221_tests.cpp (aserciones de política
actualizadas), tests/journey79_tests.cpp (bloque de llegada actualizado: el autoguardado
publica antes del fallo inyectado), src/journey_panel.hpp (botones "Cancelar transito" y
"Aceptar llegada" habilitados siempre con la autoguarda, como VIAJAR en 221), y regresión
directa de travel223/journey79/journey80. Comportamiento controlado del controlador y del
panel; sin tocar render, formato de partidas ni fórmulas. La escena de llegada (Enter/A)
sigue con su checkpoint explícito + re-armado previo a perform() (belt and braces);
la autoguarda del controlador cubre los demás caminos (botón del panel, tests).

Modos: focused (baseline+conjunto de cambios) o native (compila y ejecuta
tests/travel229_tests.cpp, tests/travel221_tests.cpp, tests/travel223_tests.cpp,
tests/journey79_tests.cpp y tests/journey80_tests.cpp como regresión). i686 y san disponibles
(san cubre sólo travel229/travel221/travel223 por tiempo de ejecución bajo ASan).
Baseline: 95186a15b5ecc6854c7bef2c6be80bd84a0facab (ronda-228, fuentes 0.228.0, merge main).
Sin dependencias gráficas: suite CPU del controlador. Sin SDL/GL local: la ejecución completa
del Host en App está cubierta por CI SDL/GL para lo que CI compila (eva220/suit125);
estos checkers no sustituyen a jugar. Eventuales JOURNEY80 rojos en este host son el
pre-existente conocido (aserción de arranque idéntica en baseline), no de esta ronda.

Variables de entorno para entornos sin zlib de desarrollo:
  TRAVEL229_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  TRAVEL229_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
  TRAVEL229_SCRATCH       directorio scratch aislado (fuera del repo por defecto: tempdir)
"""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
MODE=sys.argv[1] if len(sys.argv)>1 else 'native'
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('TRAVEL229_SCRATCH'):
 S=Path(os.environ['TRAVEL229_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='travel229-'))
BASELINE='95186a15b5ecc6854c7bef2c6be80bd84a0facab'  # ronda-228: aves55 P01 continuación (fuentes 0.228.0), main 95186a1
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000229-transit-autosave.json').read_text())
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
zinc=os.environ.get('TRAVEL229_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('TRAVEL229_ZLIB_LIB')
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
 print('TRAVEL229_FOCUSED_PASS baseline='+BASELINE)
 sys.exit(0)
regressions=[('tests/travel229_tests.cpp','travel229','TRAVEL229_CPU_PASS'),
              ('tests/travel221_tests.cpp','travel221','TRAVEL221_CPU_PASS'),
              ('tests/travel223_tests.cpp','travel223','TRAVEL223_CPU_PASS')]
if MODE=='native':
 regressions+=[('tests/journey79_tests.cpp','journey79','JOURNEY79_CPU_PASS'),
               ('tests/journey80_tests.cpp','journey80','JOURNEY80_CPU_PASS')]
for source,name,marker in regressions:
 out=S/name
 if name=='journey80':
  ef=['-std=c++17','-O0','-g0','-ffp-contract=off','-I'+str(S),'-I'+str(R/'src'),'-I'+str(R/'tests')]
  zinc=os.environ.get('TRAVEL229_ZLIB_INCLUDE')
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
print('TRAVEL229_'+MODE.upper()+'_PASS')
