#!/usr/bin/env python3
"""Own066 source backup and closure. Never replay earlier-round pack/close tools."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.66.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline66.json').items()if n.split('/')[0]!='bin' and(not(R/n).is_file()or sha(R/n)!=h)]
 assert set(changed)=={'src/catalog_console.hpp','src/main.cpp','src/pc_guide.hpp','Makefile','README.md','WORKSPACE.md','PLAN-1x1-1.6.11.md','package.json','package-lock.json','reference/active-version.json'},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure65.json')['status']=='CLOSED_SOURCE_INTEGRATION_ROUND'
def frozen():
 retained()
 for n,h in load('frozen66.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure66.json').exists()
 for n,token in [('focused66.log','FOCUSED_66_PASS=1'),('sanitizers66.log','STELLAR66_SANITIZERS_CPU32_PASS=1'),('regression66.log','STELLAR66_ADJACENT_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build66.log','sanitizers-build66.log','regression-build66.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline66.json','change-audit66.json','integration66.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused66.log','build66.log','sanitizers66.log','sanitizers-build66.log','regression66.log','regression-build66.log','stellar66-atlas.png','stellar66-route.png','stellar66-remote.png','stellar66-yard.png','stellar66-fort.png'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen66.json',{str(p.relative_to(R)):sha(p)for p in paths if p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen66.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted66';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-stellar66.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction66.log').write_text(p.stdout);(Q/'extraction-build66.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and 'FOCUSED_66_PASS=1'in p.stdout,(p.stdout[-2000:],p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU66_App66_build_run':'PASS','executables_included':False}
 write(Q/'source-package66.json',archive)
 cpu=next(x for x in(Q/'focused66.log').read_text().splitlines()if x.startswith('STELLAR66_CPU_PASS'))
 app=next(x for x in(Q/'focused66.log').read_text().splitlines()if x.startswith('STELLAR66_APP_PASS'))
 proof={'version':'0.66.0','status':'INTEGRATED_SOURCE_FOCUSED_QA_PASS','archive':archive,'audit':load('change-audit66.json'),'CPU':cpu,'App':app,'sanitizers':'CPU ASanUBSan and CPUi686 PASS','adjacent':'console059 CPU/App; PC controlsApp; mining065 CPU/App; probes064 CPU/App. Adjacent AppsO0, newAppO2 PASS','extraction':'CPU/App66 rebuilt and run PASS, no warnings','not_run':'new executable package/fullgame32/hardware/global historical suite/FPS','old_runtime_and_executable058':'UNCHANGED','cleanup':'only generated artifacts after separateGET4 size/MD5/parent/nottrashed; not remote content download','later_receipts':'qa/backup66.json and qa/closure66.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda066: atlas galáctico de consulta

## Implementado en Linux

- **Atlas original de32estrellas** accesible desde consolaM/Y → G/X/View, con teclado, ratón y mandoSDL. EspectrosK/G/A, sectores, puertos y selección por puntos dibujados; proyección original adaptada al viewportPC.
- Anillos18/36/54 y cotización20/40/60 desdeSol **de referencia**, ruta de mínimo consumo y menos escalas, ciclo de puertos ordenado como bearings1.6.11. Ver una ruta no mueve nave ni cobra recursos.
- Confirmar inspecciona catálogos propios de cada estrella (no copiasSol), planetas/lunas/astilleros/fortalezas y sus planos/puertas reales. G/View vuelve por niveles, conservando selección/plano/sala locales. No son interiores jugables.
- Copia explícita al portapapeles de códigosV1 de sólo coordenadas. Lecturas confirmadas de sonda/roster/AQUÍ nunca se filtran a otra estrella con ids repetidos. Sin importación, red ni chat.
- **Sólo consulta, sin viaje/combustible/visitas/progreso galáctico.** Ninguna nueva receta o codec; native24–29 exactos. newGame/load invalidan el atlas y su snapshot local. Input exclusivo, pausa, foco, resize, desconexión y barrera de soltar cubiertos.

## Verificación

- {cpu}
- {app}
- **CPU ASan+UBSan y CPUi686 PASS.** No juego completo32.
- Consola059CPU/App, controlesPCApp, minería065CPU/App, sondas064CPU/App: PASS. NuevoAppO2; arnesesApp adyacentesO0 para mantener cadencia. Stderr final de baterías vacío.
- Oráculo independiente: módulos originales1.6.11 galaxy/bearings y proyección literal de galaxy_ui,142152filas. NoCanvas/npm ni dependenciaJS en ejecución. Imports no usados de sistemas/superficies son stubs denegados y no generan resultados.
- Catálogos remotos se contrastan con generador nativo048/049, NO con los stubs. galaxy/starsystem/bearings son byteidénticos entre originales1.6.7 y1.6.11; corpus histórico no se renombra.
- CRC/todos los miembros idénticos; recompilación y ejecución CPU/App64 desde extracción limpia: PASS.

## Alcance y reproducción

Fuentes **0.66.0**, guía1.6.11, **sin nuevo ejecutable**. Binarios048 y último jugable058 intactos; no incluyen rondas059–066. Sólo Linux.

`sh tools/check-stellar66.sh`; `sh tools/check-stellar66-sanitizers.sh`; `sh tools/stellar-regression66.sh`. Contrato `reference/STELLAR-ATLAS-066.md` detalla controles, propiedad, autoridad y límites. UI rasterPC nativa; no equivalenciaRGBA total del original.

Sin QA física/FPS/juego completo32/batería histórica global, viaje/reactor/servicios/visitas/fieldLayout completo/interiores ni progreso galáctico persistente. Capturas de atlas/sistemas/planos son de consulta, no pruebas de viaje.

## Integridad y respaldo

Archivo: `{Z.name}`; {archive['bytes']}bytes; {archive['members']}miembros.
SHA256: `{archive['sha256']}`
MD5: `{archive['md5']}`

ZIP/SHA/acta/verificación cotejados con GET independiente de metadatos remotos (tamaño/MD5/carpeta/no papelera); no descarga remota de contenido. Limpieza posterior de compilados/capturasBMP/extracción/copiaZIP propios, sin partidas ni respaldos antiguos. Recibos/cierre posteriores alZIP en qa/backup66.json y qa/closure66.json.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE66_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure66.json').exists();frozen();backup=load('backup66.json')
 assert backup['status']=='REMOTE4_INDEPENDENT_GET_PASS'
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==['15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8']and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted66',Q/'stellar66-sanitizers',Q/'before66']
 paths += list(Q.glob('*.bmp'))
 paths += [R/'bin'/n for n in ['stellar66-tests','stellar66-tests-i686','stellar66-game-tests','catalog-console-tests','catalog-console-game-tests','pc-controls-game-tests','mining65-tests','mining65-game-tests','probe-surface-tests','probe-surface-game-tests']if 'bin/'+n not in load('baseline66.json')]
 paths += [Q/n for n in ['check66','check66.cpp','implement66.py','audit66.py','app66-dev.log','app66-dev-build.log','cpu66.log','cpu-build66.log','run66.sh']]
 paths += list((R/'tools').glob('__pycache__'))
 entries=[]
 for p in paths:
  if not p.exists():continue
  files=list(p.rglob('*'))if p.is_dir()else[p];entries.extend({'path':str(f.relative_to(R)),'bytes':f.stat().st_size,'sha256':sha(f)}for f in files if f.is_file())
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 Z.unlink();retained()
 write(Q/'pruned66.json',{'reason':'own066 generated artifacts, after independent verified backup4','removed':entries,'removed_zip':load('source-package66.json')})
 write(Q/'closure66.json',{'version':'0.66.0','status':'CLOSED_SOURCE_INTEGRATION_ROUND','archive':load('source-package66.json'),'backup':backup,'retained_runtime048_and_package058':'SHA256_PASS','QA':'focused66/sanitizers66/regression66/extraction66 PASS','not_run':'new executable package/fullgame32/hardware/global regression','cleanup':'own066 generated artifacts + localZIP only; no remote or personal save deletion'})
 print('CLOSED_SOURCE66_PASS=1')
if __name__=='__main__':{'pack':pack,'close':close}[sys.argv[1]]()
