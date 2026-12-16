#!/usr/bin/env python3
"""222: llamas Journey byte-exactas (celda cacheada por fila, buffers thread_local) y
cadencia de glGetError() fuera de diagnóstico.

Modos: focused (verificación de notas/inputs) o native (compila y ejecuta
tests/flames222_tests.cpp; oráculo INLINE: el test lleva copias literales del
algoritmo pre-ronda (air() real + roots() con estructuras locales) y exige igualdad
exacta de coordenadas, color, ancho, alfa y orden de segmentos, más raíces
bit-exactas y contadores FlamesProbe). i686 y san disponibles para CI.

Baseline: 3bb9d75c1abd53da2cab55e0b3a46af64f1713c7 (ronda-221, fuentes 0.221.0).
No toca cierres históricos ni recompila el juego. Sin dependencias gráficas.

Variables de entorno para entornos sin zlib de desarrollo:
  FLAMES222_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  FLAMES222_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
  FLAMES222_SCRATCH       directorio scratch aislado (fuera del repo por defecto: tempdir)
"""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
BASELINE='3bb9d75c1abd53da2cab55e0b3a46af64f1713c7'
MODE=sys.argv[1] if len(sys.argv)>1 else 'native'
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('FLAMES222_SCRATCH'):
 S=Path(os.environ['FLAMES222_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='flames222-'))
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000222-flames-glframecheck.json').read_text())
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
# bin/ y dist/ son artefactos locales de build/release, nunca se confirman ni versionan.
ARTIFACT_PREFIXES=('bin/','dist/')
for name in dirty:
 if any(name.startswith(p) for p in ARTIFACT_PREFIXES): continue
 assert name in allowed,f'cambio local no previsto: {name}'
inputs={str(p.relative_to(R)):sha(p) for d in ('src','tests','tools','assets','reference','qa-external') for p in (R/d).rglob('*') if p.is_file()}
t=time.monotonic()
flags=['-std=c++17','-O2','-ffp-contract=off','-I'+str(S),'-I'+str(R/'src')]
zinc=os.environ.get('FLAMES222_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('FLAMES222_ZLIB_LIB')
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
 print('FLAMES222_FOCUSED_PASS baseline='+BASELINE)
 sys.exit(0)
out=S/'flames222'
build=subprocess.run(['g++',*flags,str(R/'tests/flames222_tests.cpp'),'-o',str(out),*libs],capture_output=True,text=True,timeout=1800)
(S/'flames222-build.log').write_text(build.stdout+'\n'+build.stderr)
assert build.returncode==0,build.stderr
run([out],'FLAMES222_CPU_PASS')
assert {n:sha(R/n) for n in inputs}==inputs,'entradas modificadas durante la ejecución'
print('FLAMES222_'+MODE.upper()+'_PASS')
