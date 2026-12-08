#!/usr/bin/env python3
"""Own059 only: pack/extraction focusedQA, upload4 and independentGET, then close/cleanup.
No prior closure reruns, historical corpus recovery, remote deletion or runtime replacement.
"""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.59.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def retained():
 changed=[p for p,h in load('baseline59.json').items()if not(R/p).is_file()or sha(R/p)!=h]
 assert set(changed)=={'src/main.cpp','src/pc_guide.hpp'},changed
 for p,h in load('runtime48.json')['executables'].items():assert sha(R/p)==h['sha256'],p
 for k,a in load('playable58-backup.json')['files'].items():assert sha(O/a['name'])==a['sha256'],k
 return changed
def frozen():
 for p,h in load('frozen59.json').items():assert sha(R/p)==h,p
 retained()
def pack():
 assert not Z.exists()and not(Q/'closure59.json').exists()
 for name,token in [('focused59.log','FOCUSED_59_PASS=1'),('sanitizers59.log','CONSOLE59_SANITIZERS_PASS=1'),('regression59.log','CONSOLE59_ADJACENT_REGRESSION_PASS=1')]:assert token in(Q/name).read_text(),name
 for name in ['build59.log','sanitizers-build59.log','regression-build59.log']:assert not(Q/name).read_bytes(),name
 retained()
 paths=[]
 for root in ['src','tests','tools','assets','reference']:paths += [p for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline59.json','delivery-mode.json','focused59.log','build59.log','sanitizers59.log','sanitizers-build59.log','regression59.log','regression-build59.log','change-audit59.json','integration59.patch','catalog-console59-map.png','catalog-console59-plan.png','playable58-backup.json','runtime48.json'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen59.json',{str(p.relative_to(R)):sha(p)for p in paths if p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen59.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None
  members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted59';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-console59.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction59.log').write_text(p.stdout);(Q/'extraction-build59.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and 'FOCUSED_59_PASS=1'in p.stdout,(p.stdout,p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU64_App64_build_and_run':'PASS','executables_included':False,'corpus059':'NONE; self-contained tests','previous_pruned_corpora':'not included; retained in own historical backups'}
 write(Q/'source-package59.json',archive)
 proof={'version':'0.59.0','status':'INTEGRATED_SOURCE_FOCUSED_QA_PASS','archive':archive,'audit':load('change-audit59.json'),'CPU':'CONSOLE59_CPU_PASS seeds=1024 checks=5326869','App':'CONSOLE59_APP_PASS checks=65 frames=7 GL_ERRORS=0 PC_MOUSE_PAD=1 SAVE24_UNCHANGED=1 NO_TRAVEL=1','adjacent_regression':'CATALOG_GAME48 checks42/frames3; PC controls127/frames6 GL0','sanitizers':'ASanUBSan CPU PASS','extraction':'focused CPU/App64 build/run PASS','graphics':'new reference schematic, NOT final original1x1 map/interior renderer','not_run':'new distributable, fullgame32, physical hardware, historical full regression','runtime048':load('runtime48.json'),'previous_executable058_package':'UNCHANGED','cleanup_policy':'only own generated tests/sanitizer/BMP/scratch/extraction after remote4 independentGET matching bytes/MD5/parent/nottrashed; no corpora059 to prune','later_receipts':'qa/closure59.json after this immutable proof'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda059 de integración (fuentes)

## Conectado a la partida

- Consola real en App: **M**, botónHUD o **Y** del mando. No necesita comando de diagnóstico para acceder.
- Catálogo estelar original ya portado: órbitas a t0, selección de planetas/lunas/astillero, tipo/temperatura/tamaño/peligro y señal de fortaleza.
- Consulta de planos de astillero/fortalezas: salas, anchos, anchors y puertas; clic en puerta sigue la topología real como consulta, no mueve al personaje.
- Teclado/ratón/mando SDL: modales exclusivos, pausa del mundo, barrera de soltar, foco/resize/desconexión. GuíaPC y HUD actualizados. SóloPC, sin táctil/multijugador.
- Carga real/nueva partida invalidan caché/selección. Consulta no modifica el guardado24, mundo, personaje o inventario.

**Límites claros:** catálogo de referencia explícitamente NO vinculado a la superficie actual; sin viaje, vuelo, abordaje, servicios, guardias/cofres o interiores visitables. Panel y plano son esquemas de consulta nuevos, NO renderer gráfico1×1 final del original. No se presenta como integración completa de049–058.

## Validación

- CPU1024semillas: **5.326.869 comprobaciones PASS**, incluidos planos/topología, controles/filas, geometría/colores y propiedad/caché.
- App real64 SDL/OpenGL1.4: **65checks /7frames /0erroresGL**. Eventos teclado/ratón y mando virtual real,90pasos de consulta con serialización completa24 idéntica, no instalación de destino, salas/puertas, resize/foco, RT retenido, desconexión, carga y nueva semilla.
- Regresión adyacente: catálogo/App42checks/3frames y controlesPC127checks/6frames, GL0; **ASan/UBSan CPU PASS**, compilación sin warnings.
- ZIP CRC/todos los miembros idénticos y **recompilación/prueba CPU+App desde extracción PASS**.

Se reutilizan generadores048 ya cotejados con originales; no se afirma un nuevo oráculoJS ni equivalencia gráfica1×1 de este panel. Xvfb/Mesa, sin prueba física, medicionesFPS/RAM, juego completo32 o batería histórica completa. La validación del usuario sobre0.46 no se extrapola.

## Entrega/recuperación

**Respaldo de fuentes, no paquete ejecutable nuevo.** La consola está integrada/probada en App059; no aparece aún en elZIP058 publicado, que permanece intacto. Ambos binarios048 retenidos también intactos. No tocar partidas originales ni reejecutar cierres anteriores.

`{Z.name}` — {Z.stat().st_size}bytes. SHA256 `{sha(Z)}`.

Verificar elSHA externo, extraer en carpeta nueva; `sh tools/check-console59.sh` ejecuta CPU/App64 (C++17/SDL2/GL/zlib/Xvfb); CPU solo `make -j1 bin/catalog-console-tests; ./bin/catalog-console-tests`. Para compilar el juego en tu plataforma `make -j1 all` o `make -j1 ARCH=i686 all` con dependencias apropiadas. NoNode/JS en runtime.

Incluye fuentes/tests/exportadores/originales/activos, contratos, diff de integración y capturasPNG. Sin ejecutables, partidas ni corpus históricos podados; no hay nuevos corpus059 que recuperar. Respaldos históricos remotos intactos. Tras cotejarZIP/SHA/acta/verificación porGET independiente de metadatos se retiran sólo temporales propios. Recibos/cierre posterior: qa/closure59.json. Contrato reference/CATALOG-CONSOLE-059.md.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE59_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure59.json').exists();frozen();b=load('backup59.json')
 for k in ['zip','sha256','acta','verification']:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==['15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8']and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 removed=[]
 paths=[Q/'extracted59',Q/'console59-sanitizers',Q/'console59-smoke',Q/'console59-smoke.cpp',Q/'console59-cpu',Q/'main-before59.cpp.txt',Q/'guide-before59.hpp.txt',Q/'catalog-console59-map.bmp',Q/'catalog-console59-plan.bmp']
 paths += [R/'bin'/n for n in ['catalog-console-tests','catalog-console-game-tests','catalog-game-tests','pc-controls-game-tests']]
 for p in paths:
  if not p.exists():continue
  size=sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size;removed.append({'path':str(p.relative_to(R)),'bytes':size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen();summary={'version':'0.59.0','status':'CLOSED_SOURCE_INTEGRATION_ROUND','archive':load('source-package59.json'),'backup':b,'integration':'App59 actually calls console on PC input/render/modal; no travel or surface binding','QA':'CPU/ASanUBSan + App64 SDLGL + adjacent controls/catalogue regression + extraction CPU/App64','cleanup':removed,'corpora_pruned':0,'runtimes048_and_distributable058':'UNCHANGED'}
 write(Q/'closure59.json',summary);Z.unlink();print('CLOSED_SOURCE59_PASS=1',flush=True)
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','close'}
 {'pack':pack,'close':close}[sys.argv[1]]()
