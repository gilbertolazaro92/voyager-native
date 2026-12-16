#!/usr/bin/env python3
"""230: Fase1 §5.1 ruta alternativa (familia única) — panorama Journey por tejas GL.

Implementación (decisión del usuario 2026-12-16, pasos 3-7 del informe EM250): las bandas
del panorama se suben como texturas GL 1.4 (JourneyPanoramaGL, caché de 6 entradas por
(semilla,columnas,familia,capa)) y se dibujan como tejas con parallax, sin recomponer la
imagen 674×160 ni reconstruir spans. La ruta de biomas mezclados (t>0) y la de space>0
(fade por byte) conservan el camino de producción EXACTO (el functor GL no se compromete;
records de rects idénticos verificados en CPU). A/B byte verificado por
tests/journey_panorama_gl_tests.cpp (CI Mesa/Xvfb) y por tests/panorama230_cpu_tests.cpp
(CPU local: prefix/suffix idénticos salvo el hueco del panorama; cero frames compuestos).

Modos: focused (baseline+conjunto de cambios) o native (compila y ejecuta
tests/panorama230_cpu_tests.cpp, tests/travel229_tests.cpp, tests/travel221_tests.cpp,
tests/travel223_tests.cpp, tests/journey79_tests.cpp y tests/journey80_tests.cpp).
i686 y san disponibles (san cubre panorama230 + travel229/221/223 por tiempo).
Baseline: 472aeeacc61848d88f707d2e731b10408f880841 (ronda-229, fuentes 0.229.0).
Sin dependencias GL en local: la A/B GL corre en CI (.github/workflows/sdl-tests.yml).

Variables de entorno para entornos sin zlib de desarrollo:
  TRAVEL230_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  TRAVEL230_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
  TRAVEL230_SCRATCH       directorio scratch aislado (fuera del repo por defecto: tempdir)
"""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
MODE=sys.argv[1] if len(sys.argv)>1 else 'native'
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('TRAVEL230_SCRATCH'):
 S=Path(os.environ['TRAVEL230_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='travel230-'))
BASELINE='472aeeacc61848d88f707d2e731b10408f880841'  # ronda-229: autoguardado de tránsito (fuentes 0.229.0)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000230-panorama-gl.json').read_text())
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
zinc=os.environ.get('TRAVEL230_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('TRAVEL230_ZLIB_LIB')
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
 print('TRAVEL230_FOCUSED_PASS baseline='+BASELINE)
 sys.exit(0)
regressions=[('tests/panorama230_cpu_tests.cpp','panorama230','PANORAMA230_CPU_PASS'),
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
  zinc=os.environ.get('TRAVEL230_ZLIB_INCLUDE')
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
print('TRAVEL230_'+MODE.upper()+'_PASS')
