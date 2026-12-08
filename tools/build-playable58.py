#!/usr/bin/env python3
"""Explicit requested executable package from closed source058. Separate staging, no old binary replacement.
No new gameplay binding: exactly two main.cpp build-identity strings differ.
"""
from pathlib import Path
import json,hashlib,shutil,subprocess,os,zipfile,difflib,sys
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.58.0-playable';S=O/NAME;Z=O/(NAME+'.zip')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def run(cmd,cwd=S,env=None):
 print('+',' '.join(map(str,cmd)),flush=True)
 p=subprocess.run(cmd,cwd=cwd,env=env,capture_output=True,text=True)
 print(p.stdout,flush=True)
 if p.stderr:print(p.stderr,file=sys.stderr,flush=True)
 if p.returncode:raise RuntimeError(f'{cmd} exit={p.returncode}')
 return p.stdout
if sys.argv[1]=='prepare':
 assert json.loads((Q/'closure58.json').read_text())['status']=='CLOSED_SOURCE_ROUND'
 assert not S.exists()and not Z.exists()
 S.mkdir();(S/'qa').mkdir();(S/'tests').mkdir();(S/'reference').mkdir()
 for d in ['src','assets']:shutil.copytree(R/d,S/d)
 for p in ['Makefile','jugar.sh','ensayo-acceso.sh']:shutil.copy2(R/p,S/p)
 for p in ['catalog_game_tests.cpp','pc_controls_game_tests.cpp','ship_access_save_tests.cpp']:shutil.copy2(R/'tests'/p,S/'tests'/p)
 for p in ['FORTRESS-INSIDE-1.6.7.md','ORBITAL-WRECK-1.6.7.md']:shutil.copy2(R/'reference'/p,S/'reference'/p)
 original=(R/'src/main.cpp').read_text();patched=original.replace('Voyager native 0.48 prototype','Voyager native 0.58 build - playable base 0.48').replace('Voyager Native 0.48 - base 1.6.7 (parcial)','Voyager Native 0.58 build - juego parcial / base 0.48')
 assert patched!=original and patched.count('0.58')==original.count('0.58')+2
 (S/'src/main.cpp').write_text(patched)
 (S/'qa/main-build-identity.patch').write_text(''.join(difflib.unified_diff(original.splitlines(True),patched.splitlines(True),fromfile='closed058/src/main.cpp',tofile='playable058/src/main.cpp')))
 write(Q/'playable58-baseline.json',{str(p.relative_to(R)):sha(p)for d in ['src','assets','bin']for p in(R/d).rglob('*')if p.is_file()})
 for p in ['jugar.sh','ensayo-acceso.sh']:(S/p).chmod(0o755)
 (S/'LEEME.md').write_text('''# Voyager Native — compilación ejecutable de fuentes 0.58.0

## Alcance real

**Paquete para jugar al prototipo parcial ya integrado.** Recompilado desde las fuentes actuales058 para Linux x86 de32 y64bits; no es un port terminado ni convierte los núcleos separados049–058 en contenido accesible. La base jugable integrada sigue siendo048: no se añaden fortalezas, interiores, vuelo/viajes orbitales o estaciones jugables por recompilar. Se cambian únicamente dos cadenas de identificación de main.cpp para distinguir esta compilación; diff incluido en qa/main-build-identity.patch. Fuentes originales058 y sus ejecutables048 se conservan aparte sin sobrescribir. Sin cambios de guardado24.

## Iniciar

1. Extraer todo el ZIP en una carpeta nueva, conservando `bin/` y `assets/` juntos. No sustituir la instalación anterior ni partidas.
2. Desde esa carpeta:

```sh
chmod +x jugar.sh bin/voyager-native bin/voyager-native-i686
./jugar.sh
```

El lanzador elige64bits en x86_64 y32bits en i386/i686. En Atom N270/Linux32 usa `bin/voyager-native-i686`. Para abrir directamente una partida de prueba: `./jugar.sh --game`. No requiere navegador, Node ni JavaScript. Controles exclusivamente mouse/teclado/mando; ayuda dentro del juego.

## Bibliotecas y compatibilidad

Requiere Linux, SDL2, zlib, libstdc++ y OpenGL1.4. Los binarios son dinámicos, compilados en Debian13/glibc: NO se garantiza su ABI en todas las distribuciones. No incluyen libc ni controladores; no instalar bibliotecas ajenas a tu distribución. Consultar `ldd bin/voyager-native-i686` si no arranca. Si Void usa musl o una glibc/libstdc++ anterior, recompilar en el propio sistema. Fuentes de todos los módulos y Makefile incluidos; no se necesita Node para compilar el juego:

```sh
# En Linux32, con C++17, make, pkg-config, SDL2-devel, Mesa/OpenGL-devel y zlib-devel:
make -B -j1 ARCH=i686 all
# En Linux64:
make -B -j1 all
```

Para compilación cruzada32 en un sistema64, instalar las dependencias32 y configurar PKG_CONFIG_LIBDIR hacia ellas. Se utiliza -march=i686 -mtune=atom -msse2 -mfpmath=sse; no -march=native, shaders o FBO nuevos.

## Verificación y pruebas

`sha256sum -c SHA256SUMS` verifica cada archivo incluido (salvo el propio manifiesto). El SHA externo verifica el ZIP. Se incluyen pruebas seleccionadas de controlesPC, límite App/catálogo y guardado; no los corpus históricos ni la batería completa. El respaldo de desarrollo completo de fuentes058 y sus recuperables se conserva por separado enDrive. No se promete make test completo en este paquete reducido.

Pruebas de esta compilación en64/32: compilación completa, pruebas seleccionadas CPU/SDL/GL1.4 y arranques de menú/intro/partida en tipos normal/garden/scorched/frozen, con recursos extraídos del ZIP. Entorno Xvfb/Mesa por software; no es validación física en Atom/GMA950 ni medida de rendimiento. La prueba positiva del usuario en0.46 no se extrapola. Detalle verificable en qa/build-validation.json y acta externa.

Se conserva el comportamiento habitual de guardado del prototipo; para aislar pruebas personales se pueden definir XDG_DATA_HOME y XDG_CONFIG_HOME a carpetas nuevas. El ZIP no contiene partidas ni configuración personal.
''')
 print('PLAYABLE58_PREPARED=1')
