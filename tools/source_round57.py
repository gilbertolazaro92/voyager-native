#!/usr/bin/env python3
"""Source057 only: pack -> first3 uploads/independentGET -> clean -> last2 uploads/GET -> close.
Never rerun a closed round. No game rebuild or historical/remote deletion.
"""
from pathlib import Path
import hashlib,json,shutil,subprocess,sys,zipfile
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas'
V='0.57.0';NAME=f'voyager-native-{V}-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
PARENT='15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def run(c,cwd=R):subprocess.run(c,cwd=cwd,check=True)
def retained():
 changed=[p for p,h in load('baseline57.json').items()if not(R/p).is_file()or sha(R/p)!=h]
 assert not changed,changed
 for p,h in load('runtime48.json')['executables'].items():assert sha(R/p)==h['sha256'],p
 return changed
def frozen():
 for p,h in load('frozen57.json').items():assert(R/p).is_file()and sha(R/p)==h,p
 retained()
def backup(keys):
 b=load('backup57.json')
 for k in keys:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[PARENT]and not a['trashed']
  assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 return b
def pack():
 assert not Z.exists()and not(Q/'closure57.json').exists()
 assert 'FOCUSED_57_PASS=1'in(Q/'focused57.log').read_text()
 assert 'SANITIZERS_57_PASS=1'in(Q/'sanitizer57.log').read_text()
 assert not(Q/'build57.log').read_text()and not(Q/'sanitizer-build57.log').read_text()
 assert load('oracle57.json')['status']=='BYTE_IDENTICAL';retained()
 write(Q/'runtime-retained57.json',{'version':V,'game_binary_version':'0.48.0','game_rebuild':False,'previous_sources_originals_assets':'UNCHANGED from closed056','executables':load('runtime48.json')['executables'],'new_boundary':'orbital wreck placement/identity/record/radio/boarding/doors/rescue/chest; generated guards borrowable by gate056; no new flight/App/render/audio binding','tests':'focused64 ASanUBSan; no game/i686/GL/hardware/full historical regression'})
 corpus=[{'path':str(p.relative_to(R)),'bytes':p.stat().st_size,'sha256':sha(p)}for p in sorted((R/'reference/wreck-1.6.7').glob('*.gz'))];assert len(corpus)==6
 write(Q/'cleanup-plan57.json',{'recoverable':corpus,'policy':'only after own ZIP/SHA/recovery remote independentGET metadata matching local size/MD5/parent/nottrashed'})
 paths=[]
 for root in ['src','tests','tools','assets','reference']:paths += [p for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'delivery-mode.json','baseline57.json','oracle57.json','runtime-retained57.json','cleanup-plan57.json','focused57.log','build57.log','sanitizer57.log','sanitizer-build57.log','oracle57.log','oracle-reexport57.log'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned','runtime48'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 own={a['path']for a in corpus}
 write(Q/'frozen57.json',{str(p.relative_to(R)):sha(p)for p in paths if str(p.relative_to(R))not in own and p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen57.json')
 O.mkdir(exist_ok=True)
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 D=Q/'extracted57';assert not D.exists()
 with zipfile.ZipFile(Z)as z:
  members=z.namelist();assert not any(n.startswith(PREFIX+'bin/')for n in members)
  for n in members:assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  z.extractall(D)
 run(['sh','tools/check-wreck.sh'],D/NAME);frozen()
 summary={'version':V,'delivery':'SOURCE_ONLY','bytes':Z.stat().st_size,'members':len(members),'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'CRC':'PASS','all_members_identical':'PASS','extracted_focused64_build_and_run':'PASS','game_rebuild':False,'game_binaries_in_archive':False,'prior_pruned_corpora':'not included; their previous Drive backups retained','i686_GL_hardware_full_historical':'NOT_RUN'};write(Q/'source-package57.json',summary)
 recovery=f'''# Recuperación de fuentes057

`{Z.name}` — {Z.stat().st_size}bytes; SHA256 `{sha(Z)}`.

No es un nuevo ejecutable. Incluye fuentes/tests/exportadores/originales/activos y6corpus057 (hosts/make/signals/restore/radio/sequences), sin binarios ni corpus históricos podados; éstos siguen en sus respaldosDrive propios. Binarios048/save24 intactos; sin vuelo/visitas orbitales nuevos en App.

1. Verificar `sha256sum -c {NAME}.sha256`, extraer en directorio nuevo sin sobrescribir partidas.
2. `sh tools/check-wreck.sh`: CPU64 sin SDL/App/GL, probado desde extracción.
3. Tras poda: `python3 tools/restore-pruned.py /ruta/{Z.name} --manifest qa/pruned57.json`. Manifiesto también en verificación externa. Si sólo existe ZIP: usar paths/bytes/SHA de qa/cleanup-plan57.json, archive.name={Z.name}, archive.sha256={sha(Z)}, archive.member_prefix={PREFIX}. ZIP no contiene su propia huella final ni recibos futuros.
4. Regenerar `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_wreck.cjs`. Node/canvas sólo desarrollo, originales intactos.
5. Control amplio/integración/i686/GL/hardware diferidos; no ejecutar cierres anteriores. Contrato reference/ORBITAL-WRECK-1.6.7.md; cierre final externo qa/closure57.json.
'''
 (O/(NAME+'-recovery.md')).write_text(recovery)
 print('SOURCE_PACKAGE57_PASS=1',json.dumps(summary),flush=True)
def clean():
 assert not(Q/'cleanup-result57.json').exists()
 b=backup(['zip','sha256','recovery']);frozen();assert sha(Z)==load('source-package57.json')['sha256']
 items=load('cleanup-plan57.json')['recoverable']
 with zipfile.ZipFile(Z)as z:
  for a in items:
   p=R/a['path'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and p.read_bytes()==z.read(PREFIX+a['path'])
  for a in items:(R/a['path']).unlink()
 manifest={'archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'member_prefix':PREFIX,'drive_id':b['files']['zip']['id']},'recoverable':items};write(Q/'pruned57.json',manifest)
 run(['python3','tools/restore-pruned.py',str(Z),'--manifest','qa/pruned57.json']);run(['./bin/wreck-tests'])
 for a in items:assert sha(R/a['path'])==a['sha256'];(R/a['path']).unlink()
 removed=[]
 for p in [R/'bin/wreck-tests',Q/'sanitizer57',Q/'extracted57',Q/'oracle-reexport57',R/'node_modules']:
  if not p.exists():continue
  size=sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size;removed.append({'path':str(p.relative_to(R)),'bytes':size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen()
 summary={'recoverables_removed':len(items),'recoverable_bytes':sum(a['bytes']for a in items),'scratch_removed':removed,'scratch_bytes':sum(a['bytes']for a in removed),'restore_probe':'source057 ZIP -> six own corpora -> focused64 PASS -> reprune','prior_sources_originals_assets_runtime':'UNCHANGED','scope':'no game/GL/i686/hardware/full historical regression'};write(Q/'cleanup-result57.json',summary)
 proof={'version':V,'status':'FOCUSED_SOURCE_AND_CLEANUP_PASS','archive':load('source-package57.json'),'runtime':load('runtime-retained57.json'),'oracle':load('oracle57.json'),'coverage':load('../reference/wreck-1.6.7/manifest.json'),'cleanup':summary,'recovery_manifest':manifest,'first3_backups':b['files'],'later_receipts':'recorded subsequently in qa/closure57.json; not in immutable external proof'};write(O/(NAME+'-verification.json'),proof)
 result=next(s for s in(Q/'focused57.log').read_text().splitlines()if s.startswith('WRECK57_PASS'))
 acta=f'''# Voyager Native — ronda057 de fuentes

## Implementado

- Pecio Nácar sobre anfitrión orbital determinista, sin crear un nuevo planeta/estación de catálogo; identidad/serial/cinta y botín8slots, custodios loom/spool, restauración por sello y remanentes limitados al botín original.
- Señal conocida por cuerpo con prioridad de estado vivo sobre progreso, radio/escucha/receptor y eventos originales como datos.
- Atraque y registro/restauración a bordo; amarre/desamarre1.6s, tránsito entre collar/loom/spool con puerta de vuelta, registro/cinta y rescate al collar con máximos del traje dados por el dueño.
- Cofre orbital: acceso físico revalidado, retirada parcial con capacidad/favoritos y conservación de sobrantes; sin depósitos, créditos ni munición inventados.
- Guardias generados prestables por referencia al resolver056; composición nativa generación→diálogo acertado/fallido→registro/restauración probada sin copiar guardias.

**Fuentes, no nueva entrega jugable.** No vuelo, navegación/combustible, visitas orbitales en App, integración de progreso/slots, arte/paneles/HUD, audio real o sampler SDL nuevos. SóloPC, sin táctil ni multijugador. State es modelo CPU explícito; el dueño aplica clearField/dispatch y aporta canNavigate/máximos del traje. Mantiene recortes heredados de pose/restos, sin nueva garantía de roundtrip/ABI/migración. Fuentes anteriores, originales, activos y ambos ejecutables048 intactos; save24 sin cambios.

## Validación enfocada

1.440casos de anfitrión,6.912construcciones/restauraciones,2.048señales,3.072restauraciones de cabina,512combinaciones de radio y64secuencias/3.712acciones. Originales ejecutados intactos, doble exportación byteidéntica. Snapshot completo del núcleo, límites exactos y rechazos, puertas/amarre/rescate/cofre, conservación de recursos y composición con diálogo056. Catálogos originales y casos sintéticos vacíos/de una familia explícitos.

```text
{result}
```

CPU64 y ASan/UBSan **PASS**, sin warnings. CRC/todos los miembros idénticos, compilación/prueba desde extracción y restauración real6corpus→retest→repoda **PASS**. Los snapshots del oráculo copian moor por valor para evitar alias entre pasos.

No recompila juego, i686 ni regresión histórica; sin App/GL/hardware057. Controles amplios diferidos. La validación positiva del usuario en hardware sólo corresponde a0.46; sin métricas inventadas ni extensión automática.

## Respaldo y limpieza

`{Z.name}` — {Z.stat().st_size}bytes; SHA256 `{sha(Z)}`.

ZIP/SHA/recuperación subidos a la carpeta habitualDrive y cotejados porGET independiente de metadatos (tamaño/MD5/parent/no papelera) antes de podar. Acta/verificación se cotejan después; autoridad final qa/closure57.json. Fuentes/tests/exportador/originales/activos/corpus057 sin ejecutables ni corpus históricos podados. Históricos remotos y partidas intactos. Manifiesto qa/pruned57.json y verificación externa; temporales/dependencias propios retirados tras probar recuperación.

Contrato `reference/ORBITAL-WRECK-1.6.7.md`; prueba `sh tools/check-wreck.sh`. Objetivo Linuxi686/SDL2/OpenGL1.4 AtomN270/2GB/GMA950, sin navegador/JSruntime/shaders/FBO. Environment pasivo, sin dañoHP ambiental inventado/tallergratis. Sin reestimar avance global por módulos/tests.
'''
 (O/(NAME+'.md')).write_text(acta);print('SOURCE_CLEANUP57_PASS=1',flush=True)
def close():
 assert not(Q/'closure57.json').exists()
 b=backup(['zip','sha256','recovery','acta','verification']);frozen();assert 'SOURCE_CLEANUP57_PASS=1'in(Q/'post-cleanup57.log').read_text()
 result={'version':V,'status':'CLOSED_SOURCE_ROUND','game_binary_version':'0.48.0','game_rebuild':False,'QA':'focused64 + ASanUBSan + extraction focused64 + restore6/test/reprune; no game/GL/i686/hardware/full historical','archive':load('source-package57.json'),'backup':b,'cleanup':load('cleanup-result57.json'),'own_temporary_zip_removed_bytes':Z.stat().st_size}
 Z.unlink();write(Q/'closure57.json',result);print('CLOSED_SOURCE57_PASS=1')
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','clean','close'}
 {'pack':pack,'clean':clean,'close':close}[sys.argv[1]]()
