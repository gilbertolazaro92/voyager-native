#!/usr/bin/env python3
"""Own060 packaging/closure only. No historic closure replay or remote deletion."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.60.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline60.json').items()if not(R/n).is_file()or sha(R/n)!=h]
 assert set(changed)=={'src/'+n for n in ['pc_guide.hpp','main.cpp','state.hpp','startup_state.hpp','frontend.hpp','catalog_console.hpp']},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure59.json')['status']=='CLOSED_SOURCE_INTEGRATION_ROUND'
def frozen():
 retained()
 for n,h in load('frozen60.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure60.json').exists()
 for n,token in [('focused60.log','FOCUSED_60_PASS=1'),('sanitizers60.log','ORIGIN60_SANITIZERS_PASS=1'),('regression60.log','ORIGIN60_ADJACENT_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build60.log','sanitizers-build60.log','regression-build60.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline60.json','change-audit60.json','integration60.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused60.log','build60.log','sanitizers60.log','sanitizers-build60.log','regression60.log','regression-build60.log','catalog-origin60-menu.png','catalog-origin60-linked.png'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen60.json',{str(p.relative_to(R)):sha(p)for p in paths if p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen60.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted60';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-origin60.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction60.log').write_text(p.stdout);(Q/'extraction-build60.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and 'FOCUSED_60_PASS=1'in p.stdout,(p.stdout,p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU64_App64_build_run':'PASS','executables_included':False}
 write(Q/'source-package60.json',archive)
 proof={'version':'0.60.0','status':'INTEGRATED_SOURCE_FOCUSED_QA_PASS','archive':archive,'audit':load('change-audit60.json'),'CPU':'ORIGIN60_CPU_PASS seeds512/checks14954/types3/widths8','App':'ORIGIN60_APP_PASS checks102/frames15/GL0/PC_MOUSE_PAD/NATIVE24_PRESERVED/NATIVE25_EXACT/NO_TRAVEL','sanitizers':'CPU ASanUBSan PASS','adjacent':'console5326869CPU+65App/7frames;PC127/6frames;groundaccess1243checks/64snapshots;GL0','extraction':'CPU/App64 rebuilt/run PASS no warnings','not_run':'new executable, fullgame32, physical hardware, global historical regression','old_runtime_and_executable058':'UNCHANGED','cleanup':'only own generated temporaries after separateGET4 size/MD5/parent/nottrashed comparison; metadata not remote content download','later_receipts':'qa/closure60.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda060: origen real del catálogo

## Implementado en la partida

- **Nueva partida: origen LOCAL / CATÁLOGO**, con teclado, ratón y mando. Aplicar la preferencia no cambia la sesión activa.
- CATÁLOGO instala el planeta inicial real de SOL: semilla de terreno, tipo, anchura base y nombre del catálogo048. Ignora expresamente tipo/horizonte locales.
- HUD con ID/nombre y consola M/Y/ratón vinculada al sistema correcto: selección inicial y marca **AQUÍ/HERE**. Sigue siendo consulta sin viaje.
- **Native25** conserva procedencia explícita y valida su correspondencia con la identidad procedural, sin reinterpretarla desde ajustes. Guardado manual, recarga, intercambio e importación/exportación nativos comprobados.
- Las partidas locales siguen en **native24**, sin adopción ni cambio de terreno. Carga inválida no sustituye la sesión. Inicio peligro0 sin patrullas locales inferidas por tipo.

## Validación

- CPU: **512semillas /14.954 comprobaciones PASS**, tres tipos y ocho anchuras; ASan/UBSan PASS.
- App real64 SDL/OpenGL1.4: **102checks /15frames /0erroresGL**. Menú PC,13semillas con extremos uint32, excavación/inventario, save25 exacto,24pasos mixtos30/60Hz reproducibles,90pasos de consola sin mutación, corrupción con checksum recalculado, carga24 exacta, manual/intercambio/import/export.
- Regresión: consola previa5.326.869checksCPU +65App/7frames; controlesPC127checks/6frames; acceso/guardado1243checks/64instantáneas. Builds finales sin warnings.
- ZIP CRC y todos los miembros idénticos; **recompilación y prueba CPU/App64 desde extracción PASS**.

## Alcance y compatibilidad

**Respaldo de fuentes integradas, no paquete ejecutable nuevo.** No incluye binarios ni partidas. El paquete058/base048 y ambos binarios048 permanecen intactos; estas implementaciones aún no aparecen en aquel ejecutable.

Native25 requiere código060 o posterior; ejecutables antiguos no lo leen. LOCAL mantiene native24. No se han transformado partidas existentes.

Un único planeta inicial de SOL, catálogo crudo sin ampliación automática. Sin viajes, vuelo, estado de galaxia activa, adopción local, fieldLayout completo050, vestigios o interiores visitables. Se mantiene la simulación de superficie ya integrada; el panel es esquema de consulta, no renderer1×1 final. No prueba física/i686/global ni nuevas métricasFPS/RAM. La validación de0.46 del usuario no se extrapola.

## Recuperación

`{Z.name}` — {Z.stat().st_size}bytes.

SHA256: `{sha(Z)}`.

Extraer en carpeta nueva y ejecutar `sh tools/check-origin60.sh` con C++17/SDL2/GL/zlib/Xvfb; CPU solo `make -j1 bin/catalog-origin-tests; ./bin/catalog-origin-tests`. Compilación propia del juego: `make -j1 all` o `make -j1 ARCH=i686 all` con dependencias apropiadas. Sin JS en runtime.

Incluye originales/activos/fuentes/tests/contrato `reference/CATALOG-ORIGIN-060.md`, diff y capturas reales. Corpus históricos podados permanecen en respaldos anteriores. Cuatro archivos de entrega se cotejan por GET remoto independiente de metadatos antes de retirar sólo temporales propios. Recibos y cierre posteriores alZIP: qa/backup60.json y qa/closure60.json.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE60_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure60.json').exists();frozen();backup=load('backup60.json')
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==['15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8']and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted60',Q/'origin60-sanitizers',Q/'before60',Q/'catalog-origin60-menu.bmp',Q/'catalog-origin60-linked.bmp']
 paths += [R/'bin'/n for n in ['catalog-origin-tests','catalog-origin-game-tests','catalog-console-tests','catalog-console-game-tests','pc-controls-game-tests','ship-access-save-tests']]
 removed=[]
 for p in paths:
  if not p.exists():continue
  removed.append({'path':str(p.relative_to(R)),'bytes':sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen();write(Q/'closure60.json',{'version':'0.60.0','status':'CLOSED_SOURCE_INTEGRATION_ROUND','archive':load('source-package60.json'),'backup':backup,'integration':'explicit real catalogue start in App + linked console + native25 provenance; local24 unchanged; no travel','QA':'CPU/ASanUBSan/App64 SDLGL/adjacent/extraction PASS','cleanup':removed,'corpora_pruned':0,'old_runtime_and_executable058':'UNCHANGED'})
 Z.unlink();print('CLOSED_SOURCE60_PASS=1',flush=True)
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','close'}
 {'pack':pack,'close':close}[sys.argv[1]]()
