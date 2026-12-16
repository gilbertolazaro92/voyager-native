#!/usr/bin/env python3
"""217 Fase1/§4.2. Oráculo por comparación byte a byte contra el kernel215/216.

Modos: focused (baseline+conjunto de cambios+oráculo) o native (compila y ejecuta
tests/suit217_tests.cpp; añade 'bench' al ejecutable si se pasa --bench).

Baseline: HEAD del snapshot 0.216.0 (60c7f0f...). No está atado a etiquetas
pre-cierre; puede reejecutarse. No toca cierres históricos ni recompila el juego.
Sin dependencias gráficas: el oráculo es CPU pura. SDL/GL no se ejecutan aquí.

Variables de entorno para entornos sin zlib de desarrollo:
  SUIT217_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  SUIT217_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
"""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
BASELINE='60c7f0f7581925ec66f6def5c29a0ac814bff103'
MODE=sys.argv[1] if len(sys.argv)>1 else 'native'
BENCH='--bench' in sys.argv
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('SUIT217_SCRATCH'):
 S=Path(os.environ['SUIT217_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='suit217-'))
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000217-eva-tint-window.json').read_text())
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
# Oráculo independiente de HEAD: siempre desde la baseline pre-ronda (estable para reejecuciones).
src=subprocess.check_output(['git','show',f'{BASELINE}:src/journey_suit_art.hpp'],cwd=R)
text=src.decode()
needle='namespace vy::expedition'
assert text.count(needle)>=1
transformed=text.replace(needle,'namespace vy::reference217expedition',1).encode()
oracle=S/'reference217-suit.hpp';oracle.write_bytes(transformed)
committed=R/'qa-external/qa217/oracles/reference217-suit.hpp'
assert committed.exists(),'falta la copia confirmada del oráculo'
assert committed.read_bytes()==transformed,'la copia del oráculo en el árbol no coincide con HEAD+transformación'
provenance={'baseline':BASELINE,'source_file':'src/journey_suit_art.hpp','original_sha256':hashlib.sha256(src).hexdigest(),'transformed_sha256':sha(oracle),'transform':'Replace first "namespace vy::expedition" with "namespace vy::reference217expedition". Bodies literal. No expected results from the optimized window.','reference_headers':{'journey_suit_art.hpp':{'original_sha256':hashlib.sha256(src).hexdigest(),'transformed_sha256':sha(oracle)}}}
(S/'oracle-provenance.json').write_text(json.dumps(provenance,indent=2)+'\n')
inputs={str(p.relative_to(R)):sha(p) for d in ('src','tests','tools','assets','reference','qa-external/qa217') for p in (R/d).rglob('*') if p.is_file()}
t=time.monotonic()
flags=['-std=c++17','-O2','-ffp-contract=off','-I'+str(S),'-I'+str(R/'src')]
zinc=os.environ.get('SUIT217_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('SUIT217_ZLIB_LIB')
libs=[zliblib] if zliblib else ['-lz']
marker='SUIT217_CPU_PASS'
def run(args):
 p=subprocess.run(list(map(str,args)),cwd=R,capture_output=True,text=True,timeout=2800)
 (S/'run.log').write_text(p.stdout);(S/'run-stderr.log').write_text(p.stderr)
 print('exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)))
 print(p.stdout[-2500:]);print(p.stderr[-1500:],file=sys.stderr)
 assert p.returncode==0,'build/run falló'
 return p
if MODE=='focused':
 print('SUIT217_FOCUSED_PASS baseline='+BASELINE+' oracle_sha256='+sha(oracle))
 sys.exit(0)
out=S/'suit217'
build=subprocess.run(['g++',*flags,str(R/'tests/suit217_tests.cpp'),'-o',str(out),*libs],capture_output=True,text=True,timeout=1800)
(S/'build.log').write_text(build.stdout+'\n'+build.stderr)
assert build.returncode==0,build.stderr
p=run([out,*(['bench'] if BENCH else [])])
assert marker in p.stdout,marker
assert {n:sha(R/n) for n in inputs}==inputs,'entradas modificadas durante la ejecución'
print('SUIT217_'+MODE.upper()+'_PASS')
