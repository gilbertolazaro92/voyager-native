#!/usr/bin/env python3
"""228: aves55 §P01 continuación — consumidores del pipeline de aves auditados por diferencial.
near(): multiplicidad del barrido envuelto verificada contra fuerza bruta en
mundos de 16/32/64 columnas para rangos 8/140/500 (duplicados envueltos sólo cuando
2r+1>cols; ausencia absoluta de candidatos espurios). perchValid(): reglas exactas
(sentinela -2, índice fuera de rango, mundo terrestre / copa). landingFor() y
cruiseFloor(): diferencial contra referencia independiente (feasibilidad d<=202,
exclusiones clearOfBase/joya/ojo/percha-25px, puntuación con sesgo 320 por percha
de árbol, replicación del orden de iteración) en 180+120 mundos aleatorios con
LCG determinista; resultado: cero divergencias. cultivation::install(): jardín
restaurado dedicado (append exacto, phase/time restaurados, rebind invalida copas,
near() ve maduros y oculta plantones, captura↔instalación viceversa, doble
instalación/columna ocupada/planeta estéril rechazados sin mutar).
Resultado de la auditoría: sin defectos nuevos (a diferencia de bind/crown en 226).
Semántica bloqueada por 483 checks; no se alteró ninguna fórmula de aves.
Modos: focused (baseline+conjunto de cambios; sin oráculo byte) o native
(compila y ejecuta tests/sail228_tests.cpp: near por fuerza bruta, landingFor/cruiseFloor
diferenciales contra referencia, install() dedicado). i686 y san disponibles.
Baseline: 4014ac4 (ronda-227, fuentes 0.227.0). Sin SDL/GL: la suite es CPU pura.
La compilación y ejecución de sail226/panorama227/journey80/travel221/travel223 como regresión se
documenta en cierres/RONDA-228.md (los checkers de rondas previas fijan sus changesets).

Variables de entorno para entornos sin zlib de desarrollo:
  TRAVEL228_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  TRAVEL228_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
  TRAVEL228_SCRATCH       directorio scratch aislado (fuera del repo por defecto: tempdir)
"""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
MODE=sys.argv[1] if len(sys.argv)>1 else 'native'
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('TRAVEL228_SCRATCH'):
 S=Path(os.environ['TRAVEL228_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='travel228-'))
def revparse(spec):
 p=subprocess.run(['git','rev-parse',spec],cwd=R,capture_output=True,text=True)
 assert p.returncode==0,f'no se puede resolver {spec}'
 return p.stdout.strip()
BASELINE=revparse('4014ac4^{commit}')  # ronda-227: panorama Journey coste (fuentes 0.227.0)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000228-aves55-consumers-audit.json').read_text())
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
zinc=os.environ.get('TRAVEL228_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('TRAVEL228_ZLIB_LIB')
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
 print('TRAVEL228_FOCUSED_PASS baseline='+BASELINE)
 sys.exit(0)
for source,name,marker in (('tests/sail228_tests.cpp','sail228','SAIL228_CPU_PASS'),):
 out=S/name
 build=subprocess.run(['g++',*flags,str(R/source),'-o',str(out),*libs],capture_output=True,text=True,timeout=1800)
 (S/(name+'-build.log')).write_text(build.stdout+'\n'+build.stderr)
 assert build.returncode==0,build.stderr
 run([out],marker)
assert {n:sha(R/n) for n in inputs}==inputs,'entradas modificadas durante la ejecución'
print('TRAVEL228_'+MODE.upper()+'_PASS')
