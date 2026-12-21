#!/usr/bin/env python3
"""238: viaje pantalla completa auto-conducido (flujo ddc/xdc) — contratos y regresión.

La ronda-238 porta el «viaje pantalla completa» de la referencia 1.8.1: el tránsito
y la llegada son una escena a pantalla completa que avanza sola con el reloj del
modelo; la entrada es inerte en esas fases (cero ejes/botones), Esc pausa y F5 sólo
guarda. El panel, la hoja EXPERIMENTAL y los botones nunca se abren ni se proyectan
en Transit/Arrival; la llegada se acepta automáticamente en la frontera de escena
(comando sintético Game+AcceptArrival que nunca se pinta) y la salida nunca ofreció
tarjeta.

Contratos fijados (focused): panel oculto en Transit/Arrival (visible()), cero botones
proyectados en routePhase, console y visual actualizados ("avanza sola"), rama
Transit/Arrival de la escena con aceptación automática, journey80 migrada a 238.
Las suites archivadas incompatibles con este flujo (p.ej. tests/console182_tests.cpp,
rojo pre-existente por diseño 238) NO se migran ni se fuerzan en verde: quedan como
archivo fuera del alcance. tests/journey80_tests.cpp es la única suite de contratos
de escena migrada.

Cambios: src/journey_scene.hpp (rama Transit/Arrival; comentario clarificador del
comando sintético de llegada), src/journey_panel.hpp (visible() oculta el panel en
Transit/Arrival; routePhase limpia botones proyectados), src/journey_console.hpp y
src/journey_visual.hpp (textos 238), src/journey_host.hpp (warp full-screen con disco
de destino; sólo syntax/host-build, nunca ejecutado en hardware),
src/journey_controller.hpp (frontera de escena), tests/journey80_tests.cpp (migrada,
PASS tours=6 checks=1350), .github/workflows/build-release.yml (texto 1.8.1),
.github/workflows/sdl-tests.yml (paso de CI con este checker),
rounds/000238-route-fullscreen-warp.json (allowlist de esta ronda).

Modos: focused (contrato estático + allowlist git), native (compila y ejecuta
tests/journey80_tests.cpp, travel223, travel229, travel221 y journey79 como
regresión), i686 y san (sólo travel229/223/221). journey80 se compila con g++ -O0
(host g++-12 hace ICE en acción_sound.hpp del host, no en esta suite).
Baseline: 2c816850daee21778b26626b54135e62a42edd1b (ronda-235, fuentes 0.235.0, main).

Sin dependencias gráficas: suite CPU del controlador/escena. Sin SDL/GL: la ejecución
completa del Host no se verifica aquí; la compilación syntax-only del Host y el smoke
headless con stubs GL/EGL en GitHub Actions cubren lo que en este entorno puede
compilar. Nada de esto certifica hardware/FPS/GPU ni la escena 238 en pantalla.

Variables de entorno para entornos sin zlib de desarrollo:
  TRAVEL238_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  TRAVEL238_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
  TRAVEL238_SCRATCH       directorio scratch aislado (fuera del repo por defecto: tempdir)
"""
from pathlib import Path
import hashlib,json,os,re,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
# ronda-265: separación (control de ámbito) / (validación técnica) / (control de entrega).
#   --scope   revisión de ámbito: git status vs allowlist de la ronda-238 (review-time, no bloquea CI).
#   default   validación técnica: contratos + compilación + suites; funciona con árbol modificado.
ARGV=[a for a in sys.argv[1:] if a!='--scope']
SCOPE='--scope' in sys.argv[1:]
MODE=ARGV[0] if ARGV else 'native'
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('TRAVEL238_SCRATCH'):
 S=Path(os.environ['TRAVEL238_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='travel238-'))
BASELINE='2c816850daee21778b26626b54135e62a42edd1b'  # ronda-235: base 1.8.1 (fuentes 0.235.0)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000238-route-fullscreen-warp.json').read_text())
allowed=set(plan['changes'])
head=subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip()
if subprocess.run(['git','merge-base','--is-ancestor',BASELINE,'HEAD'],cwd=R).returncode!=0:
 assert False,f'HEAD {head} no desciende de la baseline {BASELINE}'
if SCOPE:
 dirty=set()
 for ln in subprocess.check_output(['git','status','--porcelain','-uall'],cwd=R,text=True).splitlines():
  name=ln[3:]
  if ' -> ' in name: name=name.split(' -> ',1)[1]
  if name: dirty.add(name)
 for name in dirty:
  assert name in allowed,f'cambio local no previsto: {name}'
 print('ok: control de ámbito (allowlist ronda-238) conforme:',sorted(dirty))
else:
 print('nota: control de ámbito omitido (use --scope); validación técnica sobre árbol actual')
# qa-external/ retirado de este snapshot en la limpieza documental (orden del usuario 2026-12-21); el directorio ya no existe en el árbol.
inputs={str(p.relative_to(R)):sha(p) for d in ('src','tests','tools','assets','reference') for p in (R/d).rglob('*') if p.is_file()}
t=time.monotonic()

def read(name):
 return (R/name).read_text()

def require(cond,msg):
 assert cond,msg
 print('ok:',msg)

# --- Contratos estáticos 238 (focused siempre; native también los comprueba) ---
panel=read('src/journey_panel.hpp')
m=re.search(r'bool visible\(\)const\{[^}]*\}',panel)
require(m is not None,'journey_panel.hpp declara visible()')
require('Journey::Phase::Transit' in m.group(0) and 'Journey::Phase::Arrival' in m.group(0),
        'panel NO visible en Transit/Arrival (238: el warp no ofrece panel)')
m=re.search(r'bool actionSheet\(\)const\{[^}]*\}',panel)
require(m is not None,'journey_panel.hpp declara actionSheet()')
require('Journey::Phase::Transit' in m.group(0) and 'Journey::Phase::Arrival' in m.group(0),
        'actionSheet() (EXPERIMENTAL) nunca se abre en Transit/Arrival')
require('if(routePhase)out.buttons.clear();' in panel,
        'routePhase proyecta cero botones en Transit/Arrival')
console=read('src/journey_console.hpp')
require('El viaje avanza solo' in console,'console 238: el viaje avanza solo (rama defensiva route)')
visual=read('src/journey_visual.hpp')
require('La pantalla warp avanza sola' in visual,'visual 238: guía de tránsito avanza sola')
require('acepta al aterrizar' in visual,'visual 238: guía de llegada (aceptación automática)')
scene=read('src/journey_scene.hpp')
require('Journey::Phase::Arrival' in scene and 'Action::AcceptArrival' in scene,
        'escena: aceptación automática de la llegada en la frontera')
require('Journey::Phase::Transit' in scene,'escena: rama Transit/Arrival presente')
host=read('src/journey_host.hpp')
require('warpPhase' in host,'host: warp a pantalla completa en Transit/Arrival')
j80=read('tests/journey80_tests.cpp')
require('arm80' in j80 and 'JOURNEY80_CPU_PASS' in j80,'journey80 migrada a 238 presente')
require(plan['id']=='238','rounds/000238 declara id=238')

flags=['-std=c++17','-O2','-ffp-contract=off','-I'+str(S),'-I'+str(R/'src')]
zinc=os.environ.get('TRAVEL238_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('TRAVEL238_ZLIB_LIB')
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
 print('TRAVEL238_FOCUSED_PASS baseline='+BASELINE)
 sys.exit(0)
regressions=[('tests/travel229_tests.cpp','travel229','TRAVEL229_CPU_PASS'),
              ('tests/travel223_tests.cpp','travel223','TRAVEL223_CPU_PASS'),
              ('tests/travel221_tests.cpp','travel221','TRAVEL221_CPU_PASS')]
if MODE=='native':
 regressions+=[('tests/journey79_tests.cpp','journey79','JOURNEY79_CPU_PASS')]
for source,name,marker in regressions:
 out=S/name
 build=subprocess.run(['g++',*flags,str(R/source),'-o',str(out),*libs],capture_output=True,text=True,timeout=1800)
 (S/(name+'-build.log')).write_text(build.stdout+'\n'+build.stderr)
 assert build.returncode==0,build.stderr
 run([out],marker)
# journey80 se compila aparte (-O0, -I tests) y deja temporales en qa/: limpiarlos.
out=S/'journey80'
ef=['-std=c++17','-O0','-g0','-ffp-contract=off','-I'+str(S),'-I'+str(R/'src'),'-I'+str(R/'tests')]
if MODE in ('native','san','i686'):
 zinc2=os.environ.get('TRAVEL238_ZLIB_INCLUDE')
 if zinc2: ef+=['-I',zinc2]
 build=subprocess.run(['g++',*ef,str(R/'tests/journey80_tests.cpp'),'-o',str(out),*libs],capture_output=True,text=True,timeout=2400)
 (S/'journey80-build.log').write_text(build.stdout+'\n'+build.stderr)
 assert build.returncode==0,build.stderr
 import shutil
 p=subprocess.run([out],cwd=R,capture_output=True,text=True,timeout=2800)
 (S/'run-journey80.log').write_text(p.stdout);(S/'run-journey80-stderr.log').write_text(p.stderr)
 for leftover in (R/'qa').glob('journey80-temp-*'):
  shutil.rmtree(leftover,ignore_errors=True)
 print('journey80 exit='+str(p.returncode));print(p.stdout[-400:])
 assert p.returncode==0,'journey80 falló'
 assert 'JOURNEY80_CPU_PASS' in p.stdout,'JOURNEY80_CPU_PASS'
assert {n:sha(R/n) for n in inputs}==inputs,'entradas modificadas durante la ejecución'
print('TRAVEL238_'+MODE.upper()+'_PASS')
