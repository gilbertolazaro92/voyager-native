#!/usr/bin/env python3
"""Own067 source backup and closure. Never replay earlier-round pack/close tools."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.67.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline67.json').items()if n.split('/')[0]!='bin' and(not(R/n).is_file()or sha(R/n)!=h)]
 assert set(changed)=={'Makefile','README.md','WORKSPACE.md','PLAN-1x1-1.6.11.md','package.json','package-lock.json','reference/active-version.json'},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure66.json')['status']=='CLOSED_SOURCE_INTEGRATION_ROUND'
def frozen():
 retained()
 for n,h in load('frozen67.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure67.json').exists()
 for n,token in [('focused67.log','FOCUSED_67_PASS=1'),('sanitizers67.log','REACTOR67_SANITIZERS_CPU32_PASS=1'),('regression67.log','REACTOR67_ADJACENT_CPU_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build67.log','sanitizers-build67.log','regression-build67.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline67.json','change-audit67.json','integration67.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused67.log','build67.log','sanitizers67.log','sanitizers-build67.log','regression67.log','regression-build67.log','oracle67.log','oracle67-errors.log'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen67.json',{str(p.relative_to(R)):sha(p)for p in paths if p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen67.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted67';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-reactor67.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction67.log').write_text(p.stdout);(Q/'extraction-build67.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and 'FOCUSED_67_PASS=1'in p.stdout,(p.stdout[-2000:],p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU67_build_run':'PASS','executables_included':False}
 write(Q/'source-package67.json',archive)
 cpu=next(x for x in(Q/'focused67.log').read_text().splitlines()if x.startswith('REACTOR67_CPU_PASS'))
 proof={'version':'0.67.0','status':'PREPARATORY_MECHANICAL_CORE_QA_PASS_NO_APP_BINDING','archive':archive,'audit':load('change-audit67.json'),'CPU':cpu,'App':'NO APP CHANGES OR QA CLAIMED; prior source App0.66 unchanged','sanitizers':'CPU ASanUBSan and CPUi686 PASS','adjacent':'stellar066 and mining065 CPU PASS','extraction':'CPU67 rebuilt and run PASS, no warnings','not_run':'AppQA/new executable package/fullgame32/hardware/global historical suite/FPS/engageDrive/arrival/save','old_runtime_and_executable058':'UNCHANGED','cleanup':'only own generated artifacts after separateGET4 size/MD5/parent/nottrashed; not remote content download','later_receipts':'qa/backup67.json and qa/closure67.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda067: núcleo mecánico RI-01

## Implementado y preparado en Linux

- Propiedad de piezas en mochila/bodega/almacenes personales locales y remotos, orden de registros y protección contra fotos viejas del cuerpo actual.
- Cotización y compra de pieza por30iolitas no favoritas+20CR, con guardas del taller originalM-01/coreCradle. Instalación seleccionada en cabina estable, inicialmente vacía.
- Recarga mediante termoxitaEVA no favorita, capacidad100 y5segmentos20. Cesta ordenada por pila pequeña y empate estable; cambios transaccionales sobre copia, sin alterar bodega/favoritas.
- Reserva y cotización de saltos20/40/60 con prioridades de bloqueo originales. Cotizar no cobra ni viaja.

**Es un núcleo mecánico preparado, NO activado enApp ni guardado.** No hay nuevo taller visitable, tarjetaSistemas, instalación jugable, viaje/llegada ni formatoNative30. Necesita integración posterior con dueños/visita reales y persistencia antes de conectar botones. Sin compra ficticia desde catálogo consultivo.

## Pruebas reales

- {cpu}
- ASan+UBSan y CPUi686 completa: PASS. No juego completo32.
- Atlas066CPU y minería065CPU: PASS. Stderr de todas las baterías finales vacío.
- Corpus31748filas obtenido de funciones originales1.6.11, incluidas8192transacciones y16384ofertas de salto, todos los motivos y estados de salida completos. Imports de dependencias no usadas de llegada/generación/equipo son stubs denegados, no sustitutos que simulan paridad.
- ZIP: CRC y cada miembro cotejado; recompilación y ejecuciónCPU64 desde extracción limpia: PASS.
- FuentesApp, codecs24–29, inventario y generación preexistentes byteidénticos a066. NoAppQA nueva ni capturas heredadas presentadas como nuevas.

Reproducir: `sh tools/check-reactor67.sh`, `sh tools/check-reactor67-sanitizers.sh`, `sh tools/reactor-regression67.sh`. Contrato y límites: `reference/REACTOR-CORE-067.md`.

## Versiones y límites

Fuentes de control **0.67.0**, guía1.6.11; fuenteApp0.66 sin cambios. Binarios048 y último paquete jugable058 preservados. **No nueva entrega ejecutable**. SóloLinux.

No motor de salto/llegada, reactor persistente, fleet/multijugador, QA física/FPS/batería histórica global oApp nueva. Atomicidad comprobada en memoria, no escritura a disco. No declarar equivalencia del juego completo.

## Respaldo e integridad

Archivo `{Z.name}`; {archive['bytes']}bytes; {archive['members']}miembros.

SHA256: `{archive['sha256']}`

MD5: `{archive['md5']}`

RespaldoZIP/SHA/acta/verificación con cuatroGET independientes cotejados por tamaño,MD5,carpeta/no papelera; no descarga de contenido remoto. Limpieza posterior de compilados/extracción/copiaZIP propios, sin fuentes, partidas, paquetesjugables ni respaldos anteriores. Recibos posteriores alZIP: qa/backup67.json y qa/closure67.json.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE67_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure67.json').exists();frozen();backup=load('backup67.json')
 assert backup['status']=='REMOTE4_INDEPENDENT_GET_PASS'
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==['15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8']and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted67',Q/'reactor67-sanitizers',Q/'before67']
 # No render artifacts created by067.
 paths += [R/'bin'/n for n in ['reactor67-tests','reactor67-tests-i686','stellar66-tests','mining65-tests']if 'bin/'+n not in load('baseline67.json')]
 paths += [Q/n for n in ['audit67.py','cpu67.log','cpu-build67.log','run67.sh']]
 paths += list((R/'tools').glob('__pycache__'))
 entries=[]
 for p in paths:
  if not p.exists():continue
  files=list(p.rglob('*'))if p.is_dir()else[p];entries.extend({'path':str(f.relative_to(R)),'bytes':f.stat().st_size,'sha256':sha(f)}for f in files if f.is_file())
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 Z.unlink();retained()
 write(Q/'pruned67.json',{'reason':'own067 generated artifacts, after independent verified backup4','removed':entries,'removed_zip':load('source-package67.json')})
 write(Q/'closure67.json',{'version':'0.67.0','status':'CLOSED_SOURCE_PREPARATION_ROUND','archive':load('source-package67.json'),'backup':backup,'retained_runtime048_and_package058':'SHA256_PASS','QA':'focused67/sanitizers67/regression67/extraction67 PASS','not_run':'AppQA/new executable package/fullgame32/hardware/global regression/arrival/persistence','cleanup':'own067 generated artifacts + localZIP only; no remote or personal save deletion'})
 print('CLOSED_SOURCE67_PASS=1')
if __name__=='__main__':{'pack':pack,'close':close}[sys.argv[1]]()
