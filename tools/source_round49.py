#!/usr/bin/env python3
"""Fast source-only049 gates. Never builds the game or deletes remote/history/save files.
pack -> uploadZIP/SHA/recovery + independentGET receipts -> clean -> uploadacta/proof + GET -> close.
"""
from pathlib import Path
import hashlib,json,os,shutil,subprocess,sys,zipfile
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas'
V='0.49.0';NAME=f'voyager-native-{V}-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
PARENT='15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def run(c,cwd=R):subprocess.run(c,cwd=cwd,check=True)
def retained():
 b=load('baseline49.json');changed=[]
 for p,h in b.items():
  if not(R/p).is_file()or sha(R/p)!=h:changed.append(p)
 assert set(changed)<= {'src/star_system.hpp','tools/package.py'},changed
 for p,h in load('runtime48.json')['executables'].items():assert sha(R/p)==h['sha256'],p
 return changed

def frozen():
 for p,h in load('frozen49.json').items():assert (R/p).is_file()and sha(R/p)==h,p
 retained()

def backup(keys):
 b=load('backup49.json')
 for k in keys:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[PARENT]and not a['trashed']
  assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 return b

def pack():
 assert not Z.exists(),'Do not overwrite an existing source archive'
 assert 'FOCUSED_49_PASS=1'in(Q/'focused49.log').read_text()
 assert 'SANITIZERS_49_PASS=1'in(Q/'sanitizer49.log').read_text()
 assert load('oracle49.json')['status']=='BYTE_IDENTICAL'
 changed=retained()
 old=(R/'src/star_system.hpp').read_text().replace('profile->inner<0||profile->outer>=1','profile->inner<=0||profile->outer>=1')
 assert hashlib.sha256(old.encode()).hexdigest()==load('baseline49.json')['src/star_system.hpp'],'Only profile guard may change in previous runtime sources'
 write(Q/'runtime-retained49.json',{'source_version':V,'game_binary_version':'0.48.0','game_compilation_this_round':False,'App_main_originals_assets':'UNCHANGED from closed048','retained_executables':load('runtime48.json')['executables'],'previous_changed_development_files':changed,'runtime_source_change':'star_system.hpp only: valid inner0 profile admitted; previously invalid-negative guard preserved','tests':'focused64; ASanUBSan new CPU; NO game/GL/full regression/i686/hardware validation049'})
 corpus=[{'path':str(p.relative_to(R)),'bytes':p.stat().st_size,'sha256':sha(p)}for p in sorted((R/'reference/galaxy-1.6.7').glob('*.gz'))]
 assert len(corpus)==5
 write(Q/'cleanup-plan49.json',{'recoverable':corpus,'policy':'only after own source049 remote ZIP/SHA/recovery independent metadata GET compared to local MD5/size; no historical deletion'})
 paths=[]
 for root in ['src','tests','tools','assets','reference']:
  paths += [p for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and (p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 qa_names={'delivery-mode.json','baseline49.json','oracle49.json','runtime-retained49.json','cleanup-plan49.json','focused49.log','sanitizer49.log','build49.log','sanitizer-build49.log','oracle49.log','oracle-reexport49.log'}
 qa_names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned','runtime48'))}
 paths += [Q/n for n in sorted(qa_names)if(Q/n).is_file()]
 corpus_names={a['path']for a in corpus}
 freeze={str(p.relative_to(R)):sha(p)for p in paths if str(p.relative_to(R))not in corpus_names and p.parts[len(R.parts)]!='qa'}
 write(Q/'frozen49.json',freeze);paths.append(Q/'frozen49.json')
 O.mkdir(exist_ok=True)
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):
   assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 D=Q/'extracted49';assert not D.exists()
 with zipfile.ZipFile(Z)as z:
  members=z.namelist();assert not any(n.startswith(PREFIX+'bin/')for n in members)
  for n in members:
   assert n.startswith(PREFIX)and '..'not in Path(n).parts
   assert z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  z.extractall(D)
 E=D/NAME
 run(['sh','tools/check-galaxy.sh'],E)
 frozen()
 summary={'version':V,'delivery':'SOURCE_ONLY','bytes':Z.stat().st_size,'members':len(members),'sha256':sha(Z),'CRC':'PASS','all_members_identical':'PASS','extracted_focused64_build_and_run':'PASS','game_rebuild':False,'i686_full_regression_GL_hardware':'NOT_RUN; deferred to a control release','game_binaries_in_archive':False,'prior_pruned_corpora':'NOT included; use their preserved original Drive archives'}
 write(Q/'source-package49.json',summary)
 recovery=f'''# Recuperación de fuentes049

Archivo: `{Z.name}` — {Z.stat().st_size}bytes.
SHA256: `{sha(Z)}`.

**No es una nueva entrega ejecutable.** Los binarios locales y la última entrega jugable siguen048. Este archivo incluye fuentes/tests/exportadores/originales/recursos activos y el corpus de galaxia049. No contiene binarios ni corpus históricos ya podados; éstos se recuperan de sus propios respaldosDrive anteriores, intactos.

1. Cotejar `sha256sum -c {NAME}.sha256`. Extraer en directorio nuevo; no sobrescribir partidas personales.
2. QAenfocado: `sh tools/check-galaxy.sh`. Sólo compila galaxy-tests64, sinSDL/App. Se probó también desde extracción. No ejecutar release48/finish48 ni cierres anteriores.
3. En un punto de control futuro, reconstruir juego y ejecutar integración/arquitecturas completas. Este respaldo no certifica049 en hardware ni32bits.
4. Tras poda, recuperar los5corpus con `python3 tools/restore-pruned.py /ruta/{Z.name} --manifest qa/pruned49.json`. El manifiesto está también en la verificación externa. Si sólo existe el ZIP, qa/cleanup-plan49.json contiene paths/bytes/SHA: usar archive.name={Z.name}, archive.sha256={sha(Z)}, archive.member_prefix={PREFIX}, recoverable del plan. Un ZIP no contiene su propia huella final.
5. Regenerar corpus: `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_galaxy.cjs`. Node/canvas son sólo herramientas de desarrollo.

No viajes, mapaUI, estado multisistema o encuentros nuevos instalados en App. Guardado24 sin cambios. La evidencia final está fuera del ZIP en qa/closure49.json y documentos externos. No se inventan recibos de acciones posteriores dentro del archivo.
'''
 (O/(NAME+'-recovery.md')).write_text(recovery)
 print('SOURCE_PACKAGE49_PASS=1',json.dumps(summary),flush=True)

def clean():
 assert not(Q/'cleanup-result49.json').exists(),'Do not repeat cleanup'
 b=backup(['zip','sha256','recovery']);frozen();assert sha(Z)==load('source-package49.json')['sha256']
 items=load('cleanup-plan49.json')['recoverable']
 with zipfile.ZipFile(Z)as z:
  for a in items:
   p=R/a['path'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and p.read_bytes()==z.read(PREFIX+a['path'])
  for a in items:(R/a['path']).unlink()
 manifest={'archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'member_prefix':PREFIX,'drive_id':b['files']['zip']['id']},'recoverable':items}
 write(Q/'pruned49.json',manifest)
 run(['python3','tools/restore-pruned.py',str(Z),'--manifest','qa/pruned49.json'])
 run(['./bin/galaxy-tests'])
 for a in items:
  assert sha(R/a['path'])==a['sha256'];(R/a['path']).unlink()
 removed=[]
 for p in [R/'bin/galaxy-tests',Q/'sanitizer49',Q/'extracted49',Q/'oracle-reexport49',R/'node_modules']:
  if not p.exists():continue
  size=sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size
  removed.append({'path':str(p.relative_to(R)),'bytes':size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen()
 summary={'recoverables_removed':len(items),'recoverable_bytes':sum(a['bytes']for a in items),'scratch_removed':removed,'scratch_bytes':sum(a['bytes']for a in removed),'restore_probe':'source049ZIP -> five corpora -> focused64 PASS -> reprune','game_binaries':'both048 SHA unchanged; never rebuilt','frozen_sources_originals_assets':'PASS','scope':'no game/GL/historical/i686/hardware tests this round'}
 write(Q/'cleanup-result49.json',summary)
 proof={'version':V,'status':'FOCUSED_SOURCE_AND_CLEANUP_PASS','archive':load('source-package49.json'),'runtime':load('runtime-retained49.json'),'oracle':load('oracle49.json'),'coverage':load('../reference/galaxy-1.6.7/manifest.json'),'cleanup':summary,'recovery_manifest':manifest,'first3_backups':b['files'],'later_receipts':'recorded subsequently in qa/closure49.json; not inside this immutable external file'}
 write(O/(NAME+'-verification.json'),proof)
 acta=f'''# Voyager Native — ronda049 de fuentes

## Implementado

- Galaxia original de32–96estrellas: sectores, nombres/semillas, espectros, un puerto por sector y prefijos estables al ampliar atlas.
- Tarifas inclusivas por distancia18/36/54 y códigosV1. Es cotización, no salto ni consumo.
- Catálogo efectivo: perfilKinner0, anchos/baseWidth, propuestas de ampliación y sellos históricosv1/llegadas comprometidas; presencia de registro prevalece aunque sea null.
- Presupuestos de campos/vestigios/cuotas y construcción de terreno ampliado con base original.
- Lectura pura de carta y estado inactivo por valor, idfallback, filtros y roundtrip.

**No activa viajes, mapaUI, campos físicos, estado multisistema guardado ni encuentros nuevos en App.** Guardado24 y main intactos. Los ejecutables siguen **0.48.0**, sin recompilar; el respaldo049 **no incluye binarios**.

## QA enfocado aprobado

**512cartas /27.136estrellas /1.806.336pares de tarifas /256sistemas completos /5.120casos de horizonte /1.024restauraciones**, más24superficies ampliadas y3.781.440tiles originales. **29.150.752comprobacionesCPU64; error observado0**. SanitizadoresASan/UBSan del núcleo **PASS**; dos exportaciones originales independientes idénticas. Compilación/prueba enfocada desde extracción **PASS** y CRC/todos los miembros comprobados.

No se reconstruyó el juego ni se repitió la cadena histórica, App/GL o32bits. Se difieren a versiones de control, sin atribuirlos a esta ronda. Validación de hardware positiva reportada por el usuario sólo para0.46, sin cifras inventadas.

## Respaldo y limpieza

`{Z.name}` — {Z.stat().st_size}bytes.
SHA256: `{sha(Z)}`.

Fuentes/originales/recursos/tests/corpus049; corpus históricos previamente podados siguen en sus respaldos anteriores, no en este ZIP. ZIP/SHA/recuperación cotejados porGETindependiente de metadatos remotos frente a tamaño/MD5 locales antes de podar. Recuperación real de5corpus y QA64 posteriores aprobados. Temporales y prueba retirados, ambos binarios048 preservados. Acta/verificación se cotejan después; autoridad final qa/closure49.json. Contrato: reference/GALAXY-HORIZONS-1.6.7.md.

SóloPC Linuxi686/SDL2/OpenGL1.4 objetivo; sin navegador/JS de ejecución, shaders/FBO, táctil o multijugador. Environment/env_gear pasivo sin dañoHP inventado. Sin nueva garantía de migración o ABI; no reestima avance global.
'''
 (O/(NAME+'.md')).write_text(acta)
 print('SOURCE_CLEANUP49_PASS=1',flush=True)

def close():
 assert not(Q/'closure49.json').exists(),'Already closed'
 b=backup(['zip','sha256','recovery','acta','verification']);frozen()
 assert 'SOURCE_CLEANUP49_PASS=1'in(Q/'post-cleanup49.log').read_text()
 result={'version':V,'status':'CLOSED_SOURCE_ROUND','game_binary_version':'0.48.0','game_rebuild':False,'QA':'focused64 + ASanUBSan new CPU + extraction focused64 + restore probe; no full historical/GL/i686/hardware tests','archive':load('source-package49.json'),'backup':b,'cleanup':load('cleanup-result49.json'),'own_temporary_zip_removed_bytes':Z.stat().st_size}
 Z.unlink();write(Q/'closure49.json',result);print('CLOSED_SOURCE49_PASS=1')
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','clean','close'}
 {'pack':pack,'clean':clean,'close':close}[sys.argv[1]]()
