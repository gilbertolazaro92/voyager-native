#!/usr/bin/env python3
"""Source058: pack -> upload/independent GET first3 -> clean -> last2/GET -> close.
Closed rounds must never be rerun. No remote deletion or retained binary replacement.
"""
from pathlib import Path
import hashlib,json,shutil,subprocess,sys,zipfile
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas'
V='0.58.0';NAME=f'voyager-native-{V}-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
PARENT='15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def run(c,cwd=R):subprocess.run(c,cwd=cwd,check=True)
def retained():
 changed=[p for p,h in load('baseline58.json').items()if not(R/p).is_file()or sha(R/p)!=h]
 assert not changed,changed
 for p,h in load('runtime48.json')['executables'].items():assert sha(R/p)==h['sha256'],p
 for a in load('pruned57.json')['recoverable']:assert not(R/a['path']).exists(),a
 return changed
def frozen():
 for p,h in load('frozen58.json').items():assert(R/p).is_file()and sha(R/p)==h,p
 retained()
def backup(keys):
 b=load('backup58.json')
 for k in keys:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[PARENT]and not a['trashed']
  assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 return b
def pack():
 assert not Z.exists()and not(Q/'closure58.json').exists()
 for name,token in [('focused58.log','FOCUSED_58_PASS=1'),('sanitizers58.log','SANITIZERS_58_PASS=1'),('cpu-control58.log','FOCUSED_BOTH_ARCH_CONTROL58_PASS=1'),('game-control58.log','FULL_GAME64_CONTROL58_PASS=1')]:assert token in(Q/name).read_text(),name
 for p in Q.glob('*build58.log'):assert not p.read_bytes(),p
 assert load('oracle58.json')['status']=='BYTE_IDENTICAL';retained()
 runtime={'version':V,'game_binary_version':'0.48.0','retained_executables_replaced':False,'control_game_rebuild':'full64 separate qa/control58/game64; no complete32','App_GL_control':'42checks 3frames GL1.4 zero errors Xvfb/Mesa','previous_sources_originals_assets':'UNCHANGED from closed057','executables':load('runtime48.json')['executables'],'new_boundary':'fortress policy/plan/record/combat/chest CPU; no YardVisit/App/render/audio binding','tests':'fort058 and wreck057 CPU64/32; fort058 ASanUBSan; fullgame64/AppGL; no physical hardware/full historical regression'}
 write(Q/'runtime-retained58.json',runtime)
 corpus=[{'path':str(p.relative_to(R)),'bytes':p.stat().st_size,'sha256':sha(p)}for p in sorted((R/'reference/fort-1.6.7').glob('*.gz'))];assert len(corpus)==5
 write(Q/'cleanup-plan58.json',{'recoverable':corpus,'policy':'only after own ZIP/SHA/recovery remote independentGET metadata matching local size/MD5/parent/nottrashed'})
 paths=[]
 for root in ['src','tests','tools','assets','reference']:paths += [p for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'delivery-mode.json','baseline58.json','oracle58.json','runtime-retained58.json','cleanup-plan58.json','focused58.log','build58.log','sanitizers58.log','sanitizers-build58.log','oracle58.log','oracle-reexport58.log','game-control58.log','game-build58.log','app-build58.log','cpu-control58.log','fort-32-build58.log','fort-64-build58.log','wreck-32-build58.log','wreck-64-build58.log','reexport57-control58.log'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned','runtime48'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 paths += [Q/'control58/query.json']
 own={a['path']for a in corpus}
 write(Q/'frozen58.json',{str(p.relative_to(R)):sha(p)for p in paths if str(p.relative_to(R))not in own and p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen58.json')
 O.mkdir(exist_ok=True)
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 D=Q/'extracted58';assert not D.exists()
 with zipfile.ZipFile(Z)as z:
  members=z.namelist();assert not any(n.startswith(PREFIX+'bin/')for n in members)
  for n in members:assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  z.extractall(D)
 run(['sh','tools/check-fort.sh'],D/NAME);frozen()
 summary={'version':V,'delivery':'SOURCE_ONLY','bytes':Z.stat().st_size,'members':len(members),'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'CRC':'PASS','all_members_identical':'PASS','extracted_focused64_build_and_run':'PASS','game_rebuild':'separate full64 control, retained048 unchanged','game_binaries_in_archive':False,'prior_pruned_corpora':'not included; their previous Drive backups retained','fullgame32_hardware_full_historical':'NOT_RUN'};write(Q/'source-package58.json',summary)
 recovery=f'''# Recuperación de fuentes058

`{Z.name}` — {Z.stat().st_size}bytes; SHA256 `{sha(Z)}`.

No es un nuevo ejecutable. Fuentes/tests/exportadores/originales/activos y5corpus058 policies/plans/records/sequences/loot; sin binarios ni corpus históricos podados (respaldos anterioresDrive intactos). Binarios048/save24 intactos, sin visitas de fortaleza nuevas en App.

1. Verificar `sha256sum -c {NAME}.sha256`; extraer en directorio nuevo sin sobrescribir partidas.
2. `sh tools/check-fort.sh`: CPU64 sin SDL/App/GL, probado desde extracción.
3. Tras poda: `python3 tools/restore-pruned.py /ruta/{Z.name} --manifest qa/pruned58.json`. Manifiesto también en verificación externa. Si sólo existe ZIP, usar paths/bytes/SHA de qa/cleanup-plan58.json, archive.name={Z.name}, archive.sha256={sha(Z)}, archive.member_prefix={PREFIX}. No hay recibos futuros ni hash del propio ZIP dentro del ZIP.
4. Regenerar `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_fort.cjs`. Node/canvas sólo desarrollo. Sanitizadores `sh tools/check-fort-sanitizers.sh`.
5. Control periódico058 realizado: main completo64/AppGL1.4 separado y fort058/wreck057 CPU64/32; no juego completo32/hardware/batería histórica entera. Reproducir control-game58 necesita SDL2/GL/Xvfb; control-cpu58 además requiere baseline58/pruned57 y Node para recuperación temporal de corpus057. No son requisitos del test enfocado.
6. Contrato reference/FORTRESS-INSIDE-1.6.7.md: peculiaridades originales de progresoRecord/guardHere/reapertura conservadas, sin promesa de persistencia de sobrantes entre visitas. Autoridad final externa qa/closure58.json; no reejecutar cierres previos.
'''
 (O/(NAME+'-recovery.md')).write_text(recovery)
 print('SOURCE_PACKAGE58_PASS=1',json.dumps(summary),flush=True)
def clean():
 assert not(Q/'cleanup-result58.json').exists()
 b=backup(['zip','sha256','recovery']);frozen();assert sha(Z)==load('source-package58.json')['sha256']
 items=load('cleanup-plan58.json')['recoverable']
 with zipfile.ZipFile(Z)as z:
  for a in items:
   p=R/a['path'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and p.read_bytes()==z.read(PREFIX+a['path'])
  for a in items:(R/a['path']).unlink()
 manifest={'archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'member_prefix':PREFIX,'drive_id':b['files']['zip']['id']},'recoverable':items};write(Q/'pruned58.json',manifest)
 run(['python3','tools/restore-pruned.py',str(Z),'--manifest','qa/pruned58.json']);run(['./bin/fort-tests'])
 for a in items:assert sha(R/a['path'])==a['sha256'];(R/a['path']).unlink()
 removed=[]
 for p in [R/'bin/fort-tests',Q/'sanitizer58',Q/'control58',Q/'extracted58',Q/'oracle-reexport58',R/'node_modules']:
  if not p.exists():continue
  size=sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size;removed.append({'path':str(p.relative_to(R)),'bytes':size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen()
 summary={'recoverables_removed':len(items),'recoverable_bytes':sum(a['bytes']for a in items),'scratch_removed':removed,'scratch_bytes':sum(a['bytes']for a in removed),'restore_probe':'source058 ZIP -> five own corpora -> focused64 PASS -> reprune','prior_sources_originals_assets_retained_runtime':'UNCHANGED','controls':'fullgame64/AppGL1.4; fort058/wreck057 CPU64/32; fort058 ASanUBSan; no complete32/hardware/full historical'};write(Q/'cleanup-result58.json',summary)
 proof={'version':V,'status':'FOCUSED_SOURCE_PERIODIC_CONTROL_AND_CLEANUP_PASS','archive':load('source-package58.json'),'runtime':load('runtime-retained58.json'),'oracle':load('oracle58.json'),'coverage':load('../reference/fort-1.6.7/manifest.json'),'cleanup':summary,'recovery_manifest':manifest,'first3_backups':b['files'],'later_receipts':'recorded subsequently in qa/closure58.json; not in immutable external proof'};write(O/(NAME+'-verification.json'),proof)
 result=next(s for s in(Q/'focused58.log').read_text().splitlines()if s.startswith('FORT58_PASS'))
 acta=f'''# Voyager Native — ronda058 de fuentes

## Implementado

- Núcleo de fortaleza: guarniciones/cofres por semilla y sala, cantidades de munición/material raro, consultas de abordaje y proximidad.
- Registro por cuerpo de salas/cofres, copia por valor/campos opacos y líneas de estado ES/EN.
- Combate sin apuntar: vida por visita, escaneo/aviso/descanso, marca/pulso, herramienta/cargador/calor, impacto al traje y eventos originales de sonido/aviso como datos.
- Cofre de fortaleza: lista AC/material, retirada parcial, topes90láser/12misiles si hay Alcaudón instalado, capacidad/favoritos del saco, conservación de sobrantes y registro al vaciar.

**Sólo fuentes, no nueva versión jugable.** No YardVisit/caminar entre puertas, renderer/panel/sampler/audio real, vuelo, persistencia de expedición/slots ni activación nueva en App. SóloPC, sin táctil ni multijugador. Ambos binarios048/save24, fuentes anteriores/originales/activos y partidas intactos.

**Fidelidad sin ocultar fallos originales:** guardHere no consulta salas persistentes; progresoRecord cambia entre mapa y ficha; matar puede todavía ejecutar represalia ese paso; waitRelease puede contar como tiro sin consumir paso de herramienta. Apertura no verifica guardia/distancia/registro y reabrir reconstruye lista; no se promete persistencia de sobrantes entre visitas. El contrato describe límites para futura integración, no vende garantías que el original no cumple.

## Validación

Originales intactos, doble exportación byteidéntica. 4.096políticas,512planos,4.096registros,96secuencias/15.360pasos de combate y96cofres/1.728retiradas. Snapshots de estados/eventos y conservación de recursos.

```text
{result}
```

- Fort058 y pecio057: **CPU64/32 PASS**, discrepancia numérica máxima0 en estos corpus; sin warnings.
- Fort058: **ASan/UBSan PASS**.
- Control periódico prometido: **juego completo64 compilado**, consulta de catálogo y **App SDL/OpenGL1.4 PASS:42checks/3frames/0erroresGL** mediante Xvfb/Mesa, con ejecutables separados que NO reemplazan048. Esta compilación de main no activa/incluye el módulo058: éste está cubierto por sus propios tests compilados.
- ZIP CRC/todos los miembros idénticos, compilación/prueba desde extracción y recuperación real de5corpus→retest→repoda **PASS**.

No juego completo32, hardware físico, medición FPS/RAM ni batería histórica entera. La confirmación del usuario sobre0.46 se respeta sin extrapolarla. Controles completos periódicos, enfocados por ronda; no reestimar porcentaje global por número de módulos/tests.

## Respaldo y limpieza

`{Z.name}` — {Z.stat().st_size}bytes; SHA256 `{sha(Z)}`.

ZIP/SHA/recuperación en carpeta habitualDrive, cotejados porGET independiente de metadatos (tamaño/MD5/parent/no papelera) antes de podar. Acta/verificación se cotejan después; autoridad final qa/closure58.json. Paquete sin ejecutables ni corpus históricos podados; éstos conservan sus respaldos propios. Manifiesto qa/pruned58.json y verificación externa. Retirados sólo temporales/dependencias/corpus propios recuperables; partidas y respaldos históricos remotos intactos.

Contrato `reference/FORTRESS-INSIDE-1.6.7.md`; prueba `sh tools/check-fort.sh`. Objetivo Linuxi686/SDL2/OpenGL1.4 AtomN270/2GB/GMA950, sin navegador/JSruntime/shaders/FBO.
'''
 (O/(NAME+'.md')).write_text(acta);print('SOURCE_CLEANUP58_PASS=1',flush=True)
def close():
 assert not(Q/'closure58.json').exists()
 b=backup(['zip','sha256','recovery','acta','verification']);frozen();assert 'SOURCE_CLEANUP58_PASS=1'in(Q/'post-cleanup58.log').read_text()
 result={'version':V,'status':'CLOSED_SOURCE_ROUND','game_binary_version':'0.48.0','retained_executables_replaced':False,'game_rebuild':'separate full64 control only','QA':'fort058/wreck057 CPU64/32 + fort ASanUBSan + game64/AppGL1.4 + extraction focused64 + restore5/test/reprune; no complete32/hardware/full historical','archive':load('source-package58.json'),'backup':b,'cleanup':load('cleanup-result58.json'),'own_temporary_zip_removed_bytes':Z.stat().st_size}
 Z.unlink();write(Q/'closure58.json',result);print('CLOSED_SOURCE58_PASS=1')
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','clean','close'}
 {'pack':pack,'clean':clean,'close':close}[sys.argv[1]]()
