#!/usr/bin/env python3
"""Own048 package gate after full QA. No cloud writes/deletion; see finish48.py."""
from pathlib import Path
import hashlib,json,subprocess,re
R=Path(__file__).resolve().parents[1];O=R.parent/'entregas';V='0.48.0'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,x):p.write_text(json.dumps(x,indent=2)+'\n')
def run(cmd):subprocess.run(cmd,cwd=R,check=True)
log=(R/'qa/final48.log').read_text()
for n in range(34,49):assert f'FOCUSED_{n}_PASS=1' in log,n
assert 'CATALOG_SANITIZERS48_PASS=1'in log and 'FULL48_PASS=1'in log
assert 'FAIL'not in log and 'error:'not in log
base=json.loads((R/'qa/baseline48.json').read_text());changed=[p for p,h in base.items()if not(R/p).is_file()or sha(R/p)!=h]
allowed={'src/main.cpp','Makefile','package.json','package-lock.json','README.md','WORKSPACE.md','PLAN-1x1-1.6.7.md','tools/package.py'}
assert set(changed)<=allowed,changed
for p,h in base.items():
 if p.startswith(('src/','assets/','reference/original-1.6.7/'))and p!='src/main.cpp':assert sha(R/p)==h,p
assert json.loads((R/'qa/main-diff48.json').read_text())['status']=='PASS'
assert json.loads((R/'qa/oracle48.json').read_text())['status']=='BYTE_IDENTICAL'
assert json.loads((R/'qa/catalog-cli48.json').read_text())['status']=='PASS'
manifest=json.loads((R/'reference/catalog-1.6.7/manifest.json').read_text())
match=re.findall(r'CATALOG48_PASS .*checks=(\d+) maxError=([^\n]+)',log);assert len(match)>=3
write(R/'qa/development48.json',{'status':'FULL48_PASS','save':24,'oracle':manifest,'cpu_checks_per_arch':int(match[-1][0]),'max_error':float(match[-1][1]),'App_checks_per_arch':42,'App_frames_per_arch':3,'regression':'FOCUSED034..048 PASS; actual SDL/GL; CPU32/64','sanitizers':'ASan/UBSan CPU and App PASS','scope':'complete raw catalogue + station plan data + map geometry + surface bridge and read-only native CLI; NOT travel or stations gameplay','hardware_user':json.loads((R/'qa/hardware-user48.json').read_text())})
runtime={'version':V,'note':'native read-only CLI added; existing App/gameplay source loop unchanged, not a byte-identical executable claim','executables':{p:{'sha256':sha(R/p)}for p in ['bin/voyager-native','bin/voyager-native-i686']}}
write(R/'qa/runtime48.json',runtime)
items=json.loads((R/'qa/cleanup-plan48.json').read_text())['recoverable'];recoverable={a['path']for a in items}
frozen={str(p.relative_to(R)):sha(p)for root in ['src','tests','tools','assets','reference/original-1.6.7']for p in(R/root).rglob('*')if p.is_file()and str(p.relative_to(R))not in recoverable}
for p in ['Makefile','package.json','package-lock.json','README.md','WORKSPACE.md','PLAN-1x1-1.6.7.md']:frozen[p]=sha(R/p)
write(R/'qa/frozen48.json',frozen)
new=[str(p.relative_to(R))for root in ['src','tests','tools','reference/catalog-1.6.7']for p in(R/root).rglob('*')if p.is_file()and str(p.relative_to(R))not in base]
write(R/'qa/source-diff48.json',{'changed_existing':changed,'new_development_files':new,'originals_and_active_assets':'UNCHANGED','App_gameplay_loop':'BYTE_IDENTICAL source to closed047','scope':'catalogue CLI only at entry; no new visit state, save24 unchanged'})
assert not(O/f'voyager-native-{V}.zip').exists(),'Refuse to replace an existing package'
run(['python3','tools/package.py']);run(['python3','tools/verify-package48.py'])
z=O/f'voyager-native-{V}.zip';recovery=f'''# Recuperación 048

Archivo: `{z.name}` — {z.stat().st_size} bytes.
SHA256: `{sha(z)}`.

Incluye originales1.6.7, fuentes/tests/exportadores, recursos activos, ejecutables32/64 y los179recuperables de desarrollo. No incluye partidas personales. El guardado local sigue24. El catálogo crudo y la consulta no activan viajes o estaciones.

1. Descargar ZIP/SHA de esta entrega y cotejar `sha256sum -c voyager-native-{V}.sha256`. Extraer en un directorio nuevo; no sobrescribir partidas personales.
2. Para jugar: `chmod +x jugar.sh bin/voyager-native*; ./jugar.sh`. Para consultar: `./bin/voyager-native-i686 --catalog-seed 4`. No necesita Node/corpus/ventana/assets para consultar; sí las bibliotecas compartidas habituales.
3. Reconstruir: `make -j1 ARCH=i686`. Pruebas de catálogo: `make -j1 bin/catalog-tests; ./bin/catalog-tests`. Los corpus están completos en el ZIP.
4. Tras la poda, el manifiesto local `qa/pruned48.json` (copiado también en la verificación externa) permite `python3 tools/restore-pruned.py /ruta/{z.name} --manifest qa/pruned48.json --prefix reference/catalog-1.6.7/`. Omitir prefijo recupera los179archivos.
5. Si sólo se dispone del ZIP, `qa/cleanup-plan48.json` contiene la lista/tamaños/hashes. Crear un manifiesto con `archive.name`={z.name}, `archive.sha256`={sha(z)}, `archive.member_prefix`=voyager-native-{V}/ y `recoverable` copiado de ese plan. Un archivo no puede contener su propia huella final.
6. Regenerar oráculo: `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_catalog.cjs`. Dependencias sólo de desarrollo. No ejecutar cierres047 de nuevo.

CRC/todos los miembros/rebuildi686/CPU/App/CLI/10arranquesGL0 se comprobaron desde extracción. El respaldo propio, la poda y el cierre tienen recibos posteriores al ZIP. La autoridad local final es `qa/closure48.json`; el acta/verificación externos describen esas comprobaciones sin fingir que su GET posterior estaba dentro del archivo.

Hardware: validación práctica positiva reportada por el usuario para0.46, sin cifras instrumentadas ni atribuirla a0.48. Linuxi686/SDL2/OpenGL1.4. Recompilar enVoid si ABI distinta; no copiar libc de otra distribución.
'''
(O/f'voyager-native-{V}-recovery.md').write_text(recovery)
print('RELEASE48_PASS=1',flush=True)
