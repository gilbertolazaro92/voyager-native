#!/usr/bin/env python3
"""Own068 source-only package/closure; never replay old tools or old Drive destinations."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.68.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline68.json').items()if n.split('/')[0]!='bin'and(not(R/n).is_file()or sha(R/n)!=h)]
 assert set(changed)=={'Makefile','README.md','WORKSPACE.md','PLAN-1x1-1.6.11.md','package.json','package-lock.json','reference/active-version.json'},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure67.json')['status']=='CLOSED_SOURCE_PREPARATION_ROUND'
 assert load('drive-destination.json')['active_parent_id']=='1MDPHx-YWsFlTBZGQmvxAWVVHCX7COTdy'
def frozen():
 retained()
 for n,h in load('frozen68.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure68.json').exists()
 for n,token in [('focused68.log','FOCUSED_68_PASS=1'),('sanitizers68.log','YARD68_SANITIZERS_CPU32_PASS=1'),('regression68.log','YARD68_ADJACENT_CPU_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build68.log','sanitizers-build68.log','regression-build68.log','oracle68-errors.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and'__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline68.json','change-audit68.json','integration68.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused68.log','build68.log','sanitizers68.log','sanitizers-build68.log','regression68.log','regression-build68.log','regression68-initial-blocked.log','oracle68.log','oracle68-errors.log','drive-destination.json','drive-retention-after67.json'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen68.json',{str(p.relative_to(R)):sha(p)for p in paths});paths.append(Q/'frozen68.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted68';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and'..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-yard68.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction68.log').write_text(p.stdout);(Q/'extraction-build68.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and'FOCUSED_68_PASS=1'in p.stdout,(p.stdout[-2000:],p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU68_build_run':'PASS','executables_included':False};write(Q/'source-package68.json',archive)
 cpu=next(x for x in(Q/'focused68.log').read_text().splitlines()if x.startswith('YARD68_CPU_PASS'))
 proof={'version':'0.68.0','status':'PREPARATORY_ORDINARY_YARD_MODEL_QA_PASS_NO_APP_BINDING','archive':archive,'audit':load('change-audit68.json'),'CPU':cpu,'App':'NO APP CHANGES OR QA CLAIMED; prior Appsrc0.66 unchanged','sanitizers':'CPU ASanUBSan and CPUi686 PASS','adjacent':'reactor067 and stellar066 CPU PASS','blocked_initial_target':'Historical catalog048 CPU missing pruned systems corpus; not PASS. Excluded from final regression and128 complete original1.6.11 station plans added to own068 oracle instead; see regression68-initial-blocked.log. No old corpus regenerated.','extraction':'CPU68 rebuilt and run PASS, no warnings','not_run':'AppQA/new executable package/fullgame32/hardware/global historical suite/FPS/fortress/arrival/disk save','old_runtime_and_playable058':'UNCHANGED','Drive_destination':load('drive-destination.json')['active_parent_id'],'cleanup':'only own generated artifacts after independentGET4 size/MD5/parent/nottrashed; not downloaded remote content','later_receipts':'qa/backup68.json and qa/closure68.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda068: visita mecánica al astillero

## Implementado en Linux

- Siete etapas originales de captura/atraque/desembarco, cubierta, embarque y salida, con tiempos e interpolación nave/EVA originales.
- Movimiento por salas, puertas con llegada y cooldown, proximidad a nave/fixtures, cinco señales de servicio y estadísticas del traje. Snapshot/restore de visita original, **no codec nativo ni guardado a disco**.
- CompraRI-01 enlazada al recorrido real del modelo hastaM-01/coreCradle y apertura explícita del mostrador. Cotización pura,30iolitas no favoritas+20CR, pieza sin instalar, bodega/favoritas preservadas; cerrar revoca y compra doble bloqueada.

**Preparación mecánica CPU, NO escenaApp ni nueva entrega jugable.** Aún faltan llegada orbital, escena/controlesSDL y persistencia completa antes de activarla en la partida. El atlas sigue sólo consultivo. Sin fortalezas, otros servicios funcionales, Native30 o viaje.

## Verificación real

- {cpu}
- Corpus original1.6.11:12448casos, incluidos128planos completos y84186ticks. Comparación estructural de estados/eventos y64recorridos nativos con compra y regreso. Límites/roles de stubs explícitos en el contrato.
- CPUASan+UBSan y CPUi686 completas: PASS. No juego completo32.
- Reactor067CPU y atlas066CPU: PASS. Catálogo048 histórico no se repitió por corpus podado: fallo inicial registrado, no se fingePASS ni se regenera con otra versión.
- Stderr final vacío. ZIPCRC/todos los miembros cotejados y recompilación/ejecuciónCPU64 desde extracción limpia: PASS.
- Todos lossrc preexistentes, recetas24–29, inventario y generación siguen byteidénticos. NoAppQA nueva ni capturas heredadas presentadas como nuevas.

Reproducir: `sh tools/check-yard68.sh`; `sh tools/check-yard68-sanitizers.sh`; `sh tools/yard-regression68.sh`. Contrato `reference/YARD-VISIT-068.md`.

Fuentes de control **0.68.0**, Appsrc0.66 sin cambios, binarios048/últimojugable058 preservados. SóloLinux; noFPS/hardware/batería global/render/interiores hostiles ni transacción de cruce o escritura de visita.

## Integridad y respaldo

Archivo `{Z.name}`; {archive['bytes']}bytes; {archive['members']}miembros.

SHA256: `{archive['sha256']}`

MD5: `{archive['md5']}`

RespaldoZIP/SHA/acta/verificación en la carpeta vigenteDrive, cotejado por cuatroGET independientes de metadatos (tamaño/MD5/carpeta/no papelera); no descarga de contenido remoto. Limpieza posterior de compilados/extracción/ZIP propios, no fuentes/partidas/paquetesjugables. Recibos posteriores en qa/backup68.json y qa/closure68.json. No se reejecuta la limpieza históricaDrive del turno anterior.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE68_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure68.json').exists();frozen();backup=load('backup68.json');assert backup['status']=='REMOTE4_INDEPENDENT_GET_PASS'
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[load('drive-destination.json')['active_parent_id']]and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted68',Q/'yard68-sanitizers',Q/'before68']
 paths += [R/'bin'/n for n in ['yard68-tests','yard68-tests-i686','reactor67-tests','catalog-tests','stellar66-tests']if'bin/'+n not in load('baseline68.json')]
 paths += [Q/n for n in ['audit68.py','cpu68.log','cpu-build68.log','run68.sh']]
 paths += list((R/'tools').glob('__pycache__'));entries=[]
 for p in paths:
  if not p.exists():continue
  files=list(p.rglob('*'))if p.is_dir()else[p];entries.extend({'path':str(f.relative_to(R)),'bytes':f.stat().st_size,'sha256':sha(f)}for f in files if f.is_file())
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 Z.unlink();retained();write(Q/'pruned68.json',{'reason':'own068 generated artifacts after verified backup4','removed':entries,'removed_zip':load('source-package68.json')});write(Q/'closure68.json',{'version':'0.68.0','status':'CLOSED_SOURCE_PREPARATION_ROUND','archive':load('source-package68.json'),'backup':backup,'retained_runtime048_and_package058':'SHA256_PASS','QA':'focused68/sanitizers68/regression68/extraction68 PASS; historicalcatalog048 blocked, not claimed','not_run':'AppQA/new executable package/fullgame32/hardware/global regression/fortress/arrival/disk persistence','cleanup':'own068 generated artifacts + localZIP only; no remote/personal save deletion'})
 print('CLOSED_SOURCE68_PASS=1')
if __name__=='__main__':{'pack':pack,'close':close}[sys.argv[1]]()
