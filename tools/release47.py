#!/usr/bin/env python3
"""One-shot047 package gate, no cloud writes or deletion. Run only after FULL47_PASS."""
from pathlib import Path
import hashlib,json,subprocess,zipfile
R=Path(__file__).resolve().parents[1];O=R.parent/'entregas';V='0.47.0'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,x):p.write_text(json.dumps(x,indent=2)+'\n')
def run(cmd):subprocess.run(cmd,cwd=R,check=True)
log=(R/'qa/final47.log').read_text()
for n in range(34,48):assert f'FOCUSED_{n}_PASS=1' in log,n
assert 'WATCH_SANITIZERS47_PASS=1' in log and 'FULL47_PASS=1' in log and 'FINAL_SOURCE47_PASS=1' in log
assert 'FAIL' not in log and 'error:' not in log
base=json.loads((R/'qa/baseline47.json').read_text())
changed=[p for p,h in base.items()if not (R/p).is_file()or sha(R/p)!=h]
allowed={'Makefile','package.json','package-lock.json','README.md','WORKSPACE.md','PLAN-1x1-1.6.7.md','tools/package.py'}
assert set(changed)<=allowed,changed
assert json.loads((R/'qa/oracle47.json').read_text())['status']=='BYTE_IDENTICAL'
for p,h in base.items():
 if p.startswith(('src/','assets/','reference/original-1.6.7/')):assert sha(R/p)==h,p
runtime=json.loads((R/'qa/runtime-unchanged47.json').read_text())
for p,h in runtime['executables'].items():assert sha(R/p)==h['sha256'],p
pruned=json.loads((R/'qa/cleanup-plan47.json').read_text())['recoverable'];recoverable={a['path']for a in pruned}
frozen={str(p.relative_to(R)):sha(p)for root in ['src','tests','tools','assets','reference/original-1.6.7']for p in (R/root).rglob('*')if p.is_file()and str(p.relative_to(R))not in recoverable}
for p in ['Makefile','package.json','package-lock.json','README.md','WORKSPACE.md','PLAN-1x1-1.6.7.md']:frozen[p]=sha(R/p)
write(R/'qa/frozen47.json',frozen)
new=[str(p.relative_to(R))for root in ['src','tests','tools','reference/meadow-watch-1.6.7']for p in (R/root).rglob('*')if p.is_file()and str(p.relative_to(R))not in base]
write(R/'qa/source-diff47.json',{'changed_existing':changed,'new_development_files':new,'existing_runtime_sources':'UNCHANGED','originals_and_active_assets':'UNCHANGED','runtime_executables_vs_closed046':'BYTE_IDENTICAL','scope':'staged risk and physical watch core; NOT a playable new encounter'})
write(R/'qa/development47.json',{'status':'FULL47_PASS','save':24,'risk_cases':2300,'watch_cases':3952,'plans':444,'natural_positive_variants':72,'synthetic_positive_variants':372,'motion_rows':14560,'cpu_checks_per_arch':267456,'max_error':9.09495e-13,'negative_App_checks_per_arch':18,'negative_App_frames_per_arch':3,'regression':'FOCUSED034..047 PASS; actual SDL/GL; CPU32/64','sanitizers':'ASan/UBSan CPU and negative App PASS','runtime_change':'none','scope':'backend prerequisite only'})
assert not (O/f'voyager-native-{V}.zip').exists(),'Refuse to replace an existing package'
run(['python3','tools/package.py'])
run(['python3','tools/verify-package47.py'])
z=O/f'voyager-native-{V}.zip'
recovery=f'''# Recuperación047 — núcleo preparatorio, juego046 sin cambios

Archivo: `{z.name}`. Tamaño: {z.stat().st_size}bytes.
SHA256: `{sha(z)}`.

El ZIP contiene fuentes originales, fuentes nativas, assets activos, ejecutables32/64, pruebas/exportadores y los175recuperables de desarrollo. El juego no necesita Node ni los corpus. Guardado24; sin nuevas patrullas jugables en jardines locales. No sobrescribir partidas personales al extraer.

1. Descargar el ZIP047 y el archivo `.sha256` de la misma entrega y cotejar con `sha256sum -c`.
2. Extraer en un directorio nuevo. Para jugar: `chmod +x jugar.sh bin/voyager-native*; ./jugar.sh`. En Void recompilar si la ABI difiere; no copiar libcDebian.
3. Para reconstruir: `make -j1 ARCH=i686`. Para el núcleo047: `make -j1 bin/meadow-watch-tests; ./bin/meadow-watch-tests`. Los corpus están en el ZIP completo.
4. Tras una limpieza local, el manifiesto exacto está en `qa/pruned47.json` y en el documento de verificación externo. Ejecutar `python3 tools/restore-pruned.py /ruta/{z.name} --manifest qa/pruned47.json --prefix reference/meadow-watch-1.6.7/`. Omitir el prefijo recupera todos los175archivos.
5. Si sólo se dispone del ZIP, `qa/cleanup-plan47.json` contiene la lista de175recuperables con tamaños/hashes. Crear un manifiesto con `archive.name`={z.name}, `archive.sha256`={sha(z)}, `archive.member_prefix`=voyager-native-{V}/ y `recoverable` copiado de ese plan. No modificar el ZIP para insertar su propia huella.
6. Para regenerar el oráculo: `npm ci --ignore-scripts` y `node --experimental-vm-modules tools/export_meadow_watch.cjs`. Dependencias sólo de desarrollo. No ejecutar scripts de cierre046.

La comprobación de CRC, miembros idénticos y rebuildi686 desde extracción está en `qa/package-final47.json` y el acta externa. Respaldo y poda se acreditan después del ZIP; `qa/closure47.json` local es la autoridad del cierre, no una promesa pregrabada dentro del paquete.
'''
(O/f'voyager-native-{V}-recovery.md').write_text(recovery)
print('RELEASE47_PASS=1',flush=True)
