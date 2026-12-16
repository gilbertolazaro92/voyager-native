#!/usr/bin/env python3
"""227: Fase1 §5.1 pasos 1-2 — instrumentación y medición de coste del panorama Journey.

§5.1 del reporte EM250 pedía: (1) instrumentar frames reconstruidos, cambios de clave,
píxeles copiados, bytes mezclados y reconstrucciones de spans; (2) medir por separado uno,
dos y tres niveles de crestas y una vs dos familias; (3) sólo con ese coste observado,
evaluar la ruta por capas/UV. Esta ronda entrega pasos 1-2: JourneyBackground::Stats y
VOYAGER_DIAGNOSTICS ganan frameNoop/frameShiftOnly/frameKeyRebuilds/panoramaNoChange/
panoramaSetRebuilds/panoramaSetSkips (atribución de recomposición: desplazamiento puro vs
clave; early-return vs set con/sin cambios). La ruta de producción NO cambia.
Modos: focused (baseline+conjunto de cambios; sin oráculo byte) o native
(compila y ejecuta tests/panorama227_tests.cpp: contadores exactos, determinismo byte del
flujo de rects entre instancias, medición local sin compuertas). i686 y san disponibles.
Baseline: f0da1cb (ronda-226, fuentes 0.226.0). Sin SDL/GL: la suite es CPU pura.
La compilación y ejecución de journey80/travel221/travel223/ronda-226 como regresión se
documenta en cierres/RONDA-227.md (los checkers de rondas previas fijan sus changesets).

Variables de entorno para entornos sin zlib de desarrollo:
  TRAVEL227_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  TRAVEL227_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
  TRAVEL227_SCRATCH       directorio scratch aislado (fuera del repo por defecto: tempdir)
"""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
MODE=sys.argv[1] if len(sys.argv)>1 else 'native'
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('TRAVEL227_SCRATCH'):
 S=Path(os.environ['TRAVEL227_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='travel227-'))
def revparse(spec):
 p=subprocess.run(['git','rev-parse',spec],cwd=R,capture_output=True,text=True)
 assert p.returncode==0,f'no se puede resolver {spec}'
 return p.stdout.strip()
BASELINE=revparse('f0da1cb^{commit}')  # ronda-226: aves55 P01 (fuentes 0.226.0)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000227-journey-panorama-cost.json').read_text())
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
zinc=os.environ.get('TRAVEL227_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('TRAVEL227_ZLIB_LIB')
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
 print('TRAVEL227_FOCUSED_PASS baseline='+BASELINE)
 sys.exit(0)
for source,name,marker in (('tests/panorama227_tests.cpp','panorama227','PANORAMA227_CPU_PASS'),):
 out=S/name
 build=subprocess.run(['g++',*flags,str(R/source),'-o',str(out),*libs],capture_output=True,text=True,timeout=1800)
 (S/(name+'-build.log')).write_text(build.stdout+'\n'+build.stderr)
 assert build.returncode==0,build.stderr
 run([out],marker)
assert {n:sha(R/n) for n in inputs}==inputs,'entradas modificadas durante la ejecución'
print('TRAVEL227_'+MODE.upper()+'_PASS')
