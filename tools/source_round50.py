#!/usr/bin/env python3
"""Fast source-only050 gates. Never builds the game or deletes remote/history/save files.
pack -> uploadZIP/SHA/recovery + independentGET receipts -> clean -> uploadacta/proof + GET -> close.
"""
from pathlib import Path
import hashlib,json,os,shutil,subprocess,sys,zipfile
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas'
V='0.50.0';NAME=f'voyager-native-{V}-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
PARENT='15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def run(c,cwd=R):subprocess.run(c,cwd=cwd,check=True)
def retained():
 b=load('baseline50.json');changed=[]
 for p,h in b.items():
  if not(R/p).is_file()or sha(R/p)!=h:changed.append(p)
 assert set(changed)<= {'tools/package.py'},changed
 for p,h in load('runtime48.json')['executables'].items():assert sha(R/p)==h['sha256'],p
 return changed

def frozen():
 for p,h in load('frozen50.json').items():assert (R/p).is_file()and sha(R/p)==h,p
 retained()

def backup(keys):
 b=load('backup50.json')
 for k in keys:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[PARENT]and not a['trashed']
  assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 return b

def pack():
 assert not Z.exists(),'Do not overwrite an existing source archive'
 assert 'FOCUSED_50_PASS=1'in(Q/'focused50.log').read_text()
 assert 'SANITIZERS_50_PASS=1'in(Q/'sanitizer50.log').read_text()
 assert load('oracle50.json')['status']=='BYTE_IDENTICAL'
 changed=retained()
 write(Q/'runtime-retained50.json',{'source_version':V,'game_binary_version':'0.48.0','game_compilation_this_round':False,'App_main_originals_assets':'UNCHANGED from closed048','retained_executables':load('runtime48.json')['executables'],'previous_changed_development_files':changed,'runtime_source_change':'NONE; all previous native sources unchanged from closed049','tests':'focused64; ASanUBSan new CPU; NO game/GL/full regression/i686/hardware validation050'})
 corpus=[{'path':str(p.relative_to(R)),'bytes':p.stat().st_size,'sha256':sha(p)}for p in sorted((R/'reference/field-1.6.7').glob('*.gz'))]
 assert len(corpus)==1
 write(Q/'cleanup-plan50.json',{'recoverable':corpus,'policy':'only after own source050 remote ZIP/SHA/recovery independent metadata GET compared to local MD5/size; no historical deletion'})
 paths=[]
 for root in ['src','tests','tools','assets','reference']:
  paths += [p for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and (p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 qa_names={'delivery-mode.json','baseline50.json','oracle50.json','runtime-retained50.json','cleanup-plan50.json','focused50.log','sanitizer50.log','build50.log','sanitizer-build50.log','oracle50.log','oracle-reexport50.log'}
 qa_names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned','runtime48'))}
 paths += [Q/n for n in sorted(qa_names)if(Q/n).is_file()]
 corpus_names={a['path']for a in corpus}
 freeze={str(p.relative_to(R)):sha(p)for p in paths if str(p.relative_to(R))not in corpus_names and p.parts[len(R.parts)]!='qa'}
 write(Q/'frozen50.json',freeze);paths.append(Q/'frozen50.json')
 O.mkdir(exist_ok=True)
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):
   assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 D=Q/'extracted50';assert not D.exists()
 with zipfile.ZipFile(Z)as z:
  members=z.namelist();assert not any(n.startswith(PREFIX+'bin/')for n in members)
  for n in members:
   assert n.startswith(PREFIX)and '..'not in Path(n).parts
   assert z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  z.extractall(D)
 E=D/NAME
 run(['sh','tools/check-field.sh'],E)
 frozen()
 summary={'version':V,'delivery':'SOURCE_ONLY','bytes':Z.stat().st_size,'members':len(members),'sha256':sha(Z),'CRC':'PASS','all_members_identical':'PASS','extracted_focused64_build_and_run':'PASS','game_rebuild':False,'i686_full_regression_GL_hardware':'NOT_RUN; deferred to a control release','game_binaries_in_archive':False,'prior_pruned_corpora':'NOT included; use their preserved original Drive archives'}
 write(Q/'source-package50.json',summary)
 recovery=f'''# Recuperación de fuentes050

Archivo: `{Z.name}` — {Z.stat().st_size}bytes.
SHA256: `{sha(Z)}`.

**No es una nueva entrega ejecutable.** Los binarios locales y la última entrega jugable siguen048. Este archivo incluye fuentes/tests/exportadores/originales/recursos activos y el corpus de ensamblado de superficies050. No contiene binarios ni corpus históricos ya podados; éstos se recuperan de sus propios respaldosDrive anteriores, intactos.

1. Cotejar `sha256sum -c {NAME}.sha256`. Extraer en directorio nuevo; no sobrescribir partidas personales.
2. QAenfocado: `sh tools/check-field.sh`. Sólo compila field-tests64, sinSDL/App. Se probó también desde extracción. No ejecutar release48/finish48 ni cierres anteriores.
3. En un punto de control futuro, reconstruir juego y ejecutar integración/arquitecturas completas. Este respaldo no certifica050 en hardware ni32bits.
4. Tras poda, recuperar el corpus con `python3 tools/restore-pruned.py /ruta/{Z.name} --manifest qa/pruned50.json`. El manifiesto está también en la verificación externa. Si sólo existe el ZIP, qa/cleanup-plan50.json contiene paths/bytes/SHA: usar archive.name={Z.name}, archive.sha256={sha(Z)}, archive.member_prefix={PREFIX}, recoverable del plan. Un ZIP no contiene su propia huella final.
5. Regenerar corpus: `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_field.cjs`. Node/canvas son sólo herramientas de desarrollo.

No viajes, mapaUI, estado multisistema o encuentros nuevos instalados en App. Guardado24 sin cambios. La evidencia final está fuera del ZIP en qa/closure50.json y documentos externos. No se inventan recibos de acciones posteriores dentro del archivo.
'''
 (O/(NAME+'-recovery.md')).write_text(recovery)
 print('SOURCE_PACKAGE50_PASS=1',json.dumps(summary),flush=True)

def clean():
 assert not(Q/'cleanup-result50.json').exists(),'Do not repeat cleanup'
 b=backup(['zip','sha256','recovery']);frozen();assert sha(Z)==load('source-package50.json')['sha256']
 items=load('cleanup-plan50.json')['recoverable']
 with zipfile.ZipFile(Z)as z:
  for a in items:
   p=R/a['path'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and p.read_bytes()==z.read(PREFIX+a['path'])
  for a in items:(R/a['path']).unlink()
 manifest={'archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'member_prefix':PREFIX,'drive_id':b['files']['zip']['id']},'recoverable':items}
 write(Q/'pruned50.json',manifest)
 run(['python3','tools/restore-pruned.py',str(Z),'--manifest','qa/pruned50.json'])
 run(['./bin/field-tests'])
 for a in items:
  assert sha(R/a['path'])==a['sha256'];(R/a['path']).unlink()
 removed=[]
 for p in [R/'bin/field-tests',Q/'sanitizer50',Q/'extracted50',Q/'oracle-reexport50',R/'node_modules']:
  if not p.exists():continue
  size=sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size
  removed.append({'path':str(p.relative_to(R)),'bytes':size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen()
 summary={'recoverables_removed':len(items),'recoverable_bytes':sum(a['bytes']for a in items),'scratch_removed':removed,'scratch_bytes':sum(a['bytes']for a in removed),'restore_probe':'source050ZIP -> one field corpus -> focused64 PASS -> reprune','game_binaries':'both048 SHA unchanged; never rebuilt','frozen_sources_originals_assets':'PASS','scope':'no game/GL/historical/i686/hardware tests this round'}
 write(Q/'cleanup-result50.json',summary)
 proof={'version':V,'status':'FOCUSED_SOURCE_AND_CLEANUP_PASS','archive':load('source-package50.json'),'runtime':load('runtime-retained50.json'),'oracle':load('oracle50.json'),'coverage':load('../reference/field-1.6.7/manifest.json'),'cleanup':summary,'recovery_manifest':manifest,'first3_backups':b['files'],'later_receipts':'recorded subsequently in qa/closure50.json; not inside this immutable external file'}
 write(O/(NAME+'-verification.json'),proof)
 acta=f'''# Voyager Native — ronda050 de fuentes

## Implementado

- Ensamblado nativo de superficie de catálogo, respetando el orden original: Selene → desembarco/pasarela → puesto → roster → iolita → termoxita → grupos de pradera → vigilancia.
- Geometría determinista de Selene y veta de cristal inicial; sin consola, servicio o escena nuevos.
- Iolita: grado/cantidad/cupo originales, cuotas ampliadas, exclusiones de nave/spawn/puesto/raíces, colocación y consulta de facetas.
- Termoxita de catálogo caliente con respeto de las columnas de iolita; facetas y matrices previas.
- Cupos×5 de fortaleza por familia/zona con tope15; orden/ids de drones y ruedas conservados. Puestos dormidos según riesgo y vigilancia real sobre suelo ya editado.
- Construcción por valor de una superficie fresca, sin punteros a la partida. Grupos y rebaños de pradera existentes; no completa aves u otros subsistemas de fauna.

**No activa viajes, visitas, Selene jugable, minería de iolita en App ni encuentros nuevos en partidas locales.** No incluye homeHosts/reserva física de vestigios ni carga de excavaciones/roster entre visitas. Es preparación de superficie nueva, no una migración o un cargador. Guardado24, main, fuentes anteriores y binarios048 intactos.

## QA enfocado

**48sistemas /456cuerpos /33.576.192tiles**,24emplazamientosSelene,176puestos (43dormidos),65cuerposfortaleza,2.962actores iniciales (incluyen15vigilancias de pradera),4.488vetas de iolita y2.438de termoxita,57grupos de rebaño y95cuerpos ampliados. **10.820consultas de facetas** incluyendo bordes, costura y mineral retirado.

CPU64: **34.361.819comprobaciones**, error máximo9,09495e-13 en el corpus. Campos discretos exactos. ASan/UBSan del núcleo **PASS**. Dos exportaciones del original sin modificar idénticas. CRC/todos los miembros y compilación/prueba enfocada desde extracción **PASS**. Recuperación real del corpus y nueva prueba64 antes de repoda aprobadas.

Sin recompilar el juego, sin cadena histórica, App/GL,32bits ni hardware050. Se difieren a un control de integración. Hardware positivo reportado por el usuario sólo para0.46; sin cifras inventadas.

## Respaldo y limpieza

`{Z.name}` — {Z.stat().st_size}bytes.
SHA256: `{sha(Z)}`.

Fuentes/originales/recursos/tests/corpus050, sin ejecutables ni corpus históricos ya podados. Respaldos anteriores enDrive intactos. ZIP/SHA/recuperación cotejados conGETindependiente de metadatos frente a tamaño/MD5 locales antes de podar. Temporales retirados y ambos binarios048 preservados. Acta/verificación se cotejan después; autoridad final qa/closure50.json. Contrato: reference/FIELD-ASSEMBLY-1.6.7.md.

SóloPC Linuxi686/SDL2/OpenGL1.4 objetivo. Sin navegador/JS de ejecución, shaders/FBO, táctil o multijugador. Environment/env_gear pasivo sin dañoHP inventado. Sin nueva garantía de migración/ABI; no reestima avance global.
'''
 (O/(NAME+'.md')).write_text(acta)
 print('SOURCE_CLEANUP50_PASS=1',flush=True)

def close():
 assert not(Q/'closure50.json').exists(),'Already closed'
 b=backup(['zip','sha256','recovery','acta','verification']);frozen()
 assert 'SOURCE_CLEANUP50_PASS=1'in(Q/'post-cleanup50.log').read_text()
 result={'version':V,'status':'CLOSED_SOURCE_ROUND','game_binary_version':'0.48.0','game_rebuild':False,'QA':'focused64 + ASanUBSan new CPU + extraction focused64 + restore probe; no full historical/GL/i686/hardware tests','archive':load('source-package50.json'),'backup':b,'cleanup':load('cleanup-result50.json'),'own_temporary_zip_removed_bytes':Z.stat().st_size}
 Z.unlink();write(Q/'closure50.json',result);print('CLOSED_SOURCE50_PASS=1')
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','clean','close'}
 {'pack':pack,'clean':clean,'close':close}[sys.argv[1]]()
