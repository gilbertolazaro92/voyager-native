#!/usr/bin/env python3
"""Own071 source-only package/closure; never replay old tools or old Drive destinations."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.71.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline71.json').items()if n.split('/')[0]!='bin'and(not(R/n).is_file()or sha(R/n)!=h)]
 assert set(changed)=={'src/yard_session.hpp','src/screw_unit.hpp','src/yard_workshop.hpp','Makefile','README.md','WORKSPACE.md','PLAN-1x1-1.6.11.md','package.json','package-lock.json','reference/active-version.json'},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure70.json')['status']=='CLOSED_SOURCE_PREPARATION_ROUND'
 assert load('drive-destination.json')['active_parent_id']=='1MDPHx-YWsFlTBZGQmvxAWVVHCX7COTdy'
def frozen():
 retained()
 for n,h in load('frozen71.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure71.json').exists()
 for n,token in [('focused71.log','FOCUSED_71_PASS=1'),('sanitizers71.log','ARCHIVE71_SANITIZERS_CPU32_PASS=1'),('regression71.log','ARCHIVE71_ADJACENT_CPU_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build71.log','sanitizers-build71.log','regression-build71.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and'__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline71.json','change-audit71.json','integration71.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused71.log','build71.log','sanitizers71.log','sanitizers-build71.log','regression71.log','regression-build71.log','drive-destination.json','drive-retention-after67.json','workspace-audit71.json','initial71-notes.md'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen71.json',{str(p.relative_to(R)):sha(p)for p in paths});paths.append(Q/'frozen71.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted71';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and'..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-archive71.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction71.log').write_text(p.stdout);(Q/'extraction-build71.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and'FOCUSED_71_PASS=1'in p.stdout,(p.stdout[-2000:],p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU71_build_run':'PASS','executables_included':False};write(Q/'source-package71.json',archive)
 cpu=next(x for x in(Q/'focused71.log').read_text().splitlines()if x.startswith('ARCHIVE71_CPU_PASS'))
 proof={'version':'0.71.0','status':'PREPARATORY_ISOLATED_SESSION_DISK_QA_PASS_NO_NATIVE_GAME_SAVE','archive':archive,'audit':load('change-audit71.json'),'CPU':cpu,'App':'NO APP CHANGES OR QA CLAIMED; Appsrc066 and game codecs1–29 unchanged','sanitizers':'CPU ASanUBSan and CPUi686 PASS','adjacent':'session070 and supply069 CPU PASS with original oracles','historical_catalog048':'NOT RUN, missing pruned systems corpus; no PASS or regeneration','extraction':'CPU71 rebuilt and run PASS, no warnings','not_run':'AppQA/new executable/fullgame32/hardware/global historical suite/powercut/full expedition disk or delivery commit','old_runtime_and_playable058':'UNCHANGED','Drive_destination':load('drive-destination.json')['active_parent_id'],'cleanup':'own artifacts only after independentGET4 size/MD5/parent/nottrashed; no remote content download','progress_estimate':'Subjective~50%range45–55; weighted49/100; see ESTADO-PORT-071.md, not a measured function fraction','workspace_audit':load('workspace-audit71.json'),'later_receipts':'qa/backup71.json and qa/closure71.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda071: continuidad a disco del modelo de astillero

## Implementado en Linux

- Archivo estricto y acotado deSession completa: live+origin, visita exacta, inventarios, cuenta/mejoras/filtros, reactor, prensa, locker/logs y herramienta viva; CRC/longitud/esquema/tipos/rangos.2MiB,32niveles/50000nodos; no recorta datos para encajarlos.
- Carga en candidato antes de sustituir el dueño válido; modal/entrada revocados y linaje nuevo. Conserva calor8 con cargador10/bloqueo1.75, cooldowns y origen parareset.
- RepositorioLinux aislado, archivos0600, lock/token de concurrencia, temporalexclusivo, fsync/rename y estado explícito si falla la sincronización después de publicar. No pisa archivoscorruptos ni sigue symlinks/hardlinks/FIFO.

**NO es guardado de expedición jugable, Native30 ni escenaApp.** El archivo.session sólo pertenece al modelo. Falta commit único entre entrega y destinatarioApp: una copia antigua o crash entre dos guardados no se resuelve conCRC. Por eso no se activa viaje/servicios en la partida.

## Verificación

- {cpu}
-32visitas económicas porpuertas reales con1287roundtrips,574corrupciones rechazadas,19casoserror/IO/seguridad y666comprobaciones de disco. Dos escritores reales con mismo token:uno publica/otroconflicto. Fallos antesderename preservan bytes; fallo dedirectoriosync posterior informa published=true/durable=false.
-CPU64/ASanUBSan/CPUi686PASS; regresiones070(8464casos/76288ticks)+069(19016casos)PASS. Stderr final vacío. Nojuegocompleto32, corteeléctrico físico ni batería histórica global.
-ZIPCRC/miembros cotejados ycompilación/ejecuciónCPU71 desde extracciónlimpiaPASS. Sin oráculoJavaScript del formato nativo nuevo; oráculos originales de herramientas/economía retenidos y ejecutados en regresión.
-Appsrc066, combate/guardados1–29, binarios048 yjugable058 intactos. Únicos cambios de código previo:friend/forwarddeSessionArchive en3headers; comportamientos previos preservados.

Reproducir: `sh tools/check-archive71.sh`; `sh tools/check-archive71-sanitizers.sh`; `sh tools/archive-regression71.sh`. Contrato `reference/YARD-ARCHIVE-071.md`. Fuentes **0.71.0**, sóloLinux.

## Limpieza y avance solicitado

Auditoría inicial:workspace54MiB ya reducido; binarios/paquete058 y5corpus activos verificados. Se retiró sólo el recibo69pendiente supersedido, preservado enZIP070remoto. Fuentes, partidas, evidencias, referencias yrespaldojugable conservados. Temporales propios de071 retirados tras respaldo; sin borradosDrive.

**Estimación global~50%,rango45–55%**, juicio técnico ponderado49/100, no una medición de funciones ni el número de versión. Ver `ESTADO-PORT-071.md`:pesos/criterios/pendientes. Faltan expedición persistente integral, integración jugable delastillero, vuelo/salto/llegada, interiores/fortalezas/hábitat/progresión yparidad/QA final/hardware. Preparación de fuentes no equivale a nueva entrega jugable.

## Integridad y respaldo

Archivo `{Z.name}`; {archive['bytes']}bytes; {archive['members']}miembros.

SHA256: `{archive['sha256']}`

MD5: `{archive['md5']}`

ZIP/SHA/acta/verificación en carpetaDrive vigente;4GET independientes de tamaño/MD5/carpeta/no papelera, no descarga de contenido remoto. Recibosposteriores qa/backup71.json yqa/closure71.json. Limpieza sólo de generados propios yZIP local, no fuentes/partidas/paquetesjugables.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE71_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure71.json').exists();frozen();backup=load('backup71.json');assert backup['status']=='REMOTE4_INDEPENDENT_GET_PASS'
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[load('drive-destination.json')['active_parent_id']]and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted71',Q/'archive71-sanitizers',Q/'before71']+list(Q.glob('archive71-temp-*'))
 paths += [R/'bin'/n for n in ['archive71-tests','archive71-tests-i686','session70-tests','supply69-tests']if'bin/'+n not in load('baseline71.json')]
 paths += [Q/n for n in ['audit71.py','cpu71.log','cpu-build71.log','run71.sh']]
 paths += list((R/'tools').glob('__pycache__'));entries=[]
 for p in paths:
  if not p.exists():continue
  files=list(p.rglob('*'))if p.is_dir()else[p];entries.extend({'path':str(f.relative_to(R)),'bytes':f.stat().st_size,'sha256':sha(f)}for f in files if f.is_file())
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 Z.unlink();retained();write(Q/'pruned71.json',{'reason':'own071 generated artifacts after verified backup4','removed':entries,'removed_zip':load('source-package71.json')});write(Q/'closure71.json',{'version':'0.71.0','status':'CLOSED_SOURCE_PREPARATION_ROUND','archive':load('source-package71.json'),'backup':backup,'retained_runtime048_and_package058':'SHA256_PASS','QA':'focused71/sanitizers71/regression71/extraction71 PASS; historicalcatalog048 not run (pruned corpus), not claimed','not_run':'AppQA/new executable package/fullgame32/hardware/global regression/powercut/expedition disk persistence/delivery commit','cleanup':'own071 generated artifacts + localZIP only; no remote/personal save deletion'})
 print('CLOSED_SOURCE71_PASS=1')
if __name__=='__main__':{'pack':pack,'close':close}[sys.argv[1]]()
