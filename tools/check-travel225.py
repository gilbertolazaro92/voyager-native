#!/usr/bin/env python3
"""225: exposición solar del App clásico (P02 solar56App + §6.2 endpoint de diagnósticos de caché).

App-owned cached origin-system resolve (catalog::Origin / StellarOrigin, nunca la semilla
de terreno); grado solar global Screen/Multiply tras el mundo y antes del lavado de
lámpara; guardados legacy sin ruta celeste exactamente neutros (sin grado); caché y
builds/bytes de banda/marco/mezcla del panorama expuestos vía VOYAGER_DIAGNOSTICS.
Modos: focused (baseline+conjunto de cambios; sin oráculo byte) o native
(compila y ejecuta tests/app_solar_exposure_tests.cpp). i686 y san disponibles.
Baseline: a8c2bad (ronda-224, fuentes 0.224.0). Sin SDL/GL: la suite es CPU pura.
La compilación y ejecución de journey80/travel221/travel223 como regresión se
documenta en cierres/RONDA-225.md (los checkers de rondas previas fijan sus changesets).

Variables de entorno para entornos sin zlib de desarrollo:
  TRAVEL225_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  TRAVEL225_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
  TRAVEL225_SCRATCH       directorio scratch aislado (fuera del repo por defecto: tempdir)
"""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
MODE=sys.argv[1] if len(sys.argv)>1 else 'native'
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('TRAVEL225_SCRATCH'):
 S=Path(os.environ['TRAVEL225_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='travel225-'))
def revparse(spec):
 p=subprocess.run(['git','rev-parse',spec],cwd=R,capture_output=True,text=True)
 assert p.returncode==0,f'no se puede resolver {spec}'
 return p.stdout.strip()
BASELINE=revparse('a8c2bad^{commit}')  # ronda-224: contratos JOURNEY80 (fuentes 0.224.0)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000225-app-solar-exposure.json').read_text())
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
zinc=os.environ.get('TRAVEL225_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('TRAVEL225_ZLIB_LIB')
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
 print('TRAVEL225_FOCUSED_PASS baseline='+BASELINE)
 sys.exit(0)
for source,name,marker in (('tests/app_solar_exposure_tests.cpp','appsolar225','APP_SOLAR225_CPU_PASS'),):
 out=S/name
 build=subprocess.run(['g++',*flags,str(R/source),'-o',str(out),*libs],capture_output=True,text=True,timeout=1800)
 (S/(name+'-build.log')).write_text(build.stdout+'\n'+build.stderr)
 assert build.returncode==0,build.stderr
 run([out],marker)
assert {n:sha(R/n) for n in inputs}==inputs,'entradas modificadas durante la ejecución'
print('TRAVEL225_'+MODE.upper()+'_PASS')
