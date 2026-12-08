#!/usr/bin/env python3
"""Source056 only: pack -> first3 uploads/independentGET -> clean -> last2 uploads/GET -> close.
Never rerun a closed round. No game rebuild or historical/remote deletion.
"""
from pathlib import Path
import hashlib,json,shutil,subprocess,sys,zipfile
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas'
V='0.56.0';NAME=f'voyager-native-{V}-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
PARENT='15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def run(c,cwd=R):subprocess.run(c,cwd=cwd,check=True)
def retained():
 changed=[p for p,h in load('baseline56.json').items()if not(R/p).is_file()or sha(R/p)!=h]
 assert not changed,changed
 for p,h in load('runtime48.json')['executables'].items():assert sha(R/p)==h['sha256'],p
 return changed
def frozen():
 for p,h in load('frozen56.json').items():assert(R/p).is_file()and sha(R/p)==h,p
 retained()
def backup(keys):
 b=load('backup56.json')
 for k in keys:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[PARENT]and not a['trashed']
  assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 return b
def pack():
 assert not Z.exists()and not(Q/'closure56.json').exists()
 assert 'FOCUSED_56_PASS=1'in(Q/'focused56.log').read_text()
 assert 'SANITIZERS_56_PASS=1'in(Q/'sanitizer56.log').read_text()
 assert not(Q/'build56.log').read_text()and not(Q/'sanitizer-build56.log').read_text()
 assert load('oracle56.json')['status']=='BYTE_IDENTICAL';retained()
 write(Q/'runtime-retained56.json',{'version':V,'game_binary_version':'0.48.0','game_rebuild':False,'previous_sources_originals_assets':'UNCHANGED from closed055','executables':load('runtime48.json')['executables'],'new_boundary':'custodian resolver -> native PC passcode lifecycle -> breakWatch054; continuation sight/combat055 and local persistence053 tested; no new App/SDL/render/audio binding','tests':'focused64 ASanUBSan; no game/i686/GL/hardware/full historical regression'})
 corpus=[{'path':str(p.relative_to(R)),'bytes':p.stat().st_size,'sha256':sha(p)}for p in sorted((R/'reference/gate-1.6.7').glob('*.gz'))];assert len(corpus)==4
 write(Q/'cleanup-plan56.json',{'recoverable':corpus,'policy':'only after own ZIP/SHA/recovery remote independentGET metadata matching local size/MD5/parent/nottrashed'})
 paths=[]
 for root in ['src','tests','tools','assets','reference']:paths += [p for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'delivery-mode.json','baseline56.json','oracle56.json','runtime-retained56.json','cleanup-plan56.json','focused56.log','build56.log','sanitizer56.log','sanitizer-build56.log','oracle56.log','oracle-reexport56.log'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned','runtime48'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 own={a['path']for a in corpus}
 write(Q/'frozen56.json',{str(p.relative_to(R)):sha(p)for p in paths if str(p.relative_to(R))not in own and p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen56.json')
 O.mkdir(exist_ok=True)
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 D=Q/'extracted56';assert not D.exists()
 with zipfile.ZipFile(Z)as z:
  members=z.namelist();assert not any(n.startswith(PREFIX+'bin/')for n in members)
  for n in members:assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  z.extractall(D)
 run(['sh','tools/check-gate.sh'],D/NAME);frozen()
 summary={'version':V,'delivery':'SOURCE_ONLY','bytes':Z.stat().st_size,'members':len(members),'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'CRC':'PASS','all_members_identical':'PASS','extracted_focused64_build_and_run':'PASS','game_rebuild':False,'game_binaries_in_archive':False,'prior_pruned_corpora':'not included; their previous Drive backups retained','i686_GL_hardware_full_historical':'NOT_RUN'};write(Q/'source-package56.json',summary)
 recovery=f'''# Recuperación de fuentes056

`{Z.name}` — {Z.stat().st_size}bytes; SHA256 `{sha(Z)}`.

No es un nuevo ejecutable. Incluye fuentes/tests/exportadores/originales/activos y4corpus056 (codes/resolve/enter/sequences), sin binarios ni corpus históricos ya podados; éstos siguen en sus respaldosDrive propios. Binarios048/save24 intactos; sin instalación nueva del diálogo/combate interior en App.

1. Verificar `sha256sum -c {NAME}.sha256`, extraer en directorio nuevo sin sobrescribir partidas.
2. `sh tools/check-gate.sh`: CPU64 sin SDL/App/GL; probado desde extracción.
3. Tras poda: `python3 tools/restore-pruned.py /ruta/{Z.name} --manifest qa/pruned56.json`. Manifiesto también en verificación externa. Si sólo existe ZIP: usar paths/bytes/SHA de qa/cleanup-plan56.json, archive.name={Z.name}, archive.sha256={sha(Z)}, archive.member_prefix={PREFIX}. ZIP no incluye su propia huella final ni recibos futuros.
4. Regenerar: `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_gate.cjs`. Node/canvas sólo desarrollo; módulos originales intactos.
5. Control amplio/integración/i686/GL/hardware diferidos; no ejecutar cierres anteriores. Contrato reference/GUARDIAN-GATE-1.6.7.md; autoridad final externa qa/closure56.json.
'''
 (O/(NAME+'-recovery.md')).write_text(recovery)
 print('SOURCE_PACKAGE56_PASS=1',json.dumps(summary),flush=True)
def clean():
 assert not(Q/'cleanup-result56.json').exists()
 b=backup(['zip','sha256','recovery']);frozen();assert sha(Z)==load('source-package56.json')['sha256']
 items=load('cleanup-plan56.json')['recoverable']
 with zipfile.ZipFile(Z)as z:
  for a in items:
   p=R/a['path'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and p.read_bytes()==z.read(PREFIX+a['path'])
  for a in items:(R/a['path']).unlink()
 manifest={'archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'member_prefix':PREFIX,'drive_id':b['files']['zip']['id']},'recoverable':items};write(Q/'pruned56.json',manifest)
 run(['python3','tools/restore-pruned.py',str(Z),'--manifest','qa/pruned56.json']);run(['./bin/gate-tests'])
 for a in items:assert sha(R/a['path'])==a['sha256'];(R/a['path']).unlink()
 removed=[]
 for p in [R/'bin/gate-tests',Q/'sanitizer56',Q/'extracted56',Q/'oracle-reexport56',R/'node_modules']:
  if not p.exists():continue
  size=sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size;removed.append({'path':str(p.relative_to(R)),'bytes':size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen()
 summary={'recoverables_removed':len(items),'recoverable_bytes':sum(a['bytes']for a in items),'scratch_removed':removed,'scratch_bytes':sum(a['bytes']for a in removed),'restore_probe':'source056 ZIP -> four own corpora -> focused64 PASS -> reprune','prior_sources_originals_assets_runtime':'UNCHANGED','scope':'no game/GL/i686/hardware/full historical regression'};write(Q/'cleanup-result56.json',summary)
 proof={'version':V,'status':'FOCUSED_SOURCE_AND_CLEANUP_PASS','archive':load('source-package56.json'),'runtime':load('runtime-retained56.json'),'oracle':load('oracle56.json'),'coverage':load('../reference/gate-1.6.7/manifest.json'),'cleanup':summary,'recovery_manifest':manifest,'first3_backups':b['files'],'later_receipts':'recorded subsequently in qa/closure56.json; not in immutable external proof'};write(O/(NAME+'-verification.json'),proof)
 result=next(s for s in(Q/'focused56.log').read_text().splitlines()if s.startswith('GATE56_PASS'))
 acta=f'''# Voyager Native — ronda056 de fuentes

## Implementado

- Selección del custodio por dueño: moor excluido; pecio/sala orbital con precedencia, o primer sitio local id/kind exactos, sin copiar/recrear guardias ni usar punteros tras mutar el dueño.
- Códigos deterministas por semilla e identidad estrella/cuerpo/sitio/sala,12palabras, tres etiquetas y Unicode conservando la peculiaridad original de pares sustitutos.
- Ciclo de contraseña PC: filtros de admisión, movimiento reducido, despertar/readiness, pausa/pérdida de mando, release antes de armar, navegación y prioridades de elección, respuesta única y cierre con señal de requireRelease.
- Éxito→autodestrucción y triple chatarra mediante motor054; fallo→custodio vivo orientado, sin premio. Continuación con mira/combate055, recogida054 y serialización/restauración local053 contrastada con el original.

**Fuentes, no nueva entrega jugable.** Sin panel/retrato/hit-testing, sampler SDL, reproducción de audio o dispatch modal/combate instalado en App. Órbita sólo resuelve un contenedor de guardias prestado, no construye/restaura pecios ni activa visitas/viajes. Sin táctil ni deuda táctil. El dueño suspende combate mientras hay modal y aplica requireRelease al cerrar. Runtime/modal/memoria por dueño; cerrar al sustituir expedición/sala. Todos los fuentes previos, originales, activos y ambos ejecutables048 intactos; save24 sin cambios. Conserva límites054 de restauración/pose/restos y protección de duplicados sólo del mismo instante; sin nueva garantía de roundtrip/ABI/migración.

## Validación enfocada

8.192códigos,256resoluciones,4.096combinaciones de admisión y192secuencias.22.080samples de diálogo,16.320de continuación,15.300avances efectivos de combate (resto suspendidos por modal). Pausa/lost, ocultación, botones mantenidos, prioridades, límites temporales exactos, resultado, daño, inventario, eventos y guardado local. Módulos originales ejecutados sin modificar, doble exportación byteidéntica.

```text
{result}
```

CPU64 y ASan/UBSan **PASS**, sin warnings. CRC/todos los miembros idénticos, compilación/prueba desde extracción del ZIP y restauración real4corpus→retest→repoda **PASS**.

No recompila juego, i686 ni regresión histórica; sin App/GL/hardware056. Controles amplios diferidos. La validación positiva del usuario en hardware sólo corresponde a0.46, sin métricas inventadas ni extensión automática.

## Respaldo y limpieza

`{Z.name}` — {Z.stat().st_size}bytes, SHA256 `{sha(Z)}`.

ZIP/SHA/recuperación subidos a la carpeta habitualDrive y cotejados porGET independiente de metadatos (tamaño/MD5/parent/no papelera) antes de podar. Acta/verificación se cotejan después; autoridad final qa/closure56.json. Fuentes/tests/exportador/originales/activos/corpus056 sin ejecutables ni corpus históricos podados. Históricos remotos y partidas intactos. Receta qa/pruned56.json y verificación externa. Temporales/dependencias propios retirados después de probar recuperación.

Contrato `reference/GUARDIAN-GATE-1.6.7.md`; prueba `sh tools/check-gate.sh`. Objetivo Linuxi686/SDL2/OpenGL1.4 AtomN270/2GB/GMA950, sin navegador/JSruntime/shaders/FBO/multijugador. Environment pasivo, sin dañoHP ambiental inventado/tallergratis. Sin reestimar avance global.
'''
 (O/(NAME+'.md')).write_text(acta);print('SOURCE_CLEANUP56_PASS=1',flush=True)
def close():
 assert not(Q/'closure56.json').exists()
 b=backup(['zip','sha256','recovery','acta','verification']);frozen();assert 'SOURCE_CLEANUP56_PASS=1'in(Q/'post-cleanup56.log').read_text()
 result={'version':V,'status':'CLOSED_SOURCE_ROUND','game_binary_version':'0.48.0','game_rebuild':False,'QA':'focused64 + ASanUBSan + extraction focused64 + restore4/test/reprune; no game/GL/i686/hardware/full historical','archive':load('source-package56.json'),'backup':b,'cleanup':load('cleanup-result56.json'),'own_temporary_zip_removed_bytes':Z.stat().st_size}
 Z.unlink();write(Q/'closure56.json',result);print('CLOSED_SOURCE56_PASS=1')
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','clean','close'}
 {'pack':pack,'clean':clean,'close':close}[sys.argv[1]]()
