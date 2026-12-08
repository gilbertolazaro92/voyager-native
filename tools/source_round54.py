#!/usr/bin/env python3
"""Fast source-only054 gates. Never builds the game or deletes remote/history/save files.
pack -> uploadZIP/SHA/recovery + independentGET receipts -> clean -> uploadacta/proof + GET -> close.
"""
from pathlib import Path
import hashlib,json,os,shutil,subprocess,sys,zipfile
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas'
V='0.54.0';NAME=f'voyager-native-{V}-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
PARENT='15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def run(c,cwd=R):subprocess.run(c,cwd=cwd,check=True)
def retained():
 b=load('baseline54.json');changed=[]
 for p,h in b.items():
  if not(R/p).is_file()or sha(R/p)!=h:changed.append(p)
 assert not changed,changed
 for p,h in load('runtime48.json')['executables'].items():assert sha(R/p)==h['sha256'],p
 return changed

def frozen():
 for p,h in load('frozen54.json').items():assert (R/p).is_file()and sha(R/p)==h,p
 retained()

def backup(keys):
 b=load('backup54.json')
 for k in keys:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[PARENT]and not a['trashed']
  assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 return b

def pack():
 assert not Z.exists(),'Do not overwrite an existing source archive'
 assert 'FOCUSED_54_PASS=1'in(Q/'focused54.log').read_text()
 assert 'SANITIZERS_54_PASS=1'in(Q/'sanitizer54.log').read_text()
 assert load('oracle54.json')['status']=='BYTE_IDENTICAL'
 changed=retained()
 write(Q/'runtime-retained54.json',{'source_version':V,'game_binary_version':'0.48.0','game_compilation_this_round':False,'App_main_originals_assets':'UNCHANGED from closed048','retained_executables':load('runtime48.json')['executables'],'previous_changed_development_files':changed,'runtime_source_change':'NONE; all previous native sources unchanged from closed053','tests':'focused64; ASanUBSan new CPU; NO game/GL/full regression/i686/hardware validation054'})
 corpus=[{'path':str(p.relative_to(R)),'bytes':p.stat().st_size,'sha256':sha(p)}for p in sorted((R/'reference/watch-1.6.7').glob('*.gz'))]
 assert len(corpus)==2
 write(Q/'cleanup-plan54.json',{'recoverable':corpus,'policy':'only after own source054 remote ZIP/SHA/recovery independent metadata GET compared to local MD5/size; no historical deletion'})
 paths=[]
 for root in ['src','tests','tools','assets','reference']:
  paths += [p for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and (p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 qa_names={'delivery-mode.json','baseline54.json','oracle54.json','runtime-retained54.json','cleanup-plan54.json','focused54.log','sanitizer54.log','build54.log','sanitizer-build54.log','oracle54.log','oracle-reexport54.log'}
 qa_names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned','runtime48'))}
 paths += [Q/n for n in sorted(qa_names)if(Q/n).is_file()]
 corpus_names={a['path']for a in corpus}
 freeze={str(p.relative_to(R)):sha(p)for p in paths if str(p.relative_to(R))not in corpus_names and p.parts[len(R.parts)]!='qa'}
 write(Q/'frozen54.json',freeze);paths.append(Q/'frozen54.json')
 O.mkdir(exist_ok=True)
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):
   assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 D=Q/'extracted54';assert not D.exists()
 with zipfile.ZipFile(Z)as z:
  members=z.namelist();assert not any(n.startswith(PREFIX+'bin/')for n in members)
  for n in members:
   assert n.startswith(PREFIX)and '..'not in Path(n).parts
   assert z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  z.extractall(D)
 E=D/NAME
 run(['sh','tools/check-watch.sh'],E)
 frozen()
 summary={'version':V,'delivery':'SOURCE_ONLY','bytes':Z.stat().st_size,'members':len(members),'sha256':sha(Z),'CRC':'PASS','all_members_identical':'PASS','extracted_focused64_build_and_run':'PASS','game_rebuild':False,'i686_full_regression_GL_hardware':'NOT_RUN; deferred to a control release','game_binaries_in_archive':False,'prior_pruned_corpora':'NOT included; use their preserved original Drive archives'}
 write(Q/'source-package54.json',summary)
 recovery=f'''# Recuperación de fuentes054

Archivo: `{Z.name}` — {Z.stat().st_size}bytes.
SHA256: `{sha(Z)}`.

**No es una nueva entrega ejecutable.** Los binarios locales y la última entrega jugable siguen048. Este archivo incluye fuentes/tests/exportadores/originales/recursos activos y los corpus de vigilancia054. No contiene binarios ni corpus históricos ya podados; éstos se recuperan de sus propios respaldosDrive anteriores, intactos.

1. Cotejar `sha256sum -c {NAME}.sha256`. Extraer en directorio nuevo; no sobrescribir partidas personales.
2. QAenfocado: `sh tools/check-watch.sh`. Sólo compila watch-tests64, sinSDL/App. Se probó también desde extracción. No ejecutar release48/finish48 ni cierres anteriores.
3. En un punto de control futuro, reconstruir juego y ejecutar integración/arquitecturas completas. Este respaldo no certifica054 en hardware ni32bits.
4. Tras poda, recuperar el corpus con `python3 tools/restore-pruned.py /ruta/{Z.name} --manifest qa/pruned54.json`. El manifiesto está también en la verificación externa. Si sólo existe el ZIP, qa/cleanup-plan54.json contiene paths/bytes/SHA: usar archive.name={Z.name}, archive.sha256={sha(Z)}, archive.member_prefix={PREFIX}, recoverable del plan. Un ZIP no contiene su propia huella final.
5. Regenerar corpus: `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_watch.cjs`. Node/canvas son sólo herramientas de desarrollo.

No interiores/combate de custodios, miraPC, arte/HUD/audio, viajes o estado multisistema nuevos instalados en App. Guardado24 sin cambios. La evidencia final está fuera del ZIP en qa/closure54.json y documentos externos. No se inventan recibos de acciones posteriores dentro del archivo.
'''
 (O/(NAME+'-recovery.md')).write_text(recovery)
 print('SOURCE_PACKAGE54_PASS=1',json.dumps(summary),flush=True)

def clean():
 assert not(Q/'cleanup-result54.json').exists(),'Do not repeat cleanup'
 b=backup(['zip','sha256','recovery']);frozen();assert sha(Z)==load('source-package54.json')['sha256']
 items=load('cleanup-plan54.json')['recoverable']
 with zipfile.ZipFile(Z)as z:
  for a in items:
   p=R/a['path'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and p.read_bytes()==z.read(PREFIX+a['path'])
  for a in items:(R/a['path']).unlink()
 manifest={'archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'member_prefix':PREFIX,'drive_id':b['files']['zip']['id']},'recoverable':items}
 write(Q/'pruned54.json',manifest)
 run(['python3','tools/restore-pruned.py',str(Z),'--manifest','qa/pruned54.json'])
 run(['./bin/watch-tests'])
 for a in items:
  assert sha(R/a['path'])==a['sha256'];(R/a['path']).unlink()
 removed=[]
 for p in [R/'bin/watch-tests',Q/'sanitizer54',Q/'extracted54',Q/'oracle-reexport54',R/'node_modules',R/'tools/__pycache__/source_round54.cpython-313.pyc']:
  if not p.exists():continue
  size=sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size
  removed.append({'path':str(p.relative_to(R)),'bytes':size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen()
 summary={'recoverables_removed':len(items),'recoverable_bytes':sum(a['bytes']for a in items),'scratch_removed':removed,'scratch_bytes':sum(a['bytes']for a in removed),'restore_probe':'source054ZIP -> two watch corpora -> focused64 PASS -> reprune','game_binaries':'both048 SHA unchanged; never rebuilt','frozen_sources_originals_assets':'PASS','scope':'no game/GL/historical/i686/hardware tests this round'}
 write(Q/'cleanup-result54.json',summary)
 proof={'version':V,'status':'FOCUSED_SOURCE_AND_CLEANUP_PASS','archive':load('source-package54.json'),'runtime':load('runtime-retained54.json'),'oracle':load('oracle54.json'),'coverage':load('../reference/watch-1.6.7/manifest.json'),'cleanup':summary,'recovery_manifest':manifest,'first3_backups':b['files'],'later_receipts':'recorded subsequently in qa/closure54.json; not inside this immutable external file'}
 write(O/(NAME+'-verification.json'),proof)
 acta=f'''# Voyager Native — ronda054 de fuentes

## Implementado

- Vigilancia interior de cuatro familias: riel/pose de persecución, aviso, marca fija y pulso con alcance/encuadre reales; puertas reales a25 como refugio, no cofres ni laterales vacíos.
- Disparos y primer contacto segmento/elipse sin envolver la sala, impactos/pose/daño3; calor/cadencia/bloqueo/soltar con cap8..64 mediante estado de herramienta explícito, sin instalar mejoras o taller.
- Escudo/vida/gracia/aboard y prioridad de señales de impacto como eventos de datos; no audio real ni regeneración/retorno letal nuevos.
- Caída normal o triple chatarra por llamada externa de diálogo, hierro/cobre originales; demora0.36 y recogida parcial con capacidad/favoritos, sin pérdida de sobrantes. No implementa contraseñas o diálogo.

**La mira, mano/boca y dirección son entradas explícitas.** El oráculo las calcula con las funciones originales; no acredita cálculo nativo de sight ni integración de controlesPC. No guardOf/gestión de interiores, dibujo/audio real, escenas visitables, viajes o IO de ranuras ni activación nueva en App. Runtime por dueño/sala; el futuro adaptador debe resolver correctamente al custodio y reiniciar al cambiar de interior. Guardado24, main, fuentes previos/originales/recursos y ambos binarios048 intactos. No se recompiló el juego.

## Límite original conservado

En salas de400, la persecución puede llevar la pose a360, pero newWatch la recorta a336 al restaurar; también puede descartar restos que sólo quedaban próximos a la pose anterior. Se compara contra la restauración original, **sin prometer roundtrip sin pérdidas ni corregir silenciosamente el comportamiento heredado**. La protección de breakWatch ante duplicados sólo es del mismo instante burst.t===0, no idempotencia global.

## QA enfocado

Doble exportación byteidéntica del original intacto.72secuencias×220pasos y20casos de caída/diálogo;15.940pasos totales comparando estado/eventos,416pasos con impacto,162con daño al traje/escudo y recogidas con resto parcial. Fixtures mecánicos explícitos, no visitas jugables. Error numérico máximo efectivo en el resultado siguiente, enteros/recursos exactos.

```text
{next(line for line in (Q/'focused54.log').read_text().splitlines() if line.startswith('WATCH54_PASS'))}
```

ASan/UBSan **PASS**. CRC/todos los miembros idénticos, compilación/pruebaCPU64 desde extracción del ZIP y restauración real de2corpus→retest→repoda **PASS**.

Sin recompilación de juego, regresión histórica, App/GL,32bits ni hardware054; diferidos al control de integración. El reporte positivo del usuario en hardware corresponde sólo a0.46, sin métricas inventadas ni extensión automática a054.

## Respaldo

`{Z.name}` — {Z.stat().st_size}bytes.
SHA256: `{sha(Z)}`.

Fuentes/originales/recursos/tests/corpus054 sin ejecutables ni corpus históricos podados; los históricos siguen en sus respaldosDrive propios, intactos. ZIP/SHA/recuperación cotejados medianteGET independiente de metadatos frente a tamaño/MD5/parent/no papelera locales antes de podar. Temporales propios retirados y binarios048 preservados. Acta/verificación se cotejan después; autoridad final qa/closure54.json. Contrato reference/WATCH-1.6.7.md.

SóloPC Linuxi686/SDL2/OpenGL1.4 objetivo; sin navegador/JSruntime/shaders/FBO/táctil/multijugador. Environment/env_gear pasivo, sin dañoHP ambiental inventado/tallergratis. Sin nueva garantía de migración/ABI ni reestimación de avance global.
'''
 (O/(NAME+'.md')).write_text(acta)
 print('SOURCE_CLEANUP54_PASS=1',flush=True)

def close():
 assert not(Q/'closure54.json').exists(),'Already closed'
 b=backup(['zip','sha256','recovery','acta','verification']);frozen()
 assert 'SOURCE_CLEANUP54_PASS=1'in(Q/'post-cleanup54.log').read_text()
 result={'version':V,'status':'CLOSED_SOURCE_ROUND','game_binary_version':'0.48.0','game_rebuild':False,'QA':'focused64 + ASanUBSan new CPU + extraction focused64 + restore probe; no full historical/GL/i686/hardware tests','archive':load('source-package54.json'),'backup':b,'cleanup':load('cleanup-result54.json'),'own_temporary_zip_removed_bytes':Z.stat().st_size}
 Z.unlink();write(Q/'closure54.json',result);print('CLOSED_SOURCE54_PASS=1')
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','clean','close'}
 {'pack':pack,'clean':clean,'close':close}[sys.argv[1]]()
