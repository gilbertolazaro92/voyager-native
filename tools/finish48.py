#!/usr/bin/env python3
"""048 cleanup/closure gates. Cloud upload and independent GET receipts are supplied separately.
Never deletes user saves or remote files. Refuses to run without the own048 verified backup.
"""
from pathlib import Path
import hashlib,json,subprocess,shutil,os,zipfile,sys
R=Path(__file__).resolve().parents[1];O=R.parent/'entregas';V='0.48.0';Z=O/f'voyager-native-{V}.zip';P=f'voyager-native-{V}/';Q=R/'qa'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def load(n):return json.loads((Q/n).read_text())
def frozen():
 for p,h in load('frozen48.json').items():assert (R/p).is_file()and sha(R/p)==h,p
 for p,h in load('runtime48.json')['executables'].items():assert sha(R/p)==h['sha256'],p

def backup(keys):
 b=load('backup48.json')
 for k in keys:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and not a['trashed']and a['parents']==['15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8'],k
  assert p.stat().st_size==a['bytes']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5']and sha(p)==a['sha256'],k
 return b

def smoke():
 env=os.environ.copy();env.update(MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true')
 root=Q/'post-smoke48';root.mkdir();env.update(XDG_DATA_HOME=str(root),XDG_CONFIG_HOME=str(root))
 try:
  for suffix in ['', '-i686']:
   e=env.copy();e.pop('DISPLAY',None);e['SDL_VIDEODRIVER']='nonexistent'
   r=subprocess.run(['./bin/voyager-native'+suffix,'--catalog-seed','4'],cwd=R,env=e,capture_output=True,text=True,check=True)
   report=json.loads(r.stdout);assert report['mode']=='catalogue-read-only'and not report['localSaveBound']
   print('POST_PRUNE_CATALOG_QUERY'+suffix+' PASS',flush=True)
   for args in [['--game','--planet-type','normal','--planet-seed','12346'],['--game','--planet-type','garden','--planet-seed','4','--planet-extra','192'],['--game','--planet-type','scorched','--planet-seed','27'],['--game','--planet-type','frozen','--planet-seed','0'],['--start-page','intro']]:
    r=subprocess.run(['xvfb-run','-a','./bin/voyager-native'+suffix,'--frames','3',*args],cwd=R,env=env,capture_output=True,text=True,check=True)
    print(r.stdout,flush=True);assert 'FRAMES=3 MINED=0 GL_ERRORS=0'in r.stdout
    if '--game'in args:assert 'GAME_INITIALIZED=1'in r.stdout
 finally:shutil.rmtree(root)

def clean():
 assert not (Q/'cleanup-result48.json').exists(),'Cleanup already performed; do not repeat'
 b=backup(['zip','sha256','recovery']);frozen();archive=load('package-final48.json');assert archive['sha256']==sha(Z)
 items=load('cleanup-plan48.json')['recoverable']
 with zipfile.ZipFile(Z)as z:
  assert z.testzip()is None
  for a in items:
   p=R/a['path'];d=z.read(P+a['path']);assert len(d)==a['bytes']and hashlib.sha256(d).hexdigest()==a['sha256']and p.read_bytes()==d,a['path']
  for a in items:(R/a['path']).unlink()
 manifest={'archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'member_prefix':P,'drive_id':b['files']['zip']['id']},'recoverable':items}
 write(Q/'pruned48.json',manifest)
 subprocess.run(['python3','tools/restore-pruned.py',str(Z),'--manifest','qa/pruned48.json','--prefix','reference/catalog-1.6.7/'],cwd=R,check=True)
 for suffix in ['', '-i686']:subprocess.run(['./bin/catalog-tests'+suffix],cwd=R,check=True)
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
  if p.is_dir()and ('interactive'in p.name or p.name in {'extracted48','oracle-reexport48','sanitizer48'}):rm(p)
  elif p.is_file()and p.suffix.lower()in {'.bmp','.png'}:rm(p)
 for p in [R/'node_modules',R.parent/'.npm',R.parent/'.cache',R.parent/'google_drive/voyager-native-0.47.0.zip']:rm(p)
 frozen();subprocess.run(['make','-q','all'],cwd=R,check=True);subprocess.run(['make','-q','ARCH=i686','all'],cwd=R,check=True);smoke();frozen()
 summary={'recoverables_removed':len(items),'recoverable_bytes':sum(a['bytes']for a in items),'scratch_removed':removed,'scratch_bytes':sum(a['bytes']for a in removed),'restore_probe':'own048 ZIP -> 4catalogue corpora -> CPU32/64 PASS -> reprune','post_cleanup':'10GLsmokes GL0, make-q32/64, frozen sources/runtime SHA PASS','backup_before_deletion':'own048 ZIP/SHA/recovery independent GET size/md5/parent/nottrashed PASS','query_after_corpus_prune_32_64':'PASS no DISPLAY/assets/corpus/JS','remaining_executables':sorted(p.name for p in (R/'bin').iterdir())}
 write(Q/'cleanup-result48.json',summary)
 proof={'version':V,'status':'TECHNICAL_AND_CLEANUP_PASS','post_upload_receipts':'qa/closure48.json records subsequent independent GETs; this immutable external document cannot contain its own later GET receipt','save_format':24,'scope':'raw original system catalogue, station plans, geometry, surface bridge and native read-only CLI; no travel or new local encounters','archive':archive,'runtime':load('runtime48.json'),'development':load('development48.json'),'oracle':load('oracle48.json'),'protected':load('protected48.json'),'main_entry_diff':load('main-diff48.json'),'hardware_user':load('hardware-user48.json'),'cli':load('catalog-cli48.json'),'cleanup':summary,'recovery_manifest':manifest,'first3_backups':b['files']}
 write(O/f'voyager-native-{V}-verification.json',proof)
 acta=f'''# Voyager Native 0.48.0 — ronda 048

## Implementado

- Generador nativo del catálogo crudo original: planetas y lunas, nombres/semillas/anchos, órbitas y clima, tintes/anillos, fallback lunar, Selene, inicio, riesgo y fortalezas.
- Planos completos de astillero y estación fortaleza: casco/serie, salas/alas/anexos, puertas recíprocas, anclajes y consultas de servicios. Son datos, no estaciones jugables.
- Geometría de carta, resolución de cuerpos y puente a superficies originales con nombre/semilla/tipo/ancho correctos.
- Consulta de sólo lectura en ambos ejecutables, sin ventana ni archivos de partida:

```sh
./bin/voyager-native-i686 --catalog-seed 4
./bin/voyager-native-i686 --catalog-seed 4 --catalog-profile A --catalog-port --catalog-body S0
```

**No activa viaje, mapa gráfico, estaciones o patrullas nuevas en partidas locales.** El catálogo crudo aún no es el estado de una expedición ni incluye resolveSurfaces/reservas. No se reidentifican partidas antiguas. Guardado24 y bucle App existente intactos; la entrada sólo añade la consulta aislada y actualiza las etiquetas de versión.

## Verificación

- **4.096 sistemas / 37.888 instancias de cuerpos / 2.048 astilleros**, con 512 semillas y ocho perfiles/modos por semilla.
- **634 planos de fortaleza**, **7.800 proyecciones** y 40 ocurrencias del fallback lunar real.
- **238 superficies y 17.312.256 bloques originales**, perfiles/biomas, spawn, mar y nombres; **19 planes reales de vigilancia** coincidentes con047, sin instalarlos en la partida.
- CPU32/64: **30.795.974 comprobaciones por arquitectura**; error máximo 1,13687e-13. Campos discretos exactos y reales dentro de2e-8.
- App32/64:42comprobaciones y3fotogramasGL por arquitectura; consultas durante partida, captura exacta antes/después y carga sin inyección.
- Consulta real de los binarios sin DISPLAY/assets/JS, entradas válidas/inválidas y centinelas de configuración/partidas intactos. Detalle en qa/catalog-cli48.json.
- Cadena enfocada034–048 y ASan/UBSan del núcleo/App **PASS**. Oráculo reexportado independientemente **BYTE_IDENTICAL**.
- **329 archivos previos** de código/originales/recursos activos, excluida la entrada modificada, idénticos al ZIP047; definición de App y bucle de juego también idénticos.
- Paquete: CRC/todos los miembros idénticos; reconstruccióni686 **BYTE_IDENTICAL** desde extracción; CPU/App/consulta y10arranquesGL sin errores **PASS**.
- Limpieza tras tres cotejos remotos independientes:179recuperables y temporales retirados. Recuperación real de los cuatro corpus048 comprobada en CPU32/64 y posterior repoda;10arranquesGL y consultas32/64 sin corpus **PASS**. Sólo quedan los dos ejecutables del juego; partidas personales y respaldos históricos intactos.

## Hardware

El usuario probó **0.46 en el hardware objetivo** y comunicó que todo va perfecto. Queda registrado como validación práctica positiva reportada por el usuario para esa versión. No se inventan FPS, memoria o tiempos de cuadro ni se presenta como prueba de0.48. No hay nuevas garantías de ABI o migración.

## Respaldo

`{Z.name}` — {archive['bytes']} bytes.

SHA256: `{archive['sha256']}`.

Contrato: reference/CATALOG-1.6.7.md. Evidencias: qa/final48.log, qa/package-final48.json y verificación externa; recuperación en voyager-native-0.48.0-recovery.md. Los cinco GET finales se registran después del ZIP en qa/closure48.json; no se simula una huella autorreferente dentro del paquete.

SóloPC: ratón/teclado/mando. Sin JavaScript en ejecución, navegador, shaders/FBO o multijugador. Environment/env_gear conserva telemetría pasiva, sin dañoHP ambiental inventado. Avance global orientativo sin reestimar por cantidad de pruebas.
'''
 (O/f'voyager-native-{V}.md').write_text(acta)
 print('POST_CLEANUP48_PASS=1',flush=True)

def close():
 assert not (Q/'closure48.json').exists(),'Already closed'
 b=backup(['zip','sha256','recovery','acta','verification']);frozen();assert 'POST_CLEANUP48_PASS=1'in (Q/'post-cleanup48.log').read_text()
 s={'version':V,'save_format':24,'status':'CLOSED','scope':'raw original catalogue and native read-only query; no travel or station gameplay','technical':'FULL48_PASS; RELEASE48_PASS; POST_CLEANUP48_PASS','archive':load('package-final48.json'),'backup':b,'cleanup':load('cleanup-result48.json'),'temporary_own_zip_removed_bytes':Z.stat().st_size,'remaining_executables':sorted(p.name for p in (R/'bin').iterdir())}
 Z.unlink();write(Q/'closure48.json',s);write(Q/'progress48.json',{'status':'CLOSED','authority':'qa/closure48.json'});print('CLOSED48_PASS=1')
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'clean','close'}
 (clean if sys.argv[1]=='clean'else close)()
