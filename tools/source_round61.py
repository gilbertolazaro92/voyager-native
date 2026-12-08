#!/usr/bin/env python3
"""Own061 packaging/closure only. No historic closure replay or remote deletion."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.61.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline61.json').items()if not(R/n).is_file()or sha(R/n)!=h]
 assert set(changed)=={'src/'+n for n in ['catalog_origin.hpp','main.cpp','state.hpp','frontend.hpp','combat.hpp']},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure60.json')['status']=='CLOSED_SOURCE_INTEGRATION_ROUND'
def frozen():
 retained()
 for n,h in load('frozen61.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure61.json').exists()
 for n,token in [('focused61.log','FOCUSED_61_PASS=1'),('sanitizers61.log','SELECTION61_SANITIZERS_PASS=1'),('regression61.log','SELECTION61_ADJACENT_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build61.log','sanitizers-build61.log','regression-build61.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline61.json','change-audit61.json','integration61.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused61.log','build61.log','sanitizers61.log','sanitizers-build61.log','regression61.log','regression-build61.log','catalog-selection61-menu.png','catalog-selection61-linked.png'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen61.json',{str(p.relative_to(R)):sha(p)for p in paths if p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen61.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted61';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-selection61.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction61.log').write_text(p.stdout);(Q/'extraction-build61.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and 'FOCUSED_61_PASS=1'in p.stdout,(p.stdout,p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU64_App64_build_run':'PASS','executables_included':False}
 write(Q/'source-package61.json',archive)
 proof={'version':'0.61.0','status':'INTEGRATED_SOURCE_FOCUSED_QA_PASS','archive':archive,'audit':load('change-audit61.json'),'CPU':'SELECTION61_CPU_PASS seeds128/bodies1209/checks24571/robots8209/moons570/forts191/risks3/types4','App':'SELECTION61_APP_PASS checks246/frames30/bodies28/GL0/PC_MOUSE_PAD/NATIVE24_25_EXACT/NATIVE26_EXACT/NO_TRAVEL','sanitizers':'CPU ASanUBSan PASS','adjacent':'origin060 CPU14954/App102frames15;PC127frames6;patrolApp36frames3;GL0','extraction':'CPU/App64 rebuilt/run PASS no warnings','not_run':'new executable, fullgame32, physical hardware, global historical regression','old_runtime_and_executable058':'UNCHANGED','cleanup':'only own generated temporaries after separateGET4 size/MD5/parent/nottrashed comparison; metadata not remote content download','later_receipts':'qa/closure61.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda061: elección de cuerpo y patrullas de catálogo

## Integrado en partida

- **Nueva partida → CATÁLOGO → Cuerpo**: planetas y lunas del sistema SOL, con teclado/ratón/mando. Nombre, ID, tipo, anchura y riesgo reales. Inicio recomendado restablecible; semilla nueva descarta destino; aplicar ajustes no cambia la sesión activa.
- App usa el **makeSurface048 existente** para el cuerpo elegido. HUD/consola AQUÍ señalan su identidad real y el sistema correcto.
- **Patrullas de superficie por riesgo y cuotas de fortaleza050**, realmente simuladas y dibujadas, con estado/botín por dueño guardados. Hasta40robots; capacidad acotada26, sin ampliar los límites legacy8/32.
- **Native26** para selección explícita; guardado manual/intercambio/import/export y carga de identidad independiente de ajustes. Inicio recomendado25 y local24 siguen recargando exactos, sin adopción retroactiva.

## Pruebas PASS

- CPU128semillas: **1209cuerpos /24571checks**,570lunas,191fortalezas y8209robots generados en total; tres riesgos y cuatro tipos. Codec/ownership/límites comprobados; **ASan/UBSan PASS**.
- App real64 SDL/OpenGL1.4: **246checks /30frames /28cuerpos /GL0**. Menú PC y consola, patrullas/botín superior al límite anterior,24pasos30/60Hz reproducibles por cuerpo, excavación/inventario y recarga26 exactos, corrupción rechazada sin cambiar sesión, banco/manual/import/export,24/25 exactos.
- Regresión: origen060 CPU14954checks yApp102checks/15frames; controlesPC127checks/6frames; patrullas legacy36checks/3frames; GL0. Builds finales sin warnings.
- ZIP CRC y todos los miembros idénticos; **recompilación y prueba CPU/App64 desde extracción PASS**.

## Límites claros

**Fuentes integradas, no paquete ejecutable nuevo.** Paquete058/base048 y ambos binarios048 preservados; no contienen las implementaciones060/061. Native26 requiere código061 o posterior, no abre en ejecutables anteriores.

Elección de inicio, **no viaje**: sin vuelo, multisave de destinos, interiores visitables o servicios. Fortaleza catalogada no implica edificio/cofre/guardias de salas. No fieldLayout completo: sin puesto de sonda/dormido, Selene, iolita original, watch especial o vestigios; conserva la simulación de superficie ya integrada. Cuotas de roster originales sobre reserva/acceso nativos, no se afirma igualdad integral con llegada original. Sin horizontes automáticos; panel esquemático, no renderer1×1 final.

No prueba física, juego completo32, batería histórica global ni medicionesFPS/RAM; la validación0.46 del usuario no se extrapola. SóloPC; sin táctil/JSruntime/shaders/FBO/multijugador.

## Recuperación

`{Z.name}` — {Z.stat().st_size}bytes.

SHA256: `{sha(Z)}`.

Extraer en carpeta nueva; `sh tools/check-selection61.sh` (C++17/SDL2/GL/zlib/Xvfb). CPU sólo `make -j1 bin/catalog-selection-tests; ./bin/catalog-selection-tests`. Juego propio `make -j1 all` o `make -j1 ARCH=i686 all` con dependencias adecuadas. Incluye fuentes/activos/originales/tests/diff/capturas y contrato `reference/CATALOG-SELECTION-061.md`; no ejecutables/partidas ni corpus históricos podados.

Respaldo060 previamente pendiente ya completado y cerrado. Respaldo061: ZIP/SHA/acta/verificación cotejados por GET independiente de metadatos antes de retirar sólo temporales propios; no descarga de contenido remoto. Recibos/cierre posteriores alZIP en qa/backup61.json y qa/closure61.json.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE61_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure61.json').exists();frozen();backup=load('backup61.json')
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==['15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8']and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted61',Q/'selection61-sanitizers',Q/'before61',Q/'catalog-selection61-menu.bmp',Q/'catalog-selection61-linked.bmp']
 paths += [R/'bin'/n for n in ['catalog-origin-tests','catalog-origin-game-tests','catalog-selection-tests','catalog-selection-game-tests','pc-controls-game-tests','patrol-game-tests']]
 removed=[]
 for p in paths:
  if not p.exists():continue
  removed.append({'path':str(p.relative_to(R)),'bytes':sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen();write(Q/'closure61.json',{'version':'0.61.0','status':'CLOSED_SOURCE_INTEGRATION_ROUND','archive':load('source-package61.json'),'backup':backup,'integration':'App natural-body selection + field catalogue-risk/fort roster + native26; local24/recommended25 preserved; no travel','QA':'CPU/ASanUBSan/App64 SDLGL/adjacent/extraction PASS','cleanup':removed,'corpora_pruned':0,'old_runtime_and_executable058':'UNCHANGED'})
 Z.unlink();print('CLOSED_SOURCE61_PASS=1',flush=True)
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','close'}
 {'pack':pack,'close':close}[sys.argv[1]]()
