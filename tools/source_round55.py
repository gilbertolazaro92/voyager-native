#!/usr/bin/env python3
"""Source055 only: pack -> first3 uploads/independentGET -> clean -> last2 uploads/GET -> close.
Never rerun a closed round. No game rebuild or historical/remote deletion.
"""
from pathlib import Path
import hashlib,json,shutil,subprocess,sys,zipfile
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas'
V='0.55.0';NAME=f'voyager-native-{V}-source';Z=O/(NAME+'.zip');PREFIX=NAME+'/'
PARENT='15wFQPGpBxWd05Y2fQ3AlKrn_fKD5yLX8'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(n):return json.loads((Q/n).read_text())
def write(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def run(c,cwd=R):subprocess.run(c,cwd=cwd,check=True)
def retained():
 changed=[p for p,h in load('baseline55.json').items()if not(R/p).is_file()or sha(R/p)!=h]
 assert not changed,changed
 for p,h in load('runtime48.json')['executables'].items():assert sha(R/p)==h['sha256'],p
 return changed
def frozen():
 for p,h in load('frozen55.json').items():assert(R/p).is_file()and sha(R/p)==h,p
 retained()
def backup(keys):
 b=load('backup55.json')
 for k in keys:
  a=b['files'][k];p=O/a['name'];assert a['independent_get']=='PASS'and a['parents']==[PARENT]and not a['trashed']
  assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and hashlib.md5(p.read_bytes()).hexdigest()==a['md5'],k
 return b
def pack():
 assert not Z.exists()and not(Q/'closure55.json').exists()
 assert 'FOCUSED_55_PASS=1'in(Q/'focused55.log').read_text()
 assert 'SANITIZERS_55_PASS=1'in(Q/'sanitizer55.log').read_text()
 assert not(Q/'build55.log').read_text()and not(Q/'sanitizer-build55.log').read_text()
 assert load('oracle55.json')['status']=='BYTE_IDENTICAL';retained()
 write(Q/'runtime-retained55.json',{'version':V,'game_binary_version':'0.48.0','game_rebuild':False,'previous_sources_originals_assets':'UNCHANGED from closed054','executables':load('runtime48.json')['executables'],'new_boundary':'PC snapshot -> native sight -> stepWatch054; no new SDL sampler/App/render/audio/guardOf binding','tests':'focused64 ASanUBSan; no game/i686/GL/hardware/full historical regression'})
 corpus=[{'path':str(p.relative_to(R)),'bytes':p.stat().st_size,'sha256':sha(p)}for p in sorted((R/'reference/watch-pc-1.6.7').glob('*.gz'))];assert len(corpus)==3
 write(Q/'cleanup-plan55.json',{'recoverable':corpus,'policy':'only after own ZIP/SHA/recovery remote independentGET metadata matching local size/MD5/parent/nottrashed'})
 paths=[]
 for root in ['src','tests','tools','assets','reference']:paths += [p for p in(R/root).rglob('*')if p.is_file()and '__pycache__'not in p.parts]
 paths += [p for p in R.iterdir()if p.is_file()and(p.suffix in {'.md','.json','.sh'}or p.name=='Makefile')]
 names={'delivery-mode.json','baseline55.json','oracle55.json','runtime-retained55.json','cleanup-plan55.json','focused55.log','build55.log','sanitizer55.log','sanitizer-build55.log','oracle55.log','oracle-reexport55.log'}
 names|={p.name for p in Q.glob('*.json')if p.name.startswith(('closure','backup','pruned','runtime48'))}
 paths += [Q/n for n in sorted(names)if(Q/n).is_file()]
 own={a['path']for a in corpus}
 write(Q/'frozen55.json',{str(p.relative_to(R)):sha(p)for p in paths if str(p.relative_to(R))not in own and p.parts[len(R.parts)]!='qa'});paths.append(Q/'frozen55.json')
 O.mkdir(exist_ok=True)
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(set(paths)):assert not p.is_symlink();z.write(p,PREFIX+str(p.relative_to(R)))
  assert z.testzip()is None
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 D=Q/'extracted55';assert not D.exists()
 with zipfile.ZipFile(Z)as z:
  members=z.namelist();assert not any(n.startswith(PREFIX+'bin/')for n in members)
  for n in members:assert n.startswith(PREFIX)and '..'not in Path(n).parts and z.read(n)==(R/n[len(PREFIX):]).read_bytes(),n
  z.extractall(D)
 run(['sh','tools/check-watch-pc.sh'],D/NAME);frozen()
 summary={'version':V,'delivery':'SOURCE_ONLY','bytes':Z.stat().st_size,'members':len(members),'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'CRC':'PASS','all_members_identical':'PASS','extracted_focused64_build_and_run':'PASS','game_rebuild':False,'game_binaries_in_archive':False,'prior_pruned_corpora':'not included; their previous Drive backups retained','i686_GL_hardware_full_historical':'NOT_RUN'};write(Q/'source-package55.json',summary)
 recovery=f'''# Recuperación de fuentes055

`{Z.name}` — {Z.stat().st_size}bytes; SHA256 `{sha(Z)}`.

No es un nuevo ejecutable. Incluye fuentes/tests/exportadores/originales/activos y3corpus055; no binarios ni corpus históricos ya podados, que siguen en sus respaldosDrive propios. Binarios048 y save24 intactos. No instala puntería/combate interior en App.

1. Verificar `sha256sum -c {NAME}.sha256`, extraer en directorio nuevo sin sobrescribir partidas.
2. `sh tools/check-watch-pc.sh`: CPU64 sin SDL/App/GL. Se probó desde extracción.
3. Tras poda: `python3 tools/restore-pruned.py /ruta/{Z.name} --manifest qa/pruned55.json`. Manifiesto también en verificación externa. Si sólo existe ZIP: usar paths/bytes/SHA de qa/cleanup-plan55.json, archive.name={Z.name}, archive.sha256={sha(Z)}, archive.member_prefix={PREFIX}. El ZIP no incluye su propia huella final ni recibos futuros.
4. Regenerar: `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_watch_pc.cjs`. Node/canvas sólo desarrollo; originales intactos, export privado añadido sólo en VM.
5. Control amplio/integración/32bits/GL/hardware diferidos; no ejecutar cierres anteriores. Contrato reference/WATCH-PC-1.6.7.md. Evidencia final externa qa/closure55.json.
'''
 (O/(NAME+'-recovery.md')).write_text(recovery)
 print('SOURCE_PACKAGE55_PASS=1',json.dumps(summary),flush=True)
def clean():
 assert not(Q/'cleanup-result55.json').exists()
 b=backup(['zip','sha256','recovery']);frozen();assert sha(Z)==load('source-package55.json')['sha256']
 items=load('cleanup-plan55.json')['recoverable']
 with zipfile.ZipFile(Z)as z:
  for a in items:
   p=R/a['path'];assert p.stat().st_size==a['bytes']and sha(p)==a['sha256']and p.read_bytes()==z.read(PREFIX+a['path'])
  for a in items:(R/a['path']).unlink()
 manifest={'archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'member_prefix':PREFIX,'drive_id':b['files']['zip']['id']},'recoverable':items};write(Q/'pruned55.json',manifest)
 run(['python3','tools/restore-pruned.py',str(Z),'--manifest','qa/pruned55.json']);run(['./bin/watch-pc-tests'])
 for a in items:assert sha(R/a['path'])==a['sha256'];(R/a['path']).unlink()
 removed=[]
 for p in [R/'bin/watch-pc-tests',Q/'sanitizer55',Q/'extracted55',Q/'oracle-reexport55',R/'node_modules']:
  if not p.exists():continue
  size=sum(x.stat().st_size for x in p.rglob('*')if x.is_file())if p.is_dir()else p.stat().st_size;removed.append({'path':str(p.relative_to(R)),'bytes':size})
  if p.is_dir():shutil.rmtree(p)
  else:p.unlink()
 frozen()
 summary={'recoverables_removed':len(items),'recoverable_bytes':sum(a['bytes']for a in items),'scratch_removed':removed,'scratch_bytes':sum(a['bytes']for a in removed),'restore_probe':'source055 ZIP -> three own corpora -> focused64 PASS -> reprune','prior_sources_originals_assets_runtime':'UNCHANGED','scope':'no game/GL/i686/hardware/full historical regression'};write(Q/'cleanup-result55.json',summary)
 proof={'version':V,'status':'FOCUSED_SOURCE_AND_CLEANUP_PASS','archive':load('source-package55.json'),'runtime':load('runtime-retained55.json'),'oracle':load('oracle55.json'),'coverage':load('../reference/watch-pc-1.6.7/manifest.json'),'cleanup':summary,'recovery_manifest':manifest,'first3_backups':b['files'],'later_receipts':'recorded subsequently in qa/closure55.json; not in immutable external proof'};write(O/(NAME+'-verification.json'),proof)
 result=next(s for s in(Q/'focused55.log').read_text().splitlines()if s.startswith('WATCH_PC55_PASS'))
 acta=f'''# Voyager Native — ronda055 de fuentes

## Implementado

- Puntería interior para teclado, ratón y mando: snapshot PC explícito, dirección, conversión renderer/mundo, memoria de stick/umbral0.22 y asistencia angular limitada original.
- Mano EVA armada a escala0.74, ángulo en rejilla2° y boca de herramienta sin rasterizar ni llenar cachés; cotejada también con tool::weapon/tip.
- Adapter CPU que calcula la mira nativamente y alimenta stepWatch054 en el orden original. Ya no necesita que el oráculo suministre Aim como entrada. Devuelve estado/eventos de datos, sin reproducir audio.

**Fuentes, no nueva entrega jugable.** No conecta sampler SDL ni guardOf, gestión/visitas de interiores, render/HUD/audio o App. Tool/Memory/Runtime por dueño correcto; Memory se reinicia al sustituir herramienta y Runtime al cambiar de sala incluso si comparte kind. Sin táctil ni deuda táctil. Todos los fuentes previos, originales, activos y ambos ejecutables048 intactos; save24 sin cambios. Conserva límites054 de restauración/pose/restos, sin garantía nueva de roundtrip/ABI/migración.

## Validación enfocada

72secuencias×220pasos,12.022 consultas de sight y440 casos de asistencia. Tres modos, release, ocultación/toggles, umbral0.22, caras/poses, escalas renderer/mundo, bordes exactos de visibilidad y dirección; compara mano/boca/ángulo, memoria, estado mecánico, daño, inventario y eventos contra las funciones originales. Export privado de sight sólo añadido en VM, sin editar originales. Doble exportación completa byteidéntica.

```text
{result}
```

CPU64 y ASan/UBSan **PASS**, sin warnings. CRC/todos los miembros idénticos, compilación/prueba desde extracción del ZIP y restauración real3corpus→retest→repoda **PASS**. La diferencia de una ULP de std::hypot justo en0.22 se detectó y se resolvió conservando la suma escalada compensada de Math.hypot.

No se recompiló juego, i686 ni batería histórica; no App/GL/hardware055. Controles amplios diferidos. La prueba positiva del usuario en hardware corresponde sólo a0.46, sin métricas inventadas ni extensión automática.

## Respaldo y limpieza

`{Z.name}` — {Z.stat().st_size}bytes, SHA256 `{sha(Z)}`.

ZIP/SHA/recuperación subidos a la carpeta habitualDrive y cotejados porGET independiente de metadatos (tamaño/MD5/parent/no papelera) antes de podar. Acta y verificación se cotejan después; autoridad final qa/closure55.json. Fuentes/tests/exportador/originales/activos/corpus055, sin ejecutables ni corpus históricos podados. Históricos remotos y partidas intactos. Receta de recuperación en qa/pruned55.json y verificación externa. Temporales/dependencias propios retirados después de probar recuperación.

Contrato `reference/WATCH-PC-1.6.7.md`; prueba `sh tools/check-watch-pc.sh`. Objetivo Linuxi686/SDL2/OpenGL1.4 AtomN270/2GB/GMA950, sin navegador/JSruntime/shaders/FBO/multijugador. Environment pasivo, sin dañoHP ambiental inventado/tallergratis. Sin reestimar avance global.
'''
 (O/(NAME+'.md')).write_text(acta);print('SOURCE_CLEANUP55_PASS=1',flush=True)
def close():
 assert not(Q/'closure55.json').exists()
 b=backup(['zip','sha256','recovery','acta','verification']);frozen();assert 'SOURCE_CLEANUP55_PASS=1'in(Q/'post-cleanup55.log').read_text()
 result={'version':V,'status':'CLOSED_SOURCE_ROUND','game_binary_version':'0.48.0','game_rebuild':False,'QA':'focused64 + ASanUBSan + extraction focused64 + restore3/test/reprune; no game/GL/i686/hardware/full historical','archive':load('source-package55.json'),'backup':b,'cleanup':load('cleanup-result55.json'),'own_temporary_zip_removed_bytes':Z.stat().st_size}
 Z.unlink();write(Q/'closure55.json',result);print('CLOSED_SOURCE55_PASS=1')
if __name__=='__main__':
 assert len(sys.argv)==2 and sys.argv[1]in {'pack','clean','close'}
 {'pack':pack,'clean':clean,'close':close}[sys.argv[1]]()
