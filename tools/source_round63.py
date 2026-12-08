#!/usr/bin/env python3
"""Own063 focused source packaging and verified-backup cleanup, never legacy closure replay."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.63.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline63.json').items()if n.split('/')[0]!='bin' and(not(R/n).is_file()or sha(R/n)!=h)]
 assert set(changed)=={'src/state.hpp','src/startup_state.hpp','src/frontend.hpp','src/main.cpp','src/catalog_console.hpp','tests/catalog_origin_game_tests.cpp','tests/iolite_game_tests.cpp'},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure62.json')['status']=='CLOSED_SOURCE_INTEGRATION_ROUND'
def frozen():
 retained()
 for n,h in load('frozen63.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure63.json').exists()
 for n,token in [('focused63.log','FOCUSED_63_PASS=1'),('sanitizers63.log','MEADOW63_SANITIZERS_PASS=1'),('regression63.log','MEADOW63_ADJACENT_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build63.log','sanitizers-build63.log','regression-build63.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline63.json','change-audit63.json','integration63.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused63.log','build63.log','sanitizers63.log','sanitizers-build63.log','regression63.log','regression-build63.log','meadow63-menu.png','meadow63-confirmed.png','meadow63-wheel.png'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen63.json',{str(p.relative_to(R)):sha(p)for p in paths if p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen63.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted63';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-meadow63.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction63.log').write_text(p.stdout);(Q/'extraction-build63.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and 'FOCUSED_63_PASS=1'in p.stdout,(p.stdout[-2000:],p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU64_App64_build_run':'PASS','executables_included':False}
 write(Q/'source-package63.json',archive)
 cpu=next(x for x in(Q/'focused63.log').read_text().splitlines()if x.startswith('MEADOW63_CPU_PASS'))
 app=next(x for x in(Q/'focused63.log').read_text().splitlines()if x.startswith('MEADOW63_APP_PASS'))
 proof={'version':'0.63.0','status':'INTEGRATED_SOURCE_FOCUSED_QA_PASS','archive':archive,'audit':load('change-audit63.json'),'CPU':cpu,'App':app,'sanitizers':'CPU ASanUBSan PASS','adjacent':'iolite062 CPU/App; selection061 CPU/App; origin060 CPU/App; PC controls; patrol App; console059 CPU/App PASS','extraction':'CPU/App64 rebuilt and run PASS, no warnings','not_run':'new executable package/fullgame32/hardware/global historical suite/FPS','old_runtime_and_executable058':'UNCHANGED','cleanup':'only own generated artifacts after separateGET4 size/MD5/parent/nottrashed; not remote content download','later_receipts':'qa/backup63.json and qa/closure63.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda063: vigilancia de pradera jugable

## Integrado

- **Nueva partida → CATÁLOGO → garden/riesgo1 → IolitaON → VigiliaON.** Interruptor explícito con teclado/ratón/mando; aplicar preferencias no altera la partida activa. Activar la receta no garantiza un sitio: conserva la ausencia real.
- Planificador047 sobre geología27 y territorios nativos. Añade una única unidad normal Flyer/R-1 cuando corresponde, con **IA/combate/escudo/muerte/botín reales**, sin IA alternativa ni cambios de cuota.
- **Native28** guarda plan estático o ausencia, más estado de actores/botín por dueño. Muerto/pagado permanece muerto; no respawn ni botín duplicado al cargar. Se validan origen, geología, hábitat y roster exacto antes del commit.
- **Consola de catálogo:** POSIBLE para cuerpos no sondeados; presencia histórica/ausencia según roster guardado en el cuerpo actual, incluso después de una baja. Consultar no genera enemigos ni mueve el mundo.
- Partidas **24/25/26/27 exactas**, sin adoptar vigilancia aunque la preferencia esté activada. Geometría revision1, recipe2 y límites40/160 preservados.

## QA PASS

- CPU64: **1024sistemas,1162cuerpos elegibles,219planes** (3ruedas/216drones),943ausencias,402fortalezas entre candidatos;9456checks, máximo roster16. Codec/pureza/geometría/propiedad/rechazos.
- App64 SDL/OpenGL1.4: **197checks,26frames,14cuerpos**:10vigilancias (2R-1/8drones) y4ausencias, GL0. Menú PC con mando SDL virtual realmente muestreado, catálogo pausado,32pasos mixtos30/60Hz reproducibles, R-1 daña el escudo por stepCombat, muerte/pago único/botín/carga exactos, slots/banco/import/export y corrupción atómica.
- **ASan/UBSan CPU PASS**. Regresión iolita062, selección061, origen060, controlesPC, patrullas y consola059 CPU/App PASS. Compilaciones finales sin warnings.
- ZIP CRC/todos los miembros idénticos; **recompilación y pruebas CPU/App64 desde extracción PASS**.

## Límites

**Fuentes integradas; no nuevo paquete ejecutable.** Binarios048 y último jugable058 intactos; no contienen059–063. Native28 no abre en ejecutables anteriores. Sigue Linux; no se inició Windows.

No viaje, galaxia multisave, fieldLayout050 entero, Selene, sondas dormidas, vestigios/interiores nuevos. La reserva usada es la nativa actual; no se afirma igualdad integral con una llegada original que incluya otros edificios. Arte/IA existentes; la lectura del catálogo no es una visita. No hardware físico, fullgame32, suite histórica global, FPS/RAM ni equivalencia pixel a pixel global. SóloPC; sin táctil/multijugador.

## Recuperación y respaldo

`{Z.name}` — {Z.stat().st_size}bytes, {len(members)}miembros, sin ejecutables.

SHA256: `{sha(Z)}`.

Extraer en carpeta nueva; `sh tools/check-meadow63.sh` (C++17/SDL2/GL/zlib/Xvfb). CPU sólo: `make -j1 bin/meadow-surface-tests && ./bin/meadow-surface-tests`. Incluye fuentes/activos/originales/tests/diff/capturas y contrato `reference/MEADOW-SURFACE-063.md`. No promete make test global sobre corpus históricos podados.

Comparación raw completa incluidaTHUMB en reposo: el arnés asienta el horizonte tras teletransportesQA y no serializa partículas efímeras como estado persistente. Para probar alcance de daño se preparan coordenadas móviles dentro del encuentro, no cambia la plantilla de sitio.

Respaldo propio ZIP/SHA/acta/verificación cotejado por GET independiente de metadatos (tamaño/MD5/carpeta/no papelera), no descarga remota de contenido. Sólo después se retiran temporales propios y copiaZIP local. Recibos/cierre posteriores alZIP en qa/backup63.json y qa/closure63.json. Respaldos históricos y partidas personales sin tocar.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE63_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure63.json').exists();frozen();backup=load('backup63.json')
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==['15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8']and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted63',Q/'meadow63-sanitizers',Q/'before63',Q/'meadow63-menu.bmp',Q/'meadow63-confirmed.bmp',Q/'meadow63-wheel.bmp']
 paths += [R/'bin'/n for n in ['meadow-surface-tests','meadow-surface-game-tests','catalog-console-tests','catalog-console-game-tests','iolite-tests','iolite-game-tests','catalog-origin-tests','catalog-origin-game-tests','catalog-selection-tests','catalog-selection-game-tests','pc-controls-game-tests','patrol-game-tests','thermoxite-tests','thermoxite-game-tests','save-tests','exchange-tests']]
 paths += list(Q.glob('debug63-*'))
 paths += [Q/n for n in ['iolite62-menu.bmp','iolite62-surface.bmp','catalog-origin60-linked.bmp','catalog-origin60-menu.bmp','catalog-selection61-linked.bmp','catalog-selection61-menu.bmp','native-patrol-beam-045.bmp','native-patrol-inactive-045.bmp','native-patrol-warning-045.bmp']]
 paths += [Q/n for n in ['app63-dev.log','app63-dev-build.log','cpu63.log','cpu-build63.log','compile63-first.log','run63.sh']]
 paths += [Q/n for n in ['build63-first.log','build63-second.log','cpu-build63.log','cpu-errors63.log']]
 entries=[]
 for p in paths:
  if not p.exists():continue
  files=list(p.rglob('*'))if p.is_dir()else[p];entries.extend({'path':str(f.relative_to(R)),'bytes':f.stat().st_size,'sha256':sha(f)}for f in files if f.is_file())
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 Z.unlink();retained()
 write(Q/'pruned63.json',{'reason':'own063 generated artifacts, after independent verified backup4','removed':entries,'removed_zip':load('source-package63.json')})
 write(Q/'closure63.json',{'version':'0.63.0','status':'CLOSED_SOURCE_INTEGRATION_ROUND','archive':load('source-package63.json'),'backup':backup,'retained_runtime048_and_package058':'SHA256_PASS','QA':'focused63/sanitizers63/regression63/extraction63 PASS','not_run':'new executable package/fullgame32/hardware/global regression','cleanup':'own063 generated artifacts + localZIP only; no remote or personal save deletion'})
 print('CLOSED_SOURCE63_PASS=1')
if __name__=='__main__':{'pack':pack,'close':close}[sys.argv[1]]()
