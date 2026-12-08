#!/usr/bin/env python3
"""Explicit one-round i686-only playable build. Never touches historical bin/ or auto-builds64."""
from pathlib import Path
import os,sys,json,subprocess,hashlib,shutil,zipfile,difflib,time
R=Path(__file__).resolve().parents[1];Q=R/'qa';O=R.parent/'entregas';NAME='voyager-native-0.74.0-i686';S=O/NAME;Z=O/(NAME+'.zip')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,x):p.write_text(json.dumps(x,indent=2,ensure_ascii=False)+'\n')
def run(cmd,cwd=S,env=None):
 print('+',' '.join(map(str,cmd)),flush=True)
 p=subprocess.run(cmd,cwd=cwd,env=env,capture_output=True,text=True)
 print(p.stdout,flush=True)
 if p.stderr:print(p.stderr,file=sys.stderr,flush=True)
 if p.returncode or p.stderr:raise RuntimeError(f'{cmd} exit={p.returncode} stderr={p.stderr[-1000:]}')
 return p.stdout
E=os.environ.copy();E.update(PKG_CONFIG_LIBDIR='/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig',MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true',LIBGL_ALWAYS_SOFTWARE='1')
if sys.argv[1]=='prepare':
 assert not S.exists() and not Z.exists();S.mkdir();(S/'qa').mkdir();(S/'tests').mkdir();(S/'reference').mkdir()
 for d in ['src','assets']:shutil.copytree(R/d,S/d)
 shutil.copy2(R/'Makefile',S/'Makefile')
 for n in ['mining65_game_tests.cpp','stellar66_game_tests.cpp','pc_controls_game_tests.cpp','ship_access_save_tests.cpp']:shutil.copy2(R/'tests'/n,S/'tests'/n)
 original=(R/'src/main.cpp').read_text();patched=original
 for a,b in [('0.66 - BASE 1.6.11 / PARCIAL','0.74 i686 - APP 066 / PARCIAL'),('Voyager native 0.60 prototype','Voyager native 0.74 i686 build / App066 partial'),('Voyager Native 0.60 - base 1.6.7 (parcial)','Voyager Native 0.74 i686 - App066 / base 1.6.11 parcial')]:
  assert patched.count(a)==1;patched=patched.replace(a,b)
 (S/'src/main.cpp').write_text(patched)
 (S/'qa/main-build-identity.patch').write_text(''.join(difflib.unified_diff(original.splitlines(True),patched.splitlines(True),fromfile='source074/src/main.cpp',tofile='i686074/src/main.cpp')))
 (S/'jugar.sh').write_text('''#!/bin/sh
set -eu
BASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
# Explicit hardware test package: ALWAYS i686, even on x86_64. No64-bit fallback.
exec "$BASE/bin/voyager-native-i686" --assets "$BASE/assets" "$@"
''');(S/'jugar.sh').chmod(0o755)
 (S/'recompilar-i686.sh').write_text('''#!/bin/sh
set -eu
cd "$(dirname "$0")"
# Dependencies must be for the target32 ABI. This script never builds64.
exec make -B -j1 ARCH=i686 all
''');(S/'recompilar-i686.sh').chmod(0o755)
 (S/'LEEME.md').write_text('''# Voyager Native 0.74 — prueba de hardware i686

Paquete ejecutable completo del **prototipo parcial integrado App066**, con las correcciones de minería065 y el atlas estelar066. Incluye recursos y fuentes C++17. No requiere navegador, Node ni JavaScript en ejecución. **Sólo32 bits esta vez**, por petición del usuario; no cambia la política de futuras rondas. Los módulos067–074 siguen sin escena jugable: este paquete NO activa vuelo orbital, viajes, servicios de astillero ni un guardado nuevo. Las tres cadenas de identidad de la App se ajustan sólo en esta copia de compilación; diff en qa/main-build-identity.patch. No sustituye binarios048 ni el paquete058.

## Arrancar

Extraer en una carpeta NUEVA, sin sobrescribir partidas o instalaciones anteriores:

```sh
chmod +x jugar.sh bin/voyager-native-i686
./jugar.sh
# Para saltar al prototipo de superficie:
./jugar.sh --game
# Verificar integridad de todos los archivos del paquete:
sha256sum -c SHA256SUMS
```

El lanzador usa SIEMPRE el binario i686 incluso en un host64. Teclado, ratón y mando; ayuda en el juego. Para aislar las pruebas de las partidas habituales:

```sh
mkdir -p "$PWD/perfil-prueba"
XDG_DATA_HOME="$PWD/perfil-prueba" XDG_CONFIG_HOME="$PWD/perfil-prueba" ./jugar.sh
```

## Requisitos reales y ABI

Linux x86 con **SSE2** (objetivo AtomN270), SDL2, OpenGL1.4, zlib y libstdc++. Binario ELF32 DINÁMICO, generado en Debian13/glibc2.41; no incluye libc ni drivers. NO se garantiza ejecución en Void antiguo, musl o glibc/libstdc++ más antiguas. En Linux64 se necesitan además el loader y bibliotecas32. No instalar libc de otra distribución. Si falla:

```sh
file bin/voyager-native-i686
ldd bin/voyager-native-i686
./jugar.sh --help
```

Preferir recompilar en el sistema objetivo si su ABI es distinta. Instalar con el gestor de TU distribución C++17/g++, make, pkg-config y desarrollo de SDL2/OpenGL/zlib para32bits. Después:

```sh
./recompilar-i686.sh
# Equivalente: make -B -j1 ARCH=i686 all
```

En host64 con multilib, configurar PKG_CONFIG_LIBDIR hacia los .pc i386 de la propia distribución antes de recompilar. Flags: -m32 -march=i686 -mtune=atom -msse2 -mfpmath=sse, sin -march=native. El Makefile general conserva targets históricos; usar exclusivamente el script anterior para esta prueba. No se incluye toda la batería/corpus de desarrollo en este paquete reducido.

## QA y qué reportar

qa/build-validation.json y qa/package-validation.json registran compilación i686, dependencias del entorno, tests seleccionados de minería, atlas, controlesSDL (incluido mando virtual) y guardado, más arranques de menú/intro/superficie desde ZIP extraído. Xvfb/Mesa por software NO es hardware físico, FPS ni validación GMA950. Hardware real y ABI del equipo objetivo: pendientes de tu prueba.

Si no arranca, copiar el error completo de terminal, distribución/libc y salida de ldd. Si arranca, indicar resolución, calidad, fluidez aproximada, audio, teclado/ratón/mando y carga/guardado usando un perfil de prueba. No compartir partidas personales sin querer.
''')
 write(Q/'i68674-baseline.json',{str(p.relative_to(R)):sha(p)for d in ['src','assets','bin']for p in(R/d).rglob('*')if p.is_file()})
 print('I68674_PREPARED=1')
elif sys.argv[1]=='build':
 assert S.is_dir() and not Z.exists();start=time.monotonic()
 targets=['mining65-game-tests','stellar66-game-tests','pc-controls-game-tests','ship-access-save-tests']
 out=run(['make','-B','-j1','ARCH=i686','all',*['bin/'+t+'-i686' for t in targets]],env=E);(S/'qa/build32.log').write_text(out)
 app=S/'bin/voyager-native-i686';identity=run(['file',str(app)]);assert 'ELF 32-bit' in identity
 deps=run(['ldd',str(app)]);assert 'not found' not in deps;(S/'qa/dependencies32.txt').write_text(deps)
 # Record maximum versioned ABI references for target diagnostics.
 abi=subprocess.check_output(['objdump','-T',str(app)],text=True);versions=sorted(set(__import__('re').findall(r'(?:GLIBC|GLIBCXX|CXXABI)_[0-9.]+',abi)))
 tests={}
 for t in targets:
  cmd=['./bin/'+t+'-i686'];cmd=(['xvfb-run','-a']+cmd)if t!='ship-access-save-tests' else cmd
  out=run(cmd,env=E);assert 'PASS' in out and 'FAIL' not in out;tests[t]=out
 cli=run([str(app),'--catalog-seed','4'],env=E);json.loads(cli)
 helptext=run([str(app),'--help'],env=E);assert '0.74 i686' in helptext
 validation={'status':'PASS','bits':32,'only_i686':True,'App':'066, build identity only','source':'074','binary_sha256':sha(app),'binary_bytes':app.stat().st_size,'ELF':identity.strip(),'ABI_versions':versions,'dependencies_in_build_environment':deps,'tests':tests,'build_test_seconds':time.monotonic()-start,'hardware_target':'NOT_RUN','runtime':'Xvfb software Mesa GL1.4; not physical hardware'}
 write(S/'qa/build-validation.json',validation);write(Q/'i68674-built.json',validation)
 for p in(S/'bin').iterdir():
  if p!=app:p.unlink()
 for p in(S/'qa').glob('*.bmp'):p.unlink()
 print('I68674_BUILD_APP_QA_PASS=1')
elif sys.argv[1]=='pack':
 assert S.is_dir() and not Z.exists();v=json.loads((S/'qa/build-validation.json').read_text());assert v['only_i686'] and v['bits']==32
 for n,h in json.loads((Q/'i68674-baseline.json').read_text()).items():assert sha(R/n)==h,n
 # Prove only the documented identity patch differs from the actual sources.
 for d in ['src','assets']:
  for p in(R/d).rglob('*'):
   if p.is_file() and str(p.relative_to(R))!='src/main.cpp':assert p.read_bytes()==(S/p.relative_to(R)).read_bytes(),p
 def archive(path):
  with zipfile.ZipFile(path,'x',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
   for p in sorted(S.rglob('*')):
    if p.is_file():z.write(p,NAME+'/'+str(p.relative_to(S)))
   assert z.testzip() is None
 # Validate an extracted candidate before producing the final archive with its QA receipt.
 temp=Q/'i68674-candidate.zip';archive(temp);extract=Q/'i68674-extracted'
 with zipfile.ZipFile(temp)as z:
  for n in z.namelist():assert n.startswith(NAME+'/') and '..'not in Path(n).parts
  z.extractall(extract)
 P=extract/NAME
 for n in ['jugar.sh','bin/voyager-native-i686']:(P/n).chmod(0o755)
 smokes=[]
 for name,args in [('menu',[]),('intro',['--start-page','intro']),('normal',['--game','--planet-type','normal','--planet-seed','12348']),('garden',['--game','--planet-type','garden','--planet-seed','4','--planet-extra','192']),('scorched',['--game','--planet-type','scorched','--planet-seed','27']),('frozen',['--game','--planet-type','frozen','--planet-seed','0'])]:
  private=Q/('i68674-profile-'+name);private.mkdir();env=E.copy();env.update(XDG_DATA_HOME=str(private),XDG_CONFIG_HOME=str(private))
  out=run(['xvfb-run','-a',str(P/'jugar.sh'),'--frames','60',*args],cwd=O,env=env)
  assert 'FRAMES=60 MINED=0 GL_ERRORS=0' in out and 'POINTER_BITS=32' in out
  if '--game' in args:assert 'GAME_INITIALIZED=1' in out
  smokes.append({'mode':name,'output':out})
 receipt={'status':'PASS','only_i686':True,'extracted_candidate_binary_sha256':sha(P/'bin/voyager-native-i686'),'smokes':smokes,'launcher_from_another_workdir':'PASS','hardware_FPS_Void_musl':'NOT_RUN'}
 write(S/'qa/package-validation.json',receipt)
 (S/'SHA256SUMS').write_text(''.join(sha(p)+'  '+str(p.relative_to(S))+'\n'for p in sorted(S.rglob('*'))if p.is_file()and p.name!='SHA256SUMS'))
 archive(Z)
 F=Q/'i68674-final'
 with zipfile.ZipFile(Z)as z:assert z.testzip()is None;z.extractall(F)
 run(['sha256sum','--quiet','-c','SHA256SUMS'],cwd=F/NAME)
 assert (F/NAME/'bin/voyager-native-i686').read_bytes()==(P/'bin/voyager-native-i686').read_bytes()
 (O/(NAME+'.sha256')).write_text(sha(Z)+'  '+Z.name+'\n')
 info={'name':Z.name,'bytes':Z.stat().st_size,'sha256':sha(Z),'md5':hashlib.md5(Z.read_bytes()).hexdigest(),'extracted_manifest':'PASS','QA':receipt}
 write(Q/'i68674-package.json',info);write(O/(NAME+'-verification.json'),info)
 print('I68674_PACKAGE_PASS=1 '+json.dumps({k:v for k,v in info.items()if k!='QA'}))
else:raise SystemExit('prepare|build|pack')
