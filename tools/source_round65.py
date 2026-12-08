#!/usr/bin/env python3
"""Own065 source backup and closure. Never replay earlier-round pack/close tools."""
from pathlib import Path
import json,hashlib,zipfile,subprocess,shutil,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.65.0-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,o):p.write_text(json.dumps(o,indent=2)+'\n')
def retained():
 changed=[n for n,h in load('baseline65.json').items()if n.split('/')[0]!='bin' and(not(R/n).is_file()or sha(R/n)!=h)]
 assert set(changed)=={'src/core.hpp','src/drill.hpp','src/vegetation_tool.hpp','src/pc_controls.hpp','src/main.cpp','reference/active-version.json'},changed
 for n,h in load('runtime48.json')['executables'].items():assert sha(R/n)==h['sha256'],n
 for a in load('playable58-backup.json')['files'].values():assert sha(O/a['name'])==a['sha256'],a['name']
 assert load('closure64.json')['status']=='CLOSED_SOURCE_INTEGRATION_ROUND'
def frozen():
 retained()
 for n,h in load('frozen65.json').items():assert sha(R/n)==h,n
def pack():
 assert not Z.exists()and not(Q/'closure65.json').exists()
 for n,token in [('focused65.log','FOCUSED_65_PASS=1'),('sanitizers65.log','MINING65_SANITIZERS_AND_CPU32_PASS=1'),('regression65.log','MINING65_ADJACENT_REGRESSION_PASS=1')]:assert token in(Q/n).read_text(),n
 for n in ['build65.log','sanitizers-build65.log','regression-build65.log']:assert not(Q/n).read_bytes(),n
 retained()
 paths=[p for root in ['src','tests','tools','assets','reference']for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'baseline65.json','change-audit65.json','integration65.patch','delivery-mode.json','runtime48.json','playable58-backup.json','focused65.log','build65.log','sanitizers65.log','sanitizers-build65.log','regression65.log','regression-build65.log','mining65-upper.png','mining65-down-limit.png'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 write(Q/'frozen65.json',{str(p.relative_to(R)):sha(p)for p in paths if p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen65.json')
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None;members=z.namelist()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'extracted65';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  assert not any(n.startswith(PREFIX+'bin/')for n in z.namelist());z.extractall(E)
 p=subprocess.run(['sh','tools/check-mining65.sh'],cwd=E/NAME,capture_output=True,text=True);(Q/'extraction65.log').write_text(p.stdout);(Q/'extraction-build65.log').write_text(p.stderr)
 assert p.returncode==0 and not p.stderr and 'FOCUSED_65_PASS=1'in p.stdout,(p.stdout[-2000:],p.stderr)
 frozen()
 archive={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'members':len(members),'CRC':'PASS','all_members_identical':'PASS','extracted_CPU65_App65_build_run':'PASS','executables_included':False}
 write(Q/'source-package65.json',archive)
 cpu=next(x for x in(Q/'focused65.log').read_text().splitlines()if x.startswith('MINING65_CPU_PASS'))
 app=next(x for x in(Q/'focused65.log').read_text().splitlines()if x.startswith('MINING65_APP_PASS'))
 proof={'version':'0.65.0','status':'INTEGRATED_SOURCE_FOCUSED_QA_PASS','archive':archive,'audit':load('change-audit65.json'),'CPU':cpu,'App':app,'sanitizers':'CPU ASanUBSan and CPUi686 PASS','adjacent':'probes064/meadow063/iolite062/selection061/origin060 CPU+App; PC controls; patrol App; console059 CPU+App; combat044 App; thermoxite CPU+App PASS','extraction':'CPU/App65 rebuilt and run PASS, no warnings','not_run':'new executable package/fullgame32/hardware/global historical suite/combat044 oracle corpus/FPS','old_runtime_and_executable058':'UNCHANGED','cleanup':'only generated artifacts after separateGET4 size/MD5/parent/nottrashed; not remote content download','later_receipts':'qa/backup65.json and qa/closure65.json'}
 write(O/(NAME+'-verification.json'),proof)
 note=f'''# Voyager Native — ronda065: minería1.6.11 integrada

## Implementado en Linux

- **Alcance común corregido:** máximo2filas hacia abajo, incluidas diagonales; radio circular3.35tiles; corredor superior3alturas desde la cabeza con diagonales de hasta2tiles según orientación. Costura cilíndrica y orden original de selección.
- Teclado/ratón/mando, selección sin puntero, snap/continuación, facetas, vegetación y marcas/rayo/HUD usan la orientación real. El puntero sostenido a terreno/faceta gira EVA antes del test de alcance; hover, vegetación, snap y objetivo fijado no reciben ese giro temprano.
- Objetivos fijados se invalidan al quedar fuera de rango; soltar permite rearmar sin retarget automático. Cursor de mando llega a−80, manteniendo límites laterales/inferior y velocidad originales.
- **Sin nueva receta ni codec.** Guardados24–29 preservan identidad, terreno e inventario, sin rellenar excavaciones. La herramienta usa el comportamiento corregido también al continuar partidas anteriores, no conserva el bug por versión de guardado.

## Verificación

- {cpu}
- {app}
- **CPU ASan+UBSan y CPUi686 PASS.** Faltaban inicialmente headers multilib en el entorno; se instalaron y la repetición pasó. No se probó juego completo32.
- Regresiones sondas064/pradera063/iolita062/selección061/origen060/controlesPC/patrullas/consola/combateApp/termoxitaCPU+App: PASS; stderr final de las baterías vacío.
- Oráculo nuevo ejecuta módulos originales1.6.11 y métodos originalesdrillPoint/padToolPoint, no goldens históricos1.6.7 ni fórmulas alternativas. Corpus de106212filas incluido conSHA256. Regeneración build-only sin npm/canvas: `node --no-warnings --experimental-vm-modules tools/export_mining65.cjs`.
- ZIP CRC/todos los miembros idénticos y recompilación/ejecución CPU+App64 desde extracción limpia: PASS.

## Alcance y reproducción

Fuentes **0.65.0**, guía1.6.11; **no nuevo ejecutable**. Binarios048 y último jugable058 intactos, no incluyen rondas059–065. Sin cambios en originales ni recursos nativos. Sólo Linux.

`sh tools/check-mining65.sh`; sanitizadores/CPUi686 `sh tools/check-mining65-sanitizers.sh`; contrato `reference/MINING-065.md`. Tests de guardado asientan horizonte y herramienta en reposo antes de generar miniatura; THUMB se compara completa. Capturas usan bloques controlados y no se guardan como terreno procedural.

No QA física/FPS/juego completo32/batería histórica global/corpus oráculo044 podado, viaje/fieldLayout completo/interiores. Progreso de gesto es transitorio como antes. Facciones y táctil continúan excluidos.

## Integridad y respaldo

Archivo: `{Z.name}`; {archive['bytes']}bytes; {archive['members']}miembros.
SHA256: `{archive['sha256']}`
MD5: `{archive['md5']}`

ZIP/SHA/acta/verificación cotejados con GET independiente de metadatos remotos (tamaño/MD5/carpeta/no papelera); no descarga remota de contenido. Limpieza posterior de compilados/capturasBMP/extracción/copiaZIP propios, sin partidas ni respaldos antiguos. Recibos/cierre posteriores alZIP en qa/backup65.json y qa/closure65.json.
'''
 (O/(NAME+'.md')).write_text(note)
 print('SOURCE_PACKAGE65_PASS=1',json.dumps(archive),flush=True)
def close():
 assert not(Q/'closure65.json').exists();frozen();backup=load('backup65.json')
 assert backup['status']=='REMOTE4_INDEPENDENT_GET_PASS'
 for k in ['zip','sha256','acta','verification']:
  a=backup['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==['15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8']and not a['trashed'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 paths=[Q/'extracted65',Q/'mining65-sanitizers',Q/'before65']
 paths += list(Q.glob('*.bmp'))
 paths += [R/'bin'/n for n in ['mining65-tests','mining65-tests-i686','mining65-game-tests','probe-surface-tests','probe-surface-game-tests','meadow-surface-tests','meadow-surface-game-tests','catalog-console-tests','catalog-console-game-tests','iolite-tests','iolite-game-tests','catalog-origin-tests','catalog-origin-game-tests','catalog-selection-tests','catalog-selection-game-tests','pc-controls-game-tests','patrol-game-tests','combat-game-tests','thermoxite-tests','thermoxite-game-tests']if 'bin/'+n not in load('baseline65.json')]
 paths += list(Q.glob('debug65-*'))
 paths += [Q/n for n in ['app65-dev.log','app65-dev-build.log','cpu65.log','cpu-build65.log','run65.sh']]
 paths += list((R/'tools').glob('__pycache__'))
 entries=[]
 for p in paths:
  if not p.exists():continue
  files=list(p.rglob('*'))if p.is_dir()else[p];entries.extend({'path':str(f.relative_to(R)),'bytes':f.stat().st_size,'sha256':sha(f)}for f in files if f.is_file())
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 Z.unlink();retained()
 write(Q/'pruned65.json',{'reason':'own065 generated artifacts, after independent verified backup4','removed':entries,'removed_zip':load('source-package65.json')})
 write(Q/'closure65.json',{'version':'0.65.0','status':'CLOSED_SOURCE_INTEGRATION_ROUND','archive':load('source-package65.json'),'backup':backup,'retained_runtime048_and_package058':'SHA256_PASS','QA':'focused65/sanitizers65/regression65/extraction65 PASS','not_run':'new executable package/fullgame32/hardware/global regression/combat oracle corpus','cleanup':'own065 generated artifacts + localZIP only; no remote or personal save deletion'})
 print('CLOSED_SOURCE65_PASS=1')
if __name__=='__main__':{'pack':pack,'close':close}[sys.argv[1]]()
