#!/usr/bin/env python3
"""Fast source-only053 gates. Never builds the game or deletes remote/history/save files.
pack -> uploadZIP/SHA/recovery + independentGET receipts -> clean -> uploadacta/proof + GET -> close.
"""
from pathlib import Path
import hashlib,json,os,shutil,subprocess,sys,zipfile
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas'
V='0.53.0';NAME=f'voyager-native-{V}-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
PARENT='15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def run(c,cwd=R):subprocess.run(c,cwd=cwd,check=True)
def retained():
 b=load('baseline53.json');changed=[]
 for p,h in b.items():
  if not(R/p).is_file()or sha(R/p)!=h:changed.append(p)
 assert not changed,changed
 for p,h in load('runtime48.json')['executables'].items():assert sha(R/p)==h['sha256'],p
 return changed

def frozen():
 for p,h in load('frozen53.json').items():assert (R/p).is_file()and sha(R/p)==h,p
 retained()

def backup(keys):
 b=load('backup53.json')
 for k in keys:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[PARENT]and not a['trashed']
  assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 return b

def pack():
 assert not Z.exists(),'Do not overwrite an existing source archive'
 assert 'FOCUSED_53_PASS=1'in(Q/'focused53.log').read_text()
 assert 'SANITIZERS_53_PASS=1'in(Q/'sanitizer53.log').read_text()
 assert load('oracle53.json')['status']=='BYTE_IDENTICAL'
 changed=retained()
 write(Q/'runtime-retained53.json',{'source_version':V,'game_binary_version':'0.48.0','game_compilation_this_round':False,'App_main_originals_assets':'UNCHANGED from closed048','retained_executables':load('runtime48.json')['executables'],'previous_changed_development_files':changed,'runtime_source_change':'NONE; all previous native sources unchanged from closed052','tests':'focused64; ASanUBSan new CPU; NO game/GL/full regression/i686/hardware validation053'})
 corpus=[{'path':str(p.relative_to(R)),'bytes':p.stat().st_size,'sha256':sha(p)}for p in sorted((R/'reference/chests-1.6.7').glob('*.gz'))]
 assert len(corpus)==5
 write(Q/'cleanup-plan53.json',{'recoverable':corpus,'policy':'only after own source053 remote ZIP/SHA/recovery independent metadata GET compared to local MD5/size; no historical deletion'})
 paths=[]
 for root in ['src','tests','tools','assets','reference']:
  paths += [p for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and (p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 qa_names={'delivery-mode.json','baseline53.json','oracle53.json','runtime-retained53.json','cleanup-plan53.json','focused53.log','sanitizer53.log','build53.log','sanitizer-build53.log','oracle53.log','oracle-reexport53.log'}
 qa_names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned','runtime48'))}
 paths += [Q/n for n in sorted(qa_names)if(Q/n).is_file()]
 corpus_names={a['path']for a in corpus}
 freeze={str(p.relative_to(R)):sha(p)for p in paths if str(p.relative_to(R))not in corpus_names and p.parts[len(R.parts)]!='qa'}
 write(Q/'frozen53.json',freeze);paths.append(Q/'frozen53.json')
 O.mkdir(exist_ok=True)
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):
   assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 D=Q/'extracted53';assert not D.exists()
 with zipfile.ZipFile(Z)as z:
  members=z.namelist();assert not any(n.startswith(PREFIX+'bin/')for n in members)
  for n in members:
   assert n.startswith(PREFIX)and '..'not in Path(n).parts
   assert z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  z.extractall(D)
 E=D/NAME
 run(['sh','tools/check-chests.sh'],E)
 frozen()
 summary={'version':V,'delivery':'SOURCE_ONLY','bytes':Z.stat().st_size,'members':len(members),'sha256':sha(Z),'CRC':'PASS','all_members_identical':'PASS','extracted_focused64_build_and_run':'PASS','game_rebuild':False,'i686_full_regression_GL_hardware':'NOT_RUN; deferred to a control release','game_binaries_in_archive':False,'prior_pruned_corpora':'NOT included; use their preserved original Drive archives'}
 write(Q/'source-package53.json',summary)
 recovery=f'''# Recuperación de fuentes053

Archivo: `{Z.name}` — {Z.stat().st_size}bytes.
SHA256: `{sha(Z)}`.

**No es una nueva entrega ejecutable.** Los binarios locales y la última entrega jugable siguen048. Este archivo incluye fuentes/tests/exportadores/originales/recursos activos y los corpus de cofres053. No contiene binarios ni corpus históricos ya podados; éstos se recuperan de sus propios respaldosDrive anteriores, intactos.

1. Cotejar `sha256sum -c {NAME}.sha256`. Extraer en directorio nuevo; no sobrescribir partidas personales.
2. QAenfocado: `sh tools/check-chests.sh`. Sólo compila chest-tests64, sinSDL/App. Se probó también desde extracción. No ejecutar release48/finish48 ni cierres anteriores.
3. En un punto de control futuro, reconstruir juego y ejecutar integración/arquitecturas completas. Este respaldo no certifica053 en hardware ni32bits.
4. Tras poda, recuperar el corpus con `python3 tools/restore-pruned.py /ruta/{Z.name} --manifest qa/pruned53.json`. El manifiesto está también en la verificación externa. Si sólo existe el ZIP, qa/cleanup-plan53.json contiene paths/bytes/SHA: usar archive.name={Z.name}, archive.sha256={sha(Z)}, archive.member_prefix={PREFIX}, recoverable del plan. Un ZIP no contiene su propia huella final.
5. Regenerar corpus: `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_chests.cjs`. Node/canvas son sólo herramientas de desarrollo.

No cofres/interiores/IA de custodios, arte/HUD/audio, viajes o estado multisistema nuevos instalados en App. Guardado24 sin cambios. La evidencia final está fuera del ZIP en qa/closure53.json y documentos externos. No se inventan recibos de acciones posteriores dentro del archivo.
'''
 (O/(NAME+'-recovery.md')).write_text(recovery)
 print('SOURCE_PACKAGE53_PASS=1',json.dumps(summary),flush=True)

def clean():
 assert not(Q/'cleanup-result53.json').exists(),'Do not repeat cleanup'
 b=backup(['zip','sha256','recovery']);frozen();assert sha(Z)==load('source-package53.json')['sha256']
 items=load('cleanup-plan53.json')['recoverable']
 with zipfile.ZipFile(Z)as z:
  for a in items:
   p=R/a['path'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and p.read_bytes()==z.read(PREFIX+a['path'])
  for a in items:(R/a['path']).unlink()
 manifest={'archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'member_prefix':PREFIX,'drive_id':b['files']['zip']['id']},'recoverable':items}
 write(Q/'pruned53.json',manifest)
 run(['python3','tools/restore-pruned.py',str(Z),'--manifest','qa/pruned53.json'])
 run(['./bin/chest-tests'])
 for a in items:
  assert sha(R/a['path'])==a['sha256'];(R/a['path']).unlink()
 removed=[]
 for p in [R/'bin/chest-tests',Q/'sanitizer53',Q/'extracted53',Q/'oracle-reexport53',R/'node_modules',R/'tools/__pycache__/source_round53.cpython-313.pyc']:
  if not p.exists():continue
  size=sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size
  removed.append({'path':str(p.relative_to(R)),'bytes':size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen()
 summary={'recoverables_removed':len(items),'recoverable_bytes':sum(a['bytes']for a in items),'scratch_removed':removed,'scratch_bytes':sum(a['bytes']for a in removed),'restore_probe':'source053ZIP -> five chest corpora -> focused64 PASS -> reprune','game_binaries':'both048 SHA unchanged; never rebuilt','frozen_sources_originals_assets':'PASS','scope':'no game/GL/historical/i686/hardware tests this round'}
 write(Q/'cleanup-result53.json',summary)
 proof={'version':V,'status':'FOCUSED_SOURCE_AND_CLEANUP_PASS','archive':load('source-package53.json'),'runtime':load('runtime-retained53.json'),'oracle':load('oracle53.json'),'coverage':load('../reference/chests-1.6.7/manifest.json'),'cleanup':summary,'recovery_manifest':manifest,'first3_backups':b['files'],'later_receipts':'recorded subsequently in qa/closure53.json; not inside this immutable external file'}
 write(O/(NAME+'-verification.json'),proof)
 acta=f'''# Voyager Native — ronda053 de fuentes

## Implementado

- Cofres locales lab/dome: botín determinista por seed/salt/tx/índice, ocho huecos y límites al remanente guardado; no se rellenan cofres agotados ni se importan materiales ajenos al sorteo original.
- Custodia persistente: HP redondeado/acotado, respuesta y pose válidas; restos con sello de posición/cantidad/metal y HP de entrada exactamente0, sin pagos retroactivos. Forma y encuadre como consultas puras, no como renderer o IA.
- Carga de sacos JSON originales (slots/favorites/diccionario antiguo), guardado por valor de custodios y cajas; generación con semilla de planeta y sello con semilla de sistema, sin confundirlas.
- Cofres locales y armario personal: acceso a25, identidad/sala, permisos actuales, nave libre y puertas de pausa/mochila/astillero; apertura sin entrega automática, depósitos sólo en locker y transferencias parciales con capacidad/favoritos/enteros seguros. Créditos y materiales conservados, sin cobro repetido.

**No activa interiores/cofres jugables ni combate de custodios en App.** No incluye IA/diálogos/rendición/recogida de restos, dibujo/audio, ramas orbital/fortaleza/munición o IO de visitas/ranuras. Context y vistas son efímeros: el futuro adaptador debe refrescar flags reales en cada operación. Guardado24, main, todos los fuentes previos/originales/recursos y los dos binarios048 intactos. No se recompiló el juego.

## QA enfocado

Doble exportación byteidéntica desde original1.6.7 intacto. Cobertura exacta en reference/chests-1.6.7/manifest.json: {load('../reference/chests-1.6.7/manifest.json')['guards']} casos de custodio, {load('../reference/chests-1.6.7/manifest.json')['fills']} escenarios de contenido/restauración, {load('../reference/chests-1.6.7/manifest.json')['access']} accesos y {load('../reference/chests-1.6.7/manifest.json')['transactionSteps']} pasos transaccionales. Fixtures económicos sintéticos explícitos, además de170sitios colocados por el original en superficies frescas de8sistemasG00 sin patrocinio forzado; no se declaran170visitas jugables. Restablecer un guardia no ejecuta su IA.

```text
{next(line for line in (Q/'focused53.log').read_text().splitlines() if line.startswith('CHESTS53_PASS'))}
```

ASan/UBSan **PASS**. CRC/todos los miembros idénticos, compilación y pruebaCPU64 desde extracción del ZIP, restauración real de5corpus→retest→repoda **PASS**.

Sin recompilación de juego, regresión histórica, App/GL,32bits ni hardware053. Se difieren al control de integración. La validación positiva de hardware del usuario corresponde sólo a0.46, sin métricas inventadas.

## Respaldo

`{Z.name}` — {Z.stat().st_size}bytes.
SHA256: `{sha(Z)}`.

Fuentes/originales/recursos/tests/corpus053 sin ejecutables ni corpus históricos podados; los históricos siguen intactos en sus respaldosDrive propios. ZIP/SHA/recuperación cotejados porGET independiente de metadatos (tamaño/MD5/parent/no papelera) frente a archivos locales antes de podar. Temporales propios retirados y binarios048 preservados. Acta y verificación se cotejan después; autoridad final qa/closure53.json. Contrato reference/CHESTS-1.6.7.md.

SóloPC Linuxi686/SDL2/OpenGL1.4 objetivo; sin navegador/JSruntime/shaders/FBO/táctil/multijugador. Environment/env_gear pasivo, sin dañoHP inventado/tallergratis. Sin nueva garantía de migración/ABI ni reestimación de avance global.
'''
 (O/(NAME+'.md')).write_text(acta)
 print('SOURCE_CLEANUP53_PASS=1',flush=True)

def close():
 assert not(Q/'closure53.json').exists(),'Already closed'
 b=backup(['zip','sha256','recovery','acta','verification']);frozen()
 assert 'SOURCE_CLEANUP53_PASS=1'in(Q/'post-cleanup53.log').read_text()
 result={'version':V,'status':'CLOSED_SOURCE_ROUND','game_binary_version':'0.48.0','game_rebuild':False,'QA':'focused64 + ASanUBSan new CPU + extraction focused64 + restore probe; no full historical/GL/i686/hardware tests','archive':load('source-package53.json'),'backup':b,'cleanup':load('cleanup-result53.json'),'own_temporary_zip_removed_bytes':Z.stat().st_size}
 Z.unlink();write(Q/'closure53.json',result);print('CLOSED_SOURCE53_PASS=1')
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','clean','close'}
 {'pack':pack,'clean':clean,'close':close}[sys.argv[1]]()
