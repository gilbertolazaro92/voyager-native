#!/usr/bin/env python3
"""047 cleanup/closure gates. Cloud upload and independent GET receipts are supplied separately.
Never deletes user saves or remote files. Refuses to run without the own047 verified backup.
"""
from pathlib import Path
import hashlib,json,subprocess,shutil,os,zipfile,sys
R=Path(__file__).resolve().parents[1];O=R.parent/'entregas';V='0.47.0';Z=O/f'voyager-native-{V}.zip';P=f'voyager-native-{V}/';Q=R/'qa'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def load(n):return json.loads((Q/n).read_text())
def frozen():
 for p,h in load('frozen47.json').items():assert (R/p).is_file()and sha(R/p)==h,p
 for p,h in load('runtime-unchanged47.json')['executables'].items():assert sha(R/p)==h['sha256'],p

def backup(keys):
 b=load('backup47.json')
 for k in keys:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and not a['trashed']and a['parents']==['15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8'],k
  assert p.stat().st_size==a['bytes']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5']and sha(p)==a['sha256'],k
 return b

def smoke():
 env=os.environ.copy();env.update(MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true')
 root=Q/'post-smoke47';root.mkdir();env.update(XDG_DATA_HOME=str(root),XDG_CONFIG_HOME=str(root))
 try:
  for suffix in ['', '-i686']:
   for args in [['--game','--planet-type','normal','--planet-seed','12346'],['--game','--planet-type','garden','--planet-seed','4','--planet-extra','192'],['--game','--planet-type','scorched','--planet-seed','27'],['--game','--planet-type','frozen','--planet-seed','0'],['--start-page','intro']]:
    r=subprocess.run(['xvfb-run','-a','./bin/voyager-native'+suffix,'--frames','3',*args],cwd=R,env=env,capture_output=True,text=True,check=True)
    print(r.stdout,flush=True);assert 'FRAMES=3 MINED=0 GL_ERRORS=0'in r.stdout
    if '--game'in args:assert 'GAME_INITIALIZED=1'in r.stdout
 finally:shutil.rmtree(root)

def clean():
 assert not (Q/'cleanup-result47.json').exists(),'Cleanup already performed; do not repeat'
 b=backup(['zip','sha256','recovery']);frozen();archive=load('package-final47.json');assert archive['sha256']==sha(Z)
 items=load('cleanup-plan47.json')['recoverable']
 with zipfile.ZipFile(Z)as z:
  assert z.testzip()is None
  for a in items:
   p=R/a['path'];d=z.read(P+a['path']);assert len(d)==a['bytes']and hashlib.sha256(d).hexdigest()==a['sha256']and p.read_bytes()==d,a['path']
  for a in items:(R/a['path']).unlink()
 manifest={'archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'member_prefix':P,'drive_id':b['files']['zip']['id']},'recoverable':items}
 write(Q/'pruned47.json',manifest)
 subprocess.run(['python3','tools/restore-pruned.py',str(Z),'--manifest','qa/pruned47.json','--prefix','reference/meadow-watch-1.6.7/'],cwd=R,check=True)
 for suffix in ['', '-i686']:subprocess.run(['./bin/meadow-watch-tests'+suffix],cwd=R,check=True)
 for a in items:
  p=R/a['path']
  if p.exists():assert sha(p)==a['sha256'];p.unlink()
 removed=[]
 def rm(p):
  if not p.exists():return
  size=sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size
  removed.append({'path':str(p.relative_to(R.parent)),'bytes':size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 for p in list((R/'bin').iterdir()):
  if p.name not in {'voyager-native','voyager-native-i686'}:rm(p)
 for p in list(Q.iterdir()):
  if p.is_dir()and ('interactive'in p.name or p.name in {'extracted47','oracle-reexport47','sanitizer47'}):rm(p)
  elif p.is_file()and p.suffix.lower()in {'.bmp','.png'}:rm(p)
 for p in [R/'node_modules',R.parent/'.npm',R.parent/'.cache',R.parent/'google_drive/voyager-native-0.46.0.zip']:rm(p)
 frozen();subprocess.run(['make','-q','all'],cwd=R,check=True);subprocess.run(['make','-q','ARCH=i686','all'],cwd=R,check=True);smoke();frozen()
 summary={'recoverables_removed':len(items),'recoverable_bytes':sum(a['bytes']for a in items),'scratch_removed':removed,'scratch_bytes':sum(a['bytes']for a in removed),'restore_probe':'own047 ZIP -> 3watch corpus -> CPU32/64 PASS -> reprune','post_cleanup':'10GLsmokes GL0, make-q32/64, frozen sources/runtime SHA PASS','backup_before_deletion':'own047 ZIP/SHA/recovery independent GET size/md5/parent/nottrashed PASS','remaining_executables':sorted(p.name for p in (R/'bin').iterdir())}
 write(Q/'cleanup-result47.json',summary)
 proof={'version':V,'status':'TECHNICAL_AND_CLEANUP_PASS','post_upload_receipts':'qa/closure47.json records subsequent independent GETs; this immutable external document cannot contain its own later GET receipt','save_format':24,'scope':'staged native risk/watch backend; NO new playable encounters','archive':archive,'runtime':load('runtime-unchanged47.json'),'development':load('development47.json'),'oracle':load('oracle47.json'),'protected':load('protected47.json'),'cleanup':summary,'recovery_manifest':manifest,'first3_backups':b['files']}
 write(O/f'voyager-native-{V}-verification.json',proof)
 acta=f'''# Voyager Native 0.47.0 — ronda 047

## Resultado

Núcleo preparatorio original de asignación de riesgo y vigilancia de pradera: selección física con suelo/bioma/distancias/línea libre, lectura potencial o confirmada y construcción de drones/R-1 con la IA existente.

**No hay un nuevo encuentro jugable en esta entrega.** Se corrigió el alcance anunciado al comprobar que el inicio original siempre es peligro0. No se inventó riesgo1 para jardines locales. Falta la identidad real de catálogo/visita antes de integrar y guardar este roster. Juego 046, controles, arte y formato 24 permanecen iguales; los dos ejecutables son BYTE_IDENTICAL a 046. Esta versión identifica el nuevo hito de fuentes/pruebas, no un cambio jugable oculto.

## Comprobación

- **2.300 repartos de riesgo**, incluidos 1.024 catálogos originales y variaciones/bordes.
- **3.952 sondeos y 444 planes originales:** 201 ruedas y 243 drones; 72 variantes positivas naturales y 372 en escenarios sintéticos. No son 444 planetas distintos.
- **14.560 filas de movimiento y 267.456 comprobaciones CPU** por arquitectura (32/64 bits). Error máximo: 9,09495e-13.
- Frontera negativa App: 18 comprobaciones y 3 fotogramas GL por arquitectura; sin patrullas al crear, avanzar o cargar los jardines ensayados.
- Cadena enfocada 034–047 **PASS**, SDL/GL reales de QA y ASan/UBSan del núcleo y App **PASS**.
- Oráculo reexportado independientemente **BYTE_IDENTICAL**; 328 archivos previos de código de ejecución, originales y recursos activos intactos.
- ZIP: CRC, todos los miembros idénticos y reconstrucción i686 **BYTE_IDENTICAL** desde la extracción; CPU/App i686 y 10 arranques gráficos sin errores GL **PASS**.
- Limpieza posterior a tres cotejos remotos independientes: 175 archivos recuperables, binarios de pruebas, cachés, Node, capturas y temporales retirados. Recuperación real del corpus 047 comprobada en CPU 32/64 y 10 arranques gráficos posteriores sin errores GL. Se conservan los dos ejecutables del juego. No se borraron partidas personales ni respaldos históricos de Drive.

## Archivo

`{Z.name}` — {archive['bytes']}bytes.

SHA256: `{archive['sha256']}`.

Fuentes y contrato: `reference/MEADOW-WATCH-1.6.7.md`. Evidencias: `qa/final47.log`, `qa/package-final47.json`, acta de verificación externa. Recuperación: `voyager-native-{V}-recovery.md`. El cierre local final sólo se emite tras cotejar además el acta y la verificación enDrive; los recibos posteriores alZIP no se presentan como si estuvieran dentro de él.

## Límites

Sólo PC: ratón, teclado y mando. Sin nuevo catálogo, viaje, fortalezas o vuelo. Environment/env_gear conserva su telemetría pasiva; no se añadió daño de salud ambiental. No se afirma paridad global Canvas/WebAudio, nuevas garantías de migración ni medición física de Atom N270/GMA950 o ABI de Void. Avance global orientativo: 10–15%, sin reestimar por cantidad de pruebas.
'''
 (O/f'voyager-native-{V}.md').write_text(acta)
 print('POST_CLEANUP47_PASS=1',flush=True)

def close():
 assert not (Q/'closure47.json').exists(),'Already closed'
 b=backup(['zip','sha256','recovery','acta','verification']);frozen();assert 'POST_CLEANUP47_PASS=1'in (Q/'post-cleanup47.log').read_text()
 s={'version':V,'save_format':24,'status':'CLOSED','scope':'native prerequisite only; no new playable encounter','technical':'FULL47_PASS; RELEASE47_PASS; POST_CLEANUP47_PASS','archive':load('package-final47.json'),'backup':b,'cleanup':load('cleanup-result47.json'),'temporary_own_zip_removed_bytes':Z.stat().st_size,'remaining_executables':sorted(p.name for p in (R/'bin').iterdir())}
 Z.unlink();write(Q/'closure47.json',s);write(Q/'progress47.json',{'status':'CLOSED','authority':'qa/closure47.json'});print('CLOSED47_PASS=1')
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'clean','close'}
 (clean if sys.argv[1]=='clean'else close)()
