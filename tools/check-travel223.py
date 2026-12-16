#!/usr/bin/env python3
"""223: carta orbital LOCAL — VIAJAR deshabilitado muestra el motivo real y
LLEGADA acepta con Enter/A/Espacio (o clic en la tarjeta) sin pasar por el
panel EXPERIMENTAL.

Modos: focused (baseline+conjunto de cambios; sin oráculo byte — el cambio no
toca render ni formato; las pruebas son de comportamiento del controlador/escena)
o native (compila y ejecuta tests/travel223_tests.cpp). i686 y san disponibles.
Si la ruta SDL/GL del Host está disponible, ejecutar además los SDL tests con CI.

Baseline: d4358da42ff317e7f3e0a2b0bdaf8df9cabdd5ea (ronda-222, fuentes 0.222.0).
No toca cierres históricos ni recompila el juego. Sin dependencias gráficas.

Variables de entorno para entornos sin zlib de desarrollo:
  TRAVEL223_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  TRAVEL223_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
  TRAVEL223_SCRATCH       directorio scratch aislado (fuera del repo por defecto: tempdir)
"""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
BASELINE='d4358da42ff317e7f3e0a2b0bdaf8df9cabdd5ea'
MODE=sys.argv[1] if len(sys.argv)>1 else 'native'
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('TRAVEL223_SCRATCH'):
 S=Path(os.environ['TRAVEL223_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='travel223-'))
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000223-orbit-reason-arrival.json').read_text())
allowed=set(plan['changes'])
head=subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip()
if subprocess.run(['git','merge-base','--is-ancestor',BASELINE,'HEAD'],cwd=R).returncode!=0:
 assert False,f'HEAD {head} no desciende de la baseline {BASELINE}'
# Cambios sin confirmar deben pertenecer a la ronda; tras confirmar, el árbol está limpio y esto pasa siempre.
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
zinc=os.environ.get('TRAVEL223_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('TRAVEL223_ZLIB_LIB')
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
 print('TRAVEL223_FOCUSED_PASS baseline='+BASELINE)
 sys.exit(0)
for source,name,marker in (('tests/travel223_tests.cpp','travel223','TRAVEL223_CPU_PASS'),):
 out=S/name
 build=subprocess.run(['g++',*flags,str(R/source),'-o',str(out),*libs],capture_output=True,text=True,timeout=1800)
 (S/(name+'-build.log')).write_text(build.stdout+'\n'+build.stderr)
 assert build.returncode==0,build.stderr
 run([out],marker)
assert {n:sha(R/n) for n in inputs}==inputs,'entradas modificadas durante la ejecución'
print('TRAVEL223_'+MODE.upper()+'_PASS')
