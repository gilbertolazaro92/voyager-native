#!/usr/bin/env python3
"""Own069 source-only package/closure; never replay old tools or old Drive destinations."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.69.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline69.json').items()if n.split('/')[0]!='bin'and(not(R/n).is_file()or sha(R/n)!=h)]
 assert set(changed)=={'Makefile','README.md','WORKSPACE.md','PLAN-1x1-1.6.11.md','package.json','package-lock.json','reference/active-version.json'},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure68.json')['status']=='CLOSED_SOURCE_PREPARATION_ROUND'
 assert load('drive-destination.json')['active_parent_id']=='1MDPHx-YWsFlTBZGQmvxAWVVHCX7COTdy'
def frozen():
 retained()
 for n,h in load('frozen69.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure69.json').exists()
 for n,token in [('focused69.log','FOCUSED_69_PASS=1'),('sanitizers69.log','SUPPLY69_SANITIZERS_CPU32_PASS=1'),('regression69.log','SUPPLY69_ADJACENT_CPU_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build69.log','sanitizers-build69.log','regression-build69.log','oracle69-errors.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and'__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline69.json','change-audit69.json','integration69.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused69.log','build69.log','sanitizers69.log','sanitizers-build69.log','regression69.log','regression-build69.log','oracle69.log','oracle69-errors.log','drive-destination.json','drive-retention-after67.json'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen69.json',{str(p.relative_to(R)):sha(p)for p in paths});paths.append(Q/'frozen69.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted69';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and'..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-supply69.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction69.log').write_text(p.stdout);(Q/'extraction-build69.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and'FOCUSED_69_PASS=1'in p.stdout,(p.stdout[-2000:],p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU69_build_run':'PASS','executables_included':False};write(Q/'source-package69.json',archive)
 cpu=next(x for x in(Q/'focused69.log').read_text().splitlines()if x.startswith('SUPPLY69_CPU_PASS'))
 proof={'version':'0.69.0','status':'PREPARATORY_OWNED_YARD_ECONOMY_QA_PASS_NO_APP_BINDING','archive':archive,'audit':load('change-audit69.json'),'CPU':cpu,'App':'NO APP CHANGES OR QA CLAIMED; Appsrc066 unchanged','sanitizers':'CPU ASanUBSan and CPUi686 PASS','adjacent':'reactor067 and yard068 CPU PASS','historical_catalog048':'NOT RUN, missing pruned systems corpus; no PASS claimed and no regeneration','extraction':'CPU69 rebuilt and run PASS, no warnings','not_run':'AppQA/new executable/fullgame32/hardware/global historical suite/FPS/fortress/arrival/disk save/live environment/tool heat','old_runtime_and_playable058':'UNCHANGED','Drive_destination':load('drive-destination.json')['active_parent_id'],'cleanup':'only own artifacts after independentGET4 size/MD5/parent/nottrashed; no remote content download','later_receipts':'qa/backup69.json and qa/closure69.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda069: economía del astillero

## Implementado en Linux

- N-01 por20iolitas EVA no favoritas; canje de cinco materiales porCR, con lotes/orden de débito original y límite seguro del saldo.
- Seis ramas de mejora EVA, precios3/6/9CR y capacidades sin curar/rellenar. Tres filtros6/9/12CR, sin doble cobro, con instrumento75%de reducción; no daño ni clima nuevo.
- Prensa8dirt/stone→1termoxita/iolita, favoritos/capacidad/serial/RNG originales. Commit preparado por copia.
- WorkshopVisit posee visita/inventarios/cuenta/modal privados. Los servicios sólo se abren al recorrer puertas y aproximarse físicamente al fixture; cerrar/salir revoca. RI-01 reutiliza067 y se paga con créditos ganados vendiendo materiales, no gratuitos.

**Preparación mecánica CPU; NO escenaApp ni nuevo jugable ni guardado.** Cargador sólo emite peticiónfit(cap): falta el enlace al dueño de herramienta y no se certifica su calor. Filtros sólo instrumento, no mitigación de daño. Sin llegada/salto/controlesSDL/fortalezas ni acceso desdeatlas. Appsrc066 y codecs24–29 no cambian.

## Verificación

- {cpu}
- Corpus original1.6.11:19016casos (4096normalización,2560exposición,12360escenarios con6operaciones independientes comparadas). Cotizaciones sin efectos; retornos y estados completos exactos; éxito/capacidad/precio/favoritos/duplicados/guardas/seriales.
-32recorridos nativos con puertas reales y salida: saldo0→65CR por64scrap+1iron, compraN-01, seis mejoras, tres filtros, prensa y RI-01; saldo final0, núcleo sin instalar, bodega/favoritos intactos. Límites exactos en `reference/YARD-ECONOMY-069.md`.
-CPU64/ASanUBSan/CPUi686 PASS; reactor067 y yard068 CPU PASS. Nojuego completo32. Catálogo048 histórico no ejecutado por corpus ya podado, noPASS fingido.
-Stderr final vacío; ZIPCRC/todos los miembros cotejados; compilación/ejecuciónCPU69 desde extracción limpia PASS.
-Todos lossrc preexistentes, App y guardados siguen byteidénticos. Binarios048/jugable058 preservados porSHA256.

Reproducir: `sh tools/check-supply69.sh`; `sh tools/check-supply69-sanitizers.sh`; `sh tools/supply-regression69.sh`. Fuentes de control **0.69.0**, sóloLinux. Falta persistencia conjunta/dueños/reset/staging antes de activación jugable.

## Integridad y respaldo

Archivo `{Z.name}`; {archive['bytes']}bytes; {archive['members']}miembros.

SHA256: `{archive['sha256']}`

MD5: `{archive['md5']}`

RespaldoZIP/SHA/acta/verificación en carpetaDrive vigente, cotejado mediante4GET independientes (tamaño/MD5/carpeta/no papelera), no descarga de contenido remoto. Limpieza posterior sólo de temporales propios yZIP local; no fuentes/partidas/paquetesjugables ni borradosDrive. Recibos posteriores qa/backup69.json y qa/closure69.json.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE69_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure69.json').exists();frozen();backup=load('backup69.json');assert backup['status']=='REMOTE4_INDEPENDENT_GET_PASS'
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[load('drive-destination.json')['active_parent_id']]and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted69',Q/'supply69-sanitizers',Q/'before69']
 paths += [R/'bin'/n for n in ['supply69-tests','supply69-tests-i686','reactor67-tests','catalog-tests','yard68-tests']if'bin/'+n not in load('baseline69.json')]
 paths += [Q/n for n in ['audit69.py','cpu69.log','cpu-build69.log','run69.sh']]
 paths += list((R/'tools').glob('__pycache__'));entries=[]
 for p in paths:
  if not p.exists():continue
  files=list(p.rglob('*'))if p.is_dir()else[p];entries.extend({'path':str(f.relative_to(R)),'bytes':f.stat().st_size,'sha256':sha(f)}for f in files if f.is_file())
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 Z.unlink();retained();write(Q/'pruned69.json',{'reason':'own069 generated artifacts after verified backup4','removed':entries,'removed_zip':load('source-package69.json')});write(Q/'closure69.json',{'version':'0.69.0','status':'CLOSED_SOURCE_PREPARATION_ROUND','archive':load('source-package69.json'),'backup':backup,'retained_runtime048_and_package058':'SHA256_PASS','QA':'focused69/sanitizers69/regression69/extraction69 PASS; historicalcatalog048 not run (pruned corpus), not claimed','not_run':'AppQA/new executable package/fullgame32/hardware/global regression/fortress/arrival/disk persistence/tool heat/live environment','cleanup':'own069 generated artifacts + localZIP only; no remote/personal save deletion'})
 print('CLOSED_SOURCE69_PASS=1')
if __name__=='__main__':{'pack':pack,'close':close}[sys.argv[1]]()
