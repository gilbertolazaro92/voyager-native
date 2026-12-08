#!/usr/bin/env python3
"""Own064 source backup and closure. Never replay earlier-round pack/close tools."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.64.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline64.json').items()if n.split('/')[0]!='bin' and(not(R/n).is_file()or sha(R/n)!=h)]
 assert set(changed)=={'src/state.hpp','src/frontend.hpp','src/main.cpp','src/catalog_console.hpp','src/combat.hpp','src/combat_art.hpp'},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure63.json')['status']=='CLOSED_SOURCE_INTEGRATION_ROUND'
def frozen():
 retained()
 for n,h in load('frozen64.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure64.json').exists()
 for n,token in [('focused64.log','FOCUSED_64_PASS=1'),('sanitizers64.log','PROBES64_SANITIZERS_PASS=1'),('regression64.log','PROBES64_ADJACENT_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build64.log','sanitizers-build64.log','regression-build64.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline64.json','change-audit64.json','integration64.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused64.log','build64.log','sanitizers64.log','sanitizers-build64.log','regression64.log','regression-build64.log','probes64-menu.png','probes64-sleeping.png','probes64-active.png'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen64.json',{str(p.relative_to(R)):sha(p)for p in paths if p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen64.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted64';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-probes64.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction64.log').write_text(p.stdout);(Q/'extraction-build64.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and 'FOCUSED_64_PASS=1'in p.stdout,(p.stdout[-2000:],p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU64_App64_build_run':'PASS','executables_included':False}
 write(Q/'source-package64.json',archive)
 cpu=next(x for x in(Q/'focused64.log').read_text().splitlines()if x.startswith('PROBES64_CPU_PASS'))
 app=next(x for x in(Q/'focused64.log').read_text().splitlines()if x.startswith('PROBES64_APP_PASS'))
 proof={'version':'0.64.0','status':'INTEGRATED_SOURCE_FOCUSED_QA_PASS','archive':archive,'audit':load('change-audit64.json'),'CPU':cpu,'App':app,'sanitizers':'CPU ASanUBSan PASS','adjacent':'meadow063/iolite062/selection061/origin060 CPU+App; PC controls; patrol App; console059 CPU+App; combat044 App PASS','extraction':'CPU/App64 rebuilt and run PASS, no warnings','not_run':'new executable package/fullgame32/hardware/global historical suite/combat044 oracle corpus/FPS','old_runtime_and_executable058':'UNCHANGED','cleanup':'only generated artifacts after separateGET4 size/MD5/parent/nottrashed; not remote content download','later_receipts':'qa/backup64.json and qa/closure64.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda064: sondas áridas de catálogo

## Implementado en Linux

- **Nueva partida → CATÁLOGO → planeta scorched/frozen elegido → IolitaON → SondaON.** Opción explícita independiente de la vigilancia de pradera, con teclado/ratón/mando. Aplicar preferencias no mueve la partida actual.
- Emplazamiento original de sonda y **reserva del puesto dentro del roster** (incluidas fortalezas, hasta40). Sin cambiar receta de terreno ni originales.
- Riesgo2 activas: IA/pulso/proyectiles/escudo normales; daño y muerte/botín por dueño, reactivaciónC sin duplicar el pago.
- Riesgo distinto de2: **dormidas permanentemente**, dibujo en reposo sin sombra flotante, sin IA/disparos/daño/colisión de balas/asistencia de mira/botín/reactivación.
- **Native29:** sitio o ausencia explícita y dormancia estática, continuidad de actores y botín. Se validan dueño/geología/geometría/roster antes del commit. Dormida no se confunde con muerta/pagada. Carga independiente de preferencias.
- Consola distingue activa/dormida/inactiva/ausencia guardada para el cuerpo actual, no sondeada para otros. Consulta pausada sin generar actores.
- Native24/25/26/27/28 exactos y **sin siembra retroactiva**.

## Verificación

- {cpu}
- {app}
- CPU ASan+UBSan y regresiones meadow/iolita/selección/origen/PC/patrullas/consola/combateApp **PASS**, stderr de compilación/ejecución vacío.
- **Ausencias:** ninguna natural entre370planetas probados; caso sintético de biomas no aptos prueba generación/codec/validación de ausencia. No se presenta como ausencia procedural natural ni como garantía para todas las semillas.
- ZIP CRC, igualdad de todos los miembros y **recompilación/ejecución CPU+App64 desde extracción PASS**.

## Entrega y límites

**Fuentes integradas; no nuevo ejecutable.** Binarios048 y último paquete jugable058 intactos; no contienen rondas059–064. Native29 no abre en ejecutables anteriores. Sigue Linux; no se inició Windows.

Sin viaje/multisuperficie/fieldLayout completo/vestigios/interiores. No prueba física/FPS/juego completo32/batería histórica global ni corpus oráculo044 podado; sí regresión App044 autocontenida. Las capturas aíslan actores móviles para ver la sonda.

Extraer en carpeta nueva; ejecutar `sh tools/check-probes64.sh` (C++17/SDL2/GL/zlib/Xvfb). CPU sólo: `make -j1 bin/probe-surface-tests && ./bin/probe-surface-tests`. Contrato: `reference/PROBE-SURFACE-064.md`. No requiere Node en runtime ni en QA enfocada.

## Integridad

Archivo: `{Z.name}`; {archive['bytes']}bytes; {archive['members']}miembros.
SHA256: `{archive['sha256']}`
MD5: `{archive['md5']}`

Respaldo ZIP/SHA/acta/verificación verificado mediante GET independiente de metadatos (tamaño/MD5/carpeta/no papelera), no descarga remota de contenido. Limpieza posterior sólo de generados propios/copialocalZIP; no partidas personales ni respaldos antiguos. Recibos/cierre finales posteriores alZIP: qa/backup64.json y qa/closure64.json.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE64_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure64.json').exists();frozen();backup=load('backup64.json')
 assert backup['status']=='REMOTE4_INDEPENDENT_GET_PASS'
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==['15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8']and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted64',Q/'probes64-sanitizers',Q/'before64']
 paths += [Q/n for n in ['probes64-menu.bmp','probes64-sleeping.bmp','probes64-active.bmp','meadow63-menu.bmp','meadow63-confirmed.bmp','meadow63-wheel.bmp','iolite62-menu.bmp','iolite62-surface.bmp','catalog-origin60-linked.bmp','catalog-origin60-menu.bmp','catalog-selection61-linked.bmp','catalog-selection61-menu.bmp','native-patrol-beam-045.bmp','native-patrol-inactive-045.bmp','native-patrol-warning-045.bmp','native-combat-warning-044.bmp','native-combat-fire-044.bmp','native-combat-inactive-044.bmp']]
 paths += [R/'bin'/n for n in ['probe-surface-tests','probe-surface-game-tests','meadow-surface-tests','meadow-surface-game-tests','catalog-console-tests','catalog-console-game-tests','iolite-tests','iolite-game-tests','catalog-origin-tests','catalog-origin-game-tests','catalog-selection-tests','catalog-selection-game-tests','pc-controls-game-tests','patrol-game-tests','combat-game-tests']if 'bin/'+n not in load('baseline64.json')]
 paths += [Q/n for n in ['app64-dev.log','app64-dev-build.log','cpu64.log','cpu-build64.log','run64.sh']]
 entries=[]
 for p in paths:
  if not p.exists():continue
  files=list(p.rglob('*'))if p.is_dir()else[p];entries.extend({'path':str(f.relative_to(R)),'bytes':f.stat().st_size,'sha256':sha(f)}for f in files if f.is_file())
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 Z.unlink();retained()
 write(Q/'pruned64.json',{'reason':'own064 generated artifacts, after independent verified backup4','removed':entries,'removed_zip':load('source-package64.json')})
 write(Q/'closure64.json',{'version':'0.64.0','status':'CLOSED_SOURCE_INTEGRATION_ROUND','archive':load('source-package64.json'),'backup':backup,'retained_runtime048_and_package058':'SHA256_PASS','QA':'focused64/sanitizers64/regression64/extraction64 PASS','not_run':'new executable package/fullgame32/hardware/global regression/combat oracle corpus','cleanup':'own064 generated artifacts + localZIP only; no remote or personal save deletion'})
 print('CLOSED_SOURCE64_PASS=1')
if __name__=='__main__':{'pack':pack,'close':close}[sys.argv[1]]()
