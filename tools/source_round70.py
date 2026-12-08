#!/usr/bin/env python3
"""Own070 source-only package/closure; never replay old tools or old Drive destinations."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.70.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline70.json').items()if n.split('/')[0]!='bin'and(not(R/n).is_file()or sha(R/n)!=h)]
 assert set(changed)=={'src/yard_workshop.hpp','Makefile','README.md','WORKSPACE.md','PLAN-1x1-1.6.11.md','package.json','package-lock.json','reference/active-version.json'},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure69.json')['status']=='CLOSED_SOURCE_PREPARATION_ROUND'
 assert load('drive-destination.json')['active_parent_id']=='1MDPHx-YWsFlTBZGQmvxAWVVHCX7COTdy'
def frozen():
 retained()
 for n,h in load('frozen70.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure70.json').exists()
 for n,token in [('focused70.log','FOCUSED_70_PASS=1'),('sanitizers70.log','SESSION70_SANITIZERS_CPU32_PASS=1'),('regression70.log','SESSION70_ADJACENT_CPU_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build70.log','sanitizers-build70.log','regression-build70.log','oracle70-errors.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and'__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline70.json','change-audit70.json','integration70.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused70.log','build70.log','sanitizers70.log','sanitizers-build70.log','regression70.log','regression-build70.log','oracle70.log','oracle70-errors.log','drive-destination.json','drive-retention-after67.json'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen70.json',{str(p.relative_to(R)):sha(p)for p in paths});paths.append(Q/'frozen70.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted70';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and'..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-session70.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction70.log').write_text(p.stdout);(Q/'extraction-build70.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and'FOCUSED_70_PASS=1'in p.stdout,(p.stdout[-2000:],p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU70_build_run':'PASS','executables_included':False};write(Q/'source-package70.json',archive)
 cpu=next(x for x in(Q/'focused70.log').read_text().splitlines()if x.startswith('SESSION70_CPU_PASS'))
 proof={'version':'0.70.0','status':'PREPARATORY_IN_MEMORY_YARD_SESSION_TOOL_QA_PASS_NO_APP_DISK','archive':archive,'audit':load('change-audit70.json'),'CPU':cpu,'App':'NO APP CHANGES OR QA CLAIMED; Appsrc066 and combat/codecs unchanged','sanitizers':'CPU ASanUBSan and CPUi686 PASS','adjacent':'supply069, yard068 and reactor067 CPU PASS','historical_catalog048':'NOT RUN, missing pruned systems corpus; no PASS or regeneration','extraction':'CPU70 rebuilt and run PASS, no warnings','not_run':'AppQA/new executable/fullgame32/hardware/global historical suite/FPS/fortress/arrival/disk save/ballistics','old_runtime_and_playable058':'UNCHANGED','Drive_destination':load('drive-destination.json')['active_parent_id'],'cleanup':'only own artifacts after independentGET4 size/MD5/parent/nottrashed; no remote content download','prior_round069':'closed, pending companion uploads completed, no ZIP replay','later_receipts':'qa/backup70.json and qa/closure70.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda070: continuidad transaccional del astillero

## Implementado en Linux

- ScrewUnit original1.6.11: capacidad variable, calor/bloqueo/retardo, fit real, lecturas e interrupción. No altera el combateApp histórico ni simula proyectiles/daño.
- Session posee visita, inventarios, cuenta/mejoras/filtros, reactor, prensa, almacén/registros y herramienta opcional. Cada mutación prepara copia y publica por swap.
- Checkpoints conjuntos C++ con linaje/época; restore revoca modales y entrada pero conserva estado vivo, pose y cooldowns. Reset repone el conjunto e invalida checkpoints antiguos.
- Una única entrega de recursos tras completar físicamente la salida release→hold. Después no se admite rollback/reset que permita una segunda entrega. Sin atajos desdeatlas ni inventario gratuito.
- Charger consume la petición pendiente de069 y aplica la capacidad alUnit real dentro de la misma transacción. Ampliarlo bloqueado conserva calor8 aun con capacidad10; no hace el falso roundtrip save/reconstructor que normalizaría a10.

**Sólo continuidad mecánica en memoria; NO guardado a disco, escenaApp ni nuevo jugable.** NoNative30, llegada/salto, asignaciónSDL, fortalezas ni reemplazo de superficies. Sigue pendiente enlazar todos los dueños con la expedición real y su codec transaccional completo.

## Verificación

- {cpu}
- Oráculo sin modificar field_combat.ScrewUnit1.6.11+util:8192construcciones,256trazas/76288ticks/1536fit y16casosfitSave. Comparación numérica exacta;12303eventos abstractos de disparo, no balística.
-64visitas económicas completas por puertas reales: herramienta presente/ausente, reactor cargado37 o sin instalar, serial al límite, favoritos/bodega/locker y registros remotos.2218replays y1280rechazos sin cambios. Una sola entrega y prohibición de resucitar recursos después.
-CPU64/ASanUBSan/CPUi686PASS; supply069+yard068+reactor067CPU PASS. Stderr final vacío. Nojuego completo32 ni suite histórica global.
-ZIPCRC/todos los miembros cotejados; compilación/ejecuciónCPU70 desde extracción limpiaPASS. Catálogo048 histórico no ejecutado por corpus podado; no se declaraPASS.
-Appsrc066, combate histórico, guardados24–29, binarios048 y jugable058 intactos. Único cambio de código previo: friendSession enWorkshopVisit069; sin cambiar comportamiento de069.

Reproducir: `sh tools/check-session70.sh`; `sh tools/check-session70-sanitizers.sh`; `sh tools/session-regression70.sh`. Contrato `reference/YARD-SESSION-070.md`. Fuentes de control **0.70.0**, sóloLinux.

## Integridad y respaldo

Archivo `{Z.name}`; {archive['bytes']}bytes; {archive['members']}miembros.

SHA256: `{archive['sha256']}`

MD5: `{archive['md5']}`

ZIP/SHA/acta/verificación en carpetaDrive vigente, cotejados mediante4GET independientes (tamaño/MD5/carpeta/no papelera), no descarga de contenido remoto. Limpieza posterior sólo de temporales propios yZIP local; no fuentes/partidas/paquetesjugables ni borradosDrive. Recibos posteriores qa/backup70.json y qa/closure70.json.069ya cerrada completando sus3acompañantes pendientes, sin repetirZIP.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE70_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure70.json').exists();frozen();backup=load('backup70.json');assert backup['status']=='REMOTE4_INDEPENDENT_GET_PASS'
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[load('drive-destination.json')['active_parent_id']]and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted70',Q/'session70-sanitizers',Q/'before70']
 paths += [R/'bin'/n for n in ['session70-tests','session70-tests-i686','reactor67-tests','supply69-tests','yard68-tests']if'bin/'+n not in load('baseline70.json')]
 paths += [Q/n for n in ['audit70.py','cpu70.log','cpu-build70.log','run70.sh']]
 paths += list((R/'tools').glob('__pycache__'));entries=[]
 for p in paths:
  if not p.exists():continue
  files=list(p.rglob('*'))if p.is_dir()else[p];entries.extend({'path':str(f.relative_to(R)),'bytes':f.stat().st_size,'sha256':sha(f)}for f in files if f.is_file())
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 Z.unlink();retained();write(Q/'pruned70.json',{'reason':'own070 generated artifacts after verified backup4','removed':entries,'removed_zip':load('source-package70.json')});write(Q/'closure70.json',{'version':'0.70.0','status':'CLOSED_SOURCE_PREPARATION_ROUND','archive':load('source-package70.json'),'backup':backup,'retained_runtime048_and_package058':'SHA256_PASS','QA':'focused70/sanitizers70/regression70/extraction70 PASS; historicalcatalog048 not run (pruned corpus), not claimed','not_run':'AppQA/new executable package/fullgame32/hardware/global regression/fortress/arrival/disk persistence/ballistics/live environment','cleanup':'own070 generated artifacts + localZIP only; no remote/personal save deletion'})
 print('CLOSED_SOURCE70_PASS=1')
if __name__=='__main__':{'pack':pack,'close':close}[sys.argv[1]]()
