#!/usr/bin/env python3
"""Own062 focused source packaging and verified-backup cleanup, never legacy closure replay."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.62.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline62.json').items()if n.split('/')[0]!='bin' and(not(R/n).is_file()or sha(R/n)!=h)]
 assert set(changed)=={'src/state.hpp','src/startup_state.hpp','src/frontend.hpp','src/main.cpp','tests/catalog_origin_game_tests.cpp'},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure61.json')['status']=='CLOSED_SOURCE_INTEGRATION_ROUND'
def frozen():
 retained()
 for n,h in load('frozen62.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure62.json').exists()
 for n,token in [('focused62.log','FOCUSED_62_PASS=1'),('sanitizers62.log','IOLITE62_SANITIZERS_PASS=1'),('regression62.log','IOLITE62_ADJACENT_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build62.log','sanitizers-build62.log','regression-build62.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline62.json','change-audit62.json','integration62.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused62.log','build62.log','sanitizers62.log','sanitizers-build62.log','regression62.log','regression-build62.log','iolite62-menu.png','iolite62-surface.png'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen62.json',{str(p.relative_to(R)):sha(p)for p in paths if p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen62.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted62';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-iolite62.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction62.log').write_text(p.stdout);(Q/'extraction-build62.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and 'FOCUSED_62_PASS=1'in p.stdout,(p.stdout[-2000:],p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU64_App64_build_run':'PASS','executables_included':False}
 write(Q/'source-package62.json',archive)
 proof={'version':'0.62.0','status':'INTEGRATED_SOURCE_FOCUSED_QA_PASS','archive':archive,'audit':load('change-audit62.json'),'CPU':'128seeds/1081bodies/8653deposits/151916checks/570moons/4types/3variants/yields2,4','App':'477checks/57frames/28bodies/GL0; fullbag/extraction/mined/save-bank/native27exact; native24/25/26exact','sanitizers':'CPU ASanUBSan PASS','adjacent':'selection061 CPU/App, origin060 CPU/App, PCcontrols, patrolApp, thermoxiteCPU/App PASS; legacy save/exchange NOT RUN: pruned fixtures (native27 exchange covered by focused App)','extraction':'CPU/App64 rebuilt and run PASS, no warnings','not_run':'new executable package, fullgame32, physical hardware, global historical regression, FPS','old_runtime_and_executable058':'UNCHANGED','cleanup':'only own temporaries after separate GET4 metadata size/MD5/parent/nottrashed; not remote content download','later_receipts':'qa/backup62.json and qa/closure62.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda062: iolita jugable de catálogo

## Implementado e integrado

- **Nueva partida → CATÁLOGO → elegir cuerpo → Iolita ON.** Opción explícita persistida, sin modificar la sesión al aplicar ajustes. Local/recomendado y partidas históricas conservan su geología.
- **Geodas originales** con tres variantes, espejo, bandas y facetas sobre suelo real. Render CPU/GL1.4, sin texturas adicionales.
- **Extracción real con taladroPC**, alcance/tiempo/interrupción y control de capacidad. Mochila llena no destruye el depósito. Rendimiento por cuerpo original: **2 o4**, incluidas lunas. Inventario y libro de campo existentes.
- **Native27**: base revision1 intacta → termoxita16 → iolita27 → ediciones. Depósitos minados, inventario y procedencia sobreviven al guardado/carga e intercambio sin resembrarse. Validación determinista y rechazo atómico de corrupción.
- Partidas **24/25/26 exactas**, incluso con preferencia de iolita activada; no migración retroactiva de minerales ni cambio de recipe2.

## Pruebas PASS

- CPU64: **128semillas,1081cuerpos,8653depósitos,151916checks**,570lunas,cuatro tipos,tres variantes y ambas cantidades. Codec/reservas/termoxita/extracción/rechazo.
- App64 SDL/OpenGL1.4: **477checks,57frames,28cuerpos,GL0**. Menú con teclado/ratón, facetas teclado/ratón/mando, extracción/mochila llena, recarga minada27 exacta, slots/banco/import/export y corrupción sin cambiar sesión;24/25/26 intactos.
- **ASan/UBSan CPU PASS**. Regresión selección061, origen060, controlesPC, patrullas, termoxita CPU/App PASS. Suites históricas save/exchange no ejecutadas: faltan corpus podados; guardado/intercambio27 sí cubiertos en App enfocada. Builds finales sin warnings.
- ZIP con CRC/todos los miembros idénticos y **recompilación/prueba CPU/App64 desde extracción PASS**.

## Límites y recuperación

**Fuentes integradas, no paquete ejecutable nuevo.** Último ejecutable058/base048 conservado, sin contener059–062. Native27 no abre en ejecutables anteriores. Sin viaje, galaxia multisave, fullfieldLayout, Selene, sonda dormida, vigilancia especial, vestigios o interiores nuevos. La geología usa reservas térmicas nativas, no afirma igualdad integral con la llegada original. No se inició portWindows.

Sin hardware físico, juego completo32, regresión histórica global ni mediciónFPS/RAM. SóloPC; táctil y multijugador excluidos. El estilo original es autoridad, no se afirma equivalencia pixel a pixel del renderer global.

Archivo: `{Z.name}` — {Z.stat().st_size}bytes, {len(members)}miembros, sin ejecutables.

SHA256: `{sha(Z)}`.

Extraer en carpeta nueva y ejecutar `sh tools/check-iolite62.sh` con C++17/SDL2/GL/zlib/Xvfb. CPU sólo: `make -j1 bin/iolite-tests && ./bin/iolite-tests`. Incluye código/activos/originales/tests/capturas/diff y contrato `reference/IOLITE-SURFACE-062.md`. Muchos corpus históricos fueron podados: no equivale a promesa de make test global.

El arnés compara serialización completa incluida THUMB en reposo; asienta el horizonte tras sus teletransportes deQA y usa add/remove reales para no reiniciar épocas del inventario. No modifica las garantías del runtime para hacer pasar tests.

Respaldo propio ZIP/SHA/acta/verificación cotejado mediante GET independiente de metadatos (tamaño/MD5/carpeta/no papelera); no descarga de contenido remoto. Recibos/cierre posteriores alZIP: qa/backup62.json y qa/closure62.json. Limpieza sólo de temporales propios después de ese cotejo.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE62_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure62.json').exists();frozen();backup=load('backup62.json')
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==['15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8']and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted62',Q/'iolite62-sanitizers',Q/'before62',Q/'iolite62-menu.bmp',Q/'iolite62-surface.bmp']
 paths += [R/'bin'/n for n in ['iolite-tests','iolite-game-tests','catalog-origin-tests','catalog-origin-game-tests','catalog-selection-tests','catalog-selection-game-tests','pc-controls-game-tests','patrol-game-tests','thermoxite-tests','thermoxite-game-tests','save-tests','exchange-tests']]
 paths += list(Q.glob('debug62-*'))
 paths += [Q/n for n in ['build62-first.log','build62-second.log','cpu-build62.log','cpu-errors62.log']]
 entries=[]
 for p in paths:
  if not p.exists():continue
  files=list(p.rglob('*'))if p.is_dir()else[p];entries.extend({'path':str(f.relative_to(R)),'bytes':f.stat().st_size,'sha256':sha(f)}for f in files if f.is_file())
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 Z.unlink();retained()
 write(Q/'pruned62.json',{'reason':'own062 generated artifacts, after independent verified backup4','removed':entries,'removed_zip':load('source-package62.json')})
 write(Q/'closure62.json',{'version':'0.62.0','status':'CLOSED_SOURCE_INTEGRATION_ROUND','archive':load('source-package62.json'),'backup':backup,'retained_runtime048_and_package058':'SHA256_PASS','QA':'focused62/sanitizers62/regression62/extraction62 PASS','not_run':'new executable package/fullgame32/hardware/global regression','cleanup':'own062 generated artifacts + localZIP only; no remote or personal save deletion'})
 print('CLOSED_SOURCE62_PASS=1')
if __name__=='__main__':{'pack':pack,'close':close}[sys.argv[1]]()