elif sys.argv[1]=='build':
 assert S.is_dir()and not Z.exists()
 validation={'version':'0.58.0-build','source_round':'058','integrated_gameplay_base':'048','new_049_058_gameplay_binding':False,'save_format':24,'architectures':{}}
 env=os.environ.copy();env.update(MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true')
 for bits in [64,32]:
  e=env.copy();args=[];suffix=''
  if bits==32:e['PKG_CONFIG_LIBDIR']='/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig';args=['ARCH=i686'];suffix='-i686'
  output=run(['make','-B','-j1',*args,'all','bin/catalog-game-tests'+suffix,'bin/pc-controls-game-tests'+suffix,'bin/ship-access-save-tests'+suffix],env=e)
  assert 'warning:'not in output
  (S/f'qa/build{bits}.log').write_text(output)
  app=S/('bin/voyager-native'+suffix)
  identity=run(['file',str(app)]);assert f'ELF {bits}-bit'in identity
  deps=run(['ldd',str(app)]);assert 'not found'not in deps
  (S/f'qa/dependencies{bits}.txt').write_text(deps)
  tests={}
  for target in ['catalog-game-tests','pc-controls-game-tests','ship-access-save-tests']:
   cmd=['./bin/'+target+suffix]
   if target!='ship-access-save-tests':cmd=['xvfb-run','-a',*cmd]
   out=run(cmd,env=e);assert 'PASS'in out and 'FAIL'not in out;tests[target]=out
  cli=run([str(app),'--catalog-seed','4'],env=e);json.loads(cli)
  (S/f'qa/catalog{bits}.json').write_text(cli)
  validation['architectures'][str(bits)]={'binary_sha256':sha(app),'bytes':app.stat().st_size,'ELF':identity.strip(),'tests':tests,'catalog_query':'PASS','dependencies':'RESOLVED in build environment; see dependencies file'}
  for p in (S/'bin').iterdir():
   if p.name not in ['voyager-native','voyager-native-i686']:p.unlink()
 write(S/'qa/build-validation.json',validation)
 print('PLAYABLE58_BOTH_BUILDS_PASS=1')
elif sys.argv[1]=='pack':
 assert S.is_dir()and not Z.exists()
 validation=json.loads((S/'qa/build-validation.json').read_text());assert set(validation['architectures'])=={'64','32'}
 base=json.loads((Q/'playable58-baseline.json').read_text())
 for p,h in base.items():assert sha(R/p)==h,p
 for d in ['src','assets']:
  for p in(R/d).rglob('*'):
   if not p.is_file()or str(p.relative_to(R))=='src/main.cpp':continue
   assert p.read_bytes()==(S/p.relative_to(R)).read_bytes(),p
 write(Q/'playable58-built.json',validation)
 (S/'SHA256SUMS').write_text(''.join(sha(p)+'  '+str(p.relative_to(S))+'\n'for p in sorted(S.rglob('*'))if p.is_file()))
 with zipfile.ZipFile(Z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(S.rglob('*')):
   if p.is_file():z.write(p,NAME+'/'+str(p.relative_to(S)))
  assert z.testzip()is None
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 E=Q/'playable58-extracted';assert not E.exists()
 with zipfile.ZipFile(Z)as z:
  for n in z.namelist():assert n.startswith(NAME+'/')and '..'not in Path(n).parts
  z.extractall(E)
 P=E/NAME
 for p in (P/'bin').iterdir():p.chmod(0o755)
 (P/'jugar.sh').chmod(0o755)
 run(['sha256sum','-c','SHA256SUMS'],cwd=P)
 smokes=[]
 env=os.environ.copy();env.update(MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true')
 for bits,suffix in [(64,''),(32,'-i686')]:
  for name,args in [('menu',[]),('intro',['--start-page','intro']),('normal',['--game','--planet-type','normal','--planet-seed','12348']),('garden',['--game','--planet-type','garden','--planet-seed','4','--planet-extra','192']),('scorched',['--game','--planet-type','scorched','--planet-seed','27']),('frozen',['--game','--planet-type','frozen','--planet-seed','0'])]:
   private=Q/f'playable58-profile{bits}-{name}';private.mkdir();e=env.copy();e.update(XDG_DATA_HOME=str(private),XDG_CONFIG_HOME=str(private))
   cmd=['xvfb-run','-a',str(P/('bin/voyager-native'+suffix)),'--frames','60',*args]
   out=run(cmd,cwd=P,env=e);assert 'FRAMES=60 MINED=0 GL_ERRORS=0'in out and f'POINTER_BITS={bits}'in out
   if '--game'in args:assert 'GAME_INITIALIZED=1'in out
   smokes.append({'bits':bits,'mode':name,'frames':60,'GL_ERRORS':0,'output':out})
  # Actual launcher tested from another working directory with absolute assets resolution.
  if bits==64:
   private=Q/'playable58-launcher';private.mkdir();e=env.copy();e.update(XDG_DATA_HOME=str(private),XDG_CONFIG_HOME=str(private))
   out=run(['xvfb-run','-a',str(P/'jugar.sh'),'--frames','3'],cwd=O,env=e);assert 'FRAMES=3 MINED=0 GL_ERRORS=0'in out
 for p,h in base.items():assert sha(R/p)==h,p
 result={'status':'PASS','version':'0.58.0-build','archive':{'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest()},'CRC':'PASS','extracted_all_SHA256':'PASS','launcher_other_cwd':'PASS','smokes':smokes,'builds':validation,'retained048_sources058_assets':'UNCHANGED','hardware':'NOT_TESTED; Xvfb/Mesa only','scope':'same integrated048 gameplay; two identification strings only; source modules049-058 not activated'}
 write(Q/'playable58-package.json',result);write(O/(NAME+'-verification.json'),result)
 note=f'''# Voyager Native — compilación ejecutable058

**Descarga para jugar al prototipo parcial**, con ejecutables Linuxi686 yx86_64 recién compilados desde las fuentes actuales. La base jugable integrada sigue siendo048: recompilar no activa los núcleos049–058, fortalezas, vuelo ni visitas. Sólo dos cadenas de identificación cambian; el diff está incluido. Originales/fuentes058/activos y ejecutables048 conservados sin cambios; guardado24.

## Descargar y ejecutar

Archivo `{Z.name}` ({Z.stat().st_size}bytes). Incluye ambos ejecutables, recursos, lanzador, fuentes/Makefile para reconstruir y pruebas seleccionadas, no corpus históricos ni partidas personales.

Extraer en una carpeta nueva. Desde esa carpeta:

```sh
chmod +x jugar.sh bin/voyager-native bin/voyager-native-i686
./jugar.sh
```

En AtomN270/Linux32 el lanzador usa i686. Si prefieres entrar directo a la partida: `./jugar.sh --game`.

**Compatibilidad:** binarios dinámicos Debian13/glibc, SDL2, zlib, libstdc++ yOpenGL1.4. No se garantiza ABI en cualquier VoidLinux/musl. Si aparece un error de bibliotecas/versiones, usar fuentes incluidas para reconstruir en tu sistema (`make -B -j1 ARCH=i686 all` con dependencias nativas). No copiar libc ajena. Sin navegador/Node en ejecución.

## Verificación realizada

- Compilación completa32/64 desde staging independiente, no copia del binario048.
- Pruebas seleccionadas de guardado, controlesPC/mando virtual y App/catálogo en ambas arquitecturas.
- ZIP/CRC y todos losSHA256 desde extracción;12arranques de60frames cada uno (menú, intro, normal, garden, scorched, frozen ×32/64), todos con0erroresGL1.4 bajoXvfb/Mesa. Lanzador comprobado desde otra carpeta.
- No prueba en hardware físico ni garantía FPS/RAM/compatibilidad ABI del equipo del usuario; no batería histórica completa. Alcance/límites en LEEME.md y verificación externa.

SHA256 ZIP: `{sha(Z)}`. ArchivoSHA externo y manifiesto interno incluidos por separado. SubidaDrive se coteja medianteGET independiente de metadatos; recibos finales locales en qa/playable58-backup.json, posteriores a esta acta inmutable.
'''
 (O/(NAME+'.md')).write_text(note)
 print('PLAYABLE58_PACKAGE_PASS=1',json.dumps(result['archive']),flush=True)
else:raise SystemExit('prepare|build|pack')
