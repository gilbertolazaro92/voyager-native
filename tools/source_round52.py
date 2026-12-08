#!/usr/bin/env python3
"""Fast source-only052 gates. Never builds the game or deletes remote/history/save files.
pack -> uploadZIP/SHA/recovery + independentGET receipts -> clean -> uploadacta/proof + GET -> close.
"""
from pathlib import Path
import hashlib,json,os,shutil,subprocess,sys,zipfile
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas'
V='0.52.0';NAME=f'voyager-native-{V}-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
PARENT='15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def run(c,cwd=R):subprocess.run(c,cwd=cwd,check=True)
def retained():
 b=load('baseline52.json');changed=[]
 for p,h in b.items():
  if not(R/p).is_file()or sha(R/p)!=h:changed.append(p)
 assert not changed,changed
 for p,h in load('runtime48.json')['executables'].items():assert sha(R/p)==h['sha256'],p
 return changed

def frozen():
 for p,h in load('frozen52.json').items():assert (R/p).is_file()and sha(R/p)==h,p
 retained()

def backup(keys):
 b=load('backup52.json')
 for k in keys:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[PARENT]and not a['trashed']
  assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 return b

def pack():
 assert not Z.exists(),'Do not overwrite an existing source archive'
 assert 'FOCUSED_52_PASS=1'in(Q/'focused52.log').read_text()
 assert 'SANITIZERS_52_PASS=1'in(Q/'sanitizer52.log').read_text()
 assert load('oracle52.json')['status']=='BYTE_IDENTICAL'
 changed=retained()
 write(Q/'runtime-retained52.json',{'source_version':V,'game_binary_version':'0.48.0','game_compilation_this_round':False,'App_main_originals_assets':'UNCHANGED from closed048','retained_executables':load('runtime48.json')['executables'],'previous_changed_development_files':changed,'runtime_source_change':'NONE; all previous native sources unchanged from closed051','tests':'focused64; ASanUBSan new CPU; NO game/GL/full regression/i686/hardware validation052'})
 corpus=[{'path':str(p.relative_to(R)),'bytes':p.stat().st_size,'sha256':sha(p)}for p in sorted((R/'reference/beacon-1.6.7').glob('*.gz'))]
 assert len(corpus)==4
 write(Q/'cleanup-plan52.json',{'recoverable':corpus,'policy':'only after own source052 remote ZIP/SHA/recovery independent metadata GET compared to local MD5/size; no historical deletion'})
 paths=[]
 for root in ['src','tests','tools','assets','reference']:
  paths += [p for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and (p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 qa_names={'delivery-mode.json','baseline52.json','oracle52.json','runtime-retained52.json','cleanup-plan52.json','focused52.log','sanitizer52.log','build52.log','sanitizer-build52.log','oracle52.log','oracle-reexport52.log'}
 qa_names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned','runtime48'))}
 paths += [Q/n for n in sorted(qa_names)if(Q/n).is_file()]
 corpus_names={a['path']for a in corpus}
 freeze={str(p.relative_to(R)):sha(p)for p in paths if str(p.relative_to(R))not in corpus_names and p.parts[len(R.parts)]!='qa'}
 write(Q/'frozen52.json',freeze);paths.append(Q/'frozen52.json')
 O.mkdir(exist_ok=True)
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):
   assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 D=Q/'extracted52';assert not D.exists()
 with zipfile.ZipFile(Z)as z:
  members=z.namelist();assert not any(n.startswith(PREFIX+'bin/')for n in members)
  for n in members:
   assert n.startswith(PREFIX)and '..'not in Path(n).parts
   assert z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  z.extractall(D)
 E=D/NAME
 run(['sh','tools/check-beacon.sh'],E)
 frozen()
 summary={'version':V,'delivery':'SOURCE_ONLY','bytes':Z.stat().st_size,'members':len(members),'sha256':sha(Z),'CRC':'PASS','all_members_identical':'PASS','extracted_focused64_build_and_run':'PASS','game_rebuild':False,'i686_full_regression_GL_hardware':'NOT_RUN; deferred to a control release','game_binaries_in_archive':False,'prior_pruned_corpora':'NOT included; use their preserved original Drive archives'}
 write(Q/'source-package52.json',summary)
 recovery=f'''# Recuperación de fuentes052

Archivo: `{Z.name}` — {Z.stat().st_size}bytes.
SHA256: `{sha(Z)}`.

**No es una nueva entrega ejecutable.** Los binarios locales y la última entrega jugable siguen048. Este archivo incluye fuentes/tests/exportadores/originales/recursos activos y los corpus de baliza052. No contiene binarios ni corpus históricos ya podados; éstos se recuperan de sus propios respaldosDrive anteriores, intactos.

1. Cotejar `sha256sum -c {NAME}.sha256`. Extraer en directorio nuevo; no sobrescribir partidas personales.
2. QAenfocado: `sh tools/check-beacon.sh`. Sólo compila beacon-tests64, sinSDL/App. Se probó también desde extracción. No ejecutar release48/finish48 ni cierres anteriores.
3. En un punto de control futuro, reconstruir juego y ejecutar integración/arquitecturas completas. Este respaldo no certifica052 en hardware ni32bits.
4. Tras poda, recuperar el corpus con `python3 tools/restore-pruned.py /ruta/{Z.name} --manifest qa/pruned52.json`. El manifiesto está también en la verificación externa. Si sólo existe el ZIP, qa/cleanup-plan52.json contiene paths/bytes/SHA: usar archive.name={Z.name}, archive.sha256={sha(Z)}, archive.member_prefix={PREFIX}, recoverable del plan. Un ZIP no contiene su propia huella final.
5. Regenerar corpus: `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_beacon.cjs`. Node/canvas son sólo herramientas de desarrollo.

No baliza/arte/HUD/audio, viajes, mapaUI o estado multisistema nuevos instalados en App. Guardado24 sin cambios. La evidencia final está fuera del ZIP en qa/closure52.json y documentos externos. No se inventan recibos de acciones posteriores dentro del archivo.
'''
 (O/(NAME+'-recovery.md')).write_text(recovery)
 print('SOURCE_PACKAGE52_PASS=1',json.dumps(summary),flush=True)

def clean():
 assert not(Q/'cleanup-result52.json').exists(),'Do not repeat cleanup'
 b=backup(['zip','sha256','recovery']);frozen();assert sha(Z)==load('source-package52.json')['sha256']
 items=load('cleanup-plan52.json')['recoverable']
 with zipfile.ZipFile(Z)as z:
  for a in items:
   p=R/a['path'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and p.read_bytes()==z.read(PREFIX+a['path'])
  for a in items:(R/a['path']).unlink()
 manifest={'archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'member_prefix':PREFIX,'drive_id':b['files']['zip']['id']},'recoverable':items}
 write(Q/'pruned52.json',manifest)
 run(['python3','tools/restore-pruned.py',str(Z),'--manifest','qa/pruned52.json'])
 run(['./bin/beacon-tests'])
 for a in items:
  assert sha(R/a['path'])==a['sha256'];(R/a['path']).unlink()
 removed=[]
 for p in [R/'bin/beacon-tests',Q/'sanitizer52',Q/'extracted52',Q/'oracle-reexport52',R/'node_modules',R/'tools/__pycache__/source_round52.cpython-313.pyc']:
  if not p.exists():continue
  size=sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size
  removed.append({'path':str(p.relative_to(R)),'bytes':size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen()
 summary={'recoverables_removed':len(items),'recoverable_bytes':sum(a['bytes']for a in items),'scratch_removed':removed,'scratch_bytes':sum(a['bytes']for a in removed),'restore_probe':'source052ZIP -> four beacon corpora -> focused64 PASS -> reprune','game_binaries':'both048 SHA unchanged; never rebuilt','frozen_sources_originals_assets':'PASS','scope':'no game/GL/historical/i686/hardware tests this round'}
 write(Q/'cleanup-result52.json',summary)
 proof={'version':V,'status':'FOCUSED_SOURCE_AND_CLEANUP_PASS','archive':load('source-package52.json'),'runtime':load('runtime-retained52.json'),'oracle':load('oracle52.json'),'coverage':load('../reference/beacon-1.6.7/manifest.json'),'cleanup':summary,'recovery_manifest':manifest,'first3_backups':b['files'],'later_receipts':'recorded subsequently in qa/closure52.json; not inside this immutable external file'}
 write(O/(NAME+'-verification.json'),proof)
 acta=f'''# Voyager Native — ronda052 de fuentes

## Implementado

- Baliza de hielo B-03: emplazamiento determinista sobre planeta frozen ampliado, exclusiones de superficie/campo/ruinas y columnas mojadas; tres pasadas de despeje para población elevada sin relajar bioma, pendiente o soporte.
- Restauración con sello estricto v1/star/seed/body/w/anclaje/estado; ausencia/registro inválido conocido no se regenera y permiso de entrada histórico respetado.
- Reserva circular, huella/apoyo, sensor descubierto mediante las dos celdas reales, cercanía y acciones field→carried→online validadas; eventos originales como datos, sin llamar HUD/audio.
- Laboratorio más próximo, rumbo de bitácora en sala correcta; registro de cielo y restauración atómica, aviso de nevada20s con latch de calma/visibilidad/altura.

**No instala balizas jugables ni arte/HUD/audio nuevo en App.** Snapshot explícito exige perfil virgen y superficie/ruinas/progreso/líquidos/placa/amarre en su orden real; esta ronda no construye visitas completas ni modifica ranuras. Guardado24, main, todos los fuentes nativos previos/originales/recursos y ambos binarios048 intactos. No se recompiló el juego.

## QA enfocado

Autoridad JS original1.6.7 intacta; doble exportación byteidéntica. Cobertura exacta en reference/beacon-1.6.7/manifest.json: {load('../reference/beacon-1.6.7/manifest.json')['bodies']} cuerpos frozen ampliados, {load('../reference/beacon-1.6.7/manifest.json')['placementCases']} escenarios de colocación/registro. Consultas geométricas, acciones reales del núcleo, clima/latch y serialización contrastados. Las poblaciones de modos18/30/31 y columnas mojadas son fixtures sintéticos explícitos; no se cuentan como visitas o poblaciones naturales. No se fuerza patrocinio de Sol en este corpus, no reemplaza QA051 de homeHosts.

```text
{next(line for line in (Q/'focused52.log').read_text().splitlines() if line.startswith('BEACON52_PASS'))}
```

ASan/UBSan del núcleo **PASS**. CRC/todos los miembros, compilación/prueba enfocada desde extracción y recuperación real de4corpus antes de repoda **PASS**.

Sin nueva compilación de juego, cadena histórica, App/GL,32bits ni hardware052; diferidos al control de integración. Validación práctica positiva del usuario sólo para0.46, sin métricas inventadas.

## Respaldo

`{Z.name}` — {Z.stat().st_size}bytes.
SHA256: `{sha(Z)}`.

Fuentes/originales/recursos/tests/corpus052, sin ejecutables ni corpus históricos ya podados; éstos siguen en sus propios respaldosDrive, intactos. ZIP/SHA/recuperación cotejados porGETindependiente de metadatos frente a tamaño/MD5 locales antes de podar. Temporales propios retirados y binarios048 preservados. Acta/verificación se cotejan después; autoridad final qa/closure52.json. Contrato: reference/BEACON-1.6.7.md.

SóloPC Linuxi686/SDL2/OpenGL1.4 objetivo; sin navegador/JSruntime/shaders/FBO/táctil/multijugador. Environment/env_gear pasivo sin dañoHP inventado/tallergratis. Sin nueva garantía de migración/ABI ni reestimación de avance global.
'''
 (O/(NAME+'.md')).write_text(acta)
 print('SOURCE_CLEANUP52_PASS=1',flush=True)

def close():
 assert not(Q/'closure52.json').exists(),'Already closed'
 b=backup(['zip','sha256','recovery','acta','verification']);frozen()
 assert 'SOURCE_CLEANUP52_PASS=1'in(Q/'post-cleanup52.log').read_text()
 result={'version':V,'status':'CLOSED_SOURCE_ROUND','game_binary_version':'0.48.0','game_rebuild':False,'QA':'focused64 + ASanUBSan new CPU + extraction focused64 + restore probe; no full historical/GL/i686/hardware tests','archive':load('source-package52.json'),'backup':b,'cleanup':load('cleanup-result52.json'),'own_temporary_zip_removed_bytes':Z.stat().st_size}
 Z.unlink();write(Q/'closure52.json',result);print('CLOSED_SOURCE52_PASS=1')
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','clean','close'}
 {'pack':pack,'clean':clean,'close':close}[sys.argv[1]]()
