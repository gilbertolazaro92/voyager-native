#!/usr/bin/env python3
"""218 Fase1/§4.3+§6.1. Oráculo por comparación byte a byte contra el kernel0.217.0.

Modos: focused (baseline+conjunto de cambios+oráculo) o native (compila y ejecuta
tests/flight218_tests.cpp; añade 'bench' al ejecutable si se pasa --bench).

Baseline: HEAD del snapshot 0.216.0 (60c7f0f...). No está atado a etiquetas
pre-cierre; puede reejecutarse. No toca cierres históricos ni recompila el juego.
Sin dependencias gráficas: el oráculo es CPU pura. SDL/GL no se ejecutan aquí.

Variables de entorno para entornos sin zlib de desarrollo:
  SUIT218_ZLIB_INCLUDE  directorio extra para -I (cabeceras zlib)
  SUIT218_ZLIB_LIB      ruta explícita de la biblioteca zlib (en vez de -lz)
"""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
R=Path(__file__).resolve().parents[1]
BASELINE='0c21bdeeb05b723374f615a95a2f97446b63025d'
MODE=sys.argv[1] if len(sys.argv)>1 else 'native'
BENCH='--bench' in sys.argv
assert MODE in ('focused','native','i686','san'),MODE
if os.environ.get('SUIT218_SCRATCH'):
 S=Path(os.environ['SUIT218_SCRATCH']).resolve()
 S.mkdir(parents=True,exist_ok=True)
else:
 import tempfile
 S=Path(tempfile.mkdtemp(prefix='suit218-'))
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000218-flight-art-keys.json').read_text())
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
# Oráculos independientes de HEAD: siempre desde la baseline pre-ronda (estables para reejecuciones).
jobs=[('src/ship_flight_art.hpp','namespace vy::ship::flight_art {','namespace vy::ship { namespace reference218flight_art {','reference218flight_art','reference218-flight.hpp'),
      ('src/journey_visual.hpp','namespace vy::expedition {','namespace vy::expedition { namespace reference218expedition {','reference218expedition','reference218-visual.hpp')]
prov_refs={}
S.mkdir(parents=True,exist_ok=True)
for srcpath,needle,repl,close,outname in jobs:
    src=subprocess.check_output(['git','show',f'{BASELINE}:{srcpath}'],cwd=R)
    text=src.decode();assert text.count(needle)==1,(srcpath,text.count(needle))
    transformed=(text.replace(needle,repl,1)+'\n} // namespace '+close+'\n').encode()
    (S/outname).write_bytes(transformed)
    committed=R/'qa-external/qa218/oracles'/outname
    assert committed.exists(),f'falta la copia confirmada del oráculo {outname}'
    assert committed.read_bytes()==transformed,f'la copia del oráculo {outname} no coincide con la baseline+transformación'
    prov_refs[srcpath.split('/')[-1]]={'original_sha256':hashlib.sha256(src).hexdigest(),'transformed_sha256':sha(S/outname)}
provenance={'baseline':BASELINE,'transform':'First namespace declaration renamed; bodies literal; no expected results from optimized code.','reference_headers':prov_refs}
(S/'oracle-provenance.json').write_text(json.dumps(provenance,indent=2)+'\n')
inputs={str(p.relative_to(R)):sha(p) for d in ('src','tests','tools','assets','reference','qa-external/qa218') for p in (R/d).rglob('*') if p.is_file()}
t=time.monotonic()
flags=['-std=c++17','-O2','-ffp-contract=off','-I'+str(S),'-I'+str(R/'src')]
zinc=os.environ.get('SUIT218_ZLIB_INCLUDE')
if zinc: flags+=['-I',zinc]
if MODE=='native':flags[1]='-O2'
elif MODE=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
elif MODE=='san':flags[1]='-O1';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie']
zliblib=os.environ.get('SUIT218_ZLIB_LIB')
libs=[zliblib] if zliblib else ['-lz']
marker='SUIT218_CPU_PASS'
def run(args):
 p=subprocess.run(list(map(str,args)),cwd=R,capture_output=True,text=True,timeout=2800)
 (S/'run.log').write_text(p.stdout);(S/'run-stderr.log').write_text(p.stderr)
 print('exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)))
 print(p.stdout[-2500:]);print(p.stderr[-1500:],file=sys.stderr)
 assert p.returncode==0,'build/run falló'
 return p
if MODE=='focused':
 print('SUIT218_FOCUSED_PASS baseline='+BASELINE+' oracle_sha256='+hashlib.sha256(b''.join((S/j[4]).read_bytes() for j in jobs)).hexdigest())
 sys.exit(0)
out=S/'flight218'
build=subprocess.run(['g++',*flags,str(R/'tests/flight218_tests.cpp'),'-o',str(out),*libs],capture_output=True,text=True,timeout=1800)
(S/'build.log').write_text(build.stdout+'\n'+build.stderr)
assert build.returncode==0,build.stderr
p=run([out,*(['bench'] if BENCH else [])])
assert marker in p.stdout,marker
assert {n:sha(R/n) for n in inputs}==inputs,'entradas modificadas durante la ejecución'
print('SUIT218_'+MODE.upper()+'_PASS')
