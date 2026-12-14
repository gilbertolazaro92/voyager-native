#!/usr/bin/env python3
"""Explicit requested Linux x86_64 playable from closed201; no old overwrite or upload."""
from pathlib import Path
import subprocess,hashlib,json,os,sys,zipfile,shutil,tempfile
R=Path(__file__).resolve().parents[1];D=Path('/home/user/entregas');Q=Path('/home/user/qa201/entrega64');N='voyager-native-0.201.0-linux-x86_64';Z=D/(N+'.zip')
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
assert (R/'cierres/RONDA-201.md').is_file()
head=subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip();assert head==subprocess.check_output(['git','rev-parse','ronda-201'],cwd=R,text=True).strip()
assert not subprocess.check_output(['git','status','--porcelain','--untracked-files=no'],cwd=R,text=True).strip()
assert not Z.exists() and not Q.exists();Q.mkdir(parents=True);D.mkdir(exist_ok=True)
S=Path(tempfile.mkdtemp(prefix='linux64-201-',dir=Path.home()/'.cache'));stage=S/N;stage.mkdir();(stage/'bin').mkdir();(stage/'demo').mkdir()
inputs={str(p.relative_to(R)):sha(p)for folder in ['src','assets']for p in (R/folder).rglob('*')if p.is_file()}
for folder in ['src','assets']:shutil.copytree(R/folder,stage/folder)
for name in ['Makefile']:shutil.copyfile(R/name,stage/name)
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',PYTHONDONTWRITEBYTECODE='1')
def run(name,args,cwd=S):
 print(name,flush=True);p=subprocess.run(list(map(str,args)),cwd=cwd,env=E,capture_output=True,text=True,timeout=3600);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);assert p.returncode==0,(name,p.returncode,p.stderr[-4000:]);return p.stdout
flags=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()
binary=stage/'bin/voyager-native';run('build64',['g++','-std=c++17','-O2','-g0','-DNDEBUG','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768',*flags,stage/'src/main.cpp','-o',binary,*libs,'-lz']);run('strip',['strip','--strip-unneeded',binary]);assert binary.read_bytes()[:5]==b'\x7fELF\x02'
identity=run('elf',['file',binary]);assert 'x86-64' in identity
ldd=run('dependencies',['ldd',binary]);assert 'not found' not in ldd
abi=run('abi',['readelf','--version-info',binary])
# Fresh deterministic lab scenario, not a user record, resource gift or altered source.
cpp=S/'demo.cpp';cpp.write_text('#include "'+str(stage/'src/journey_archive.hpp')+'"\n#include <fstream>\nint main(int argc,char**argv){using namespace vy;auto star=galaxy::makeGalaxy(4).stars[0];auto sys=catalog::originSystem(star.seed,catalog::StellarOrigin{4,0});surface::FreshOrigin f{star.seed,*sys.selene,catalog::StellarOrigin{4,0},true,true};auto s=surface::State::open(f.native());if(!s.selene||s.inventory.count(10))return 2;s.access.phase="outside";s.player.putOnSurface(s.world,s.selene->terminalX);s.vital.fall=s.player.y;auto raw=s.save(true,1);std::ofstream(std::string(argv[1])+"/selene.native")<<raw;auto j=expedition::Journey::openInitialSurface(raw);std::ofstream(std::string(argv[1])+"/selene.vyjourney")<<expedition::JourneyArchive::encode(*j);}\n')
run('demo-build',['g++','-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=10','--param=ggc-min-heapsize=32768',cpp,'-o',S/'demo-maker','-lz']);run('demo-create',[S/'demo-maker',stage/'demo'])
scripts={'jugar.sh':'exec "$BASE/bin/voyager-native" --assets "$BASE/assets" "$@"\n','expediciones.sh':'exec "$BASE/bin/voyager-native" --journey-menu "$@"\n','probar-selene.sh':'if [ "$#" -lt 1 ]; then echo "Uso: $0 NUEVA_CARPETA_DE_PRUEBA" >&2; exit 1; fi\nDEST=$1\nshift\nmkdir -- "$DEST"\ncp -- "$BASE/demo/selene.vyjourney" "$DEST/journey.vyjourney"\nexec "$BASE/bin/voyager-native" --journey-resume "$DEST" "$@"\n'}
for name,body in scripts.items():
 p=stage/name;p.write_text('#!/bin/sh\nset -eu\nBASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\n'+body);p.chmod(0o755)
(stage/'LEEME.md').write_text('''# Voyager Native 0.201.0 — Linux x86_64

Compilación de64bits solicitada; incluye las implementaciones197–201 (anfitriones, B03, nieve, partes/rastros y Selene). Prototipo parcial C++17/SDL2/OpenGL1.4, no juego Web ni campaña terminada. No sustituir instalaciones ni partidas anteriores.

## Probar Selene ahora
Extrae el ZIP completo en una carpeta nueva. Desde esa carpeta:

```sh
chmod +x *.sh bin/voyager-native
./probar-selene.sh "$HOME/voyager-prueba201-selene"
```

La carpeta de destino DEBE NO existir. Se copia una partida de laboratorio nueva, sin objetos regalados, situada junto a la consola de Selene en su luna real G00. E/X inspecciona; sigue la pista al cristal cercano al oeste, extráelo con C/RB o ratón, vuelve a la consola e instala con E/X. Sólo consume un cristal una vez. La consola no abre un interior N01; éste es otro sistema. Puedes seguir explorando/viajando después.

A/D o stick mueve, Espacio salta, W permite impulso; C/RB herramienta, Q/B cambia modo, E/X contexto, Tab menú, Esc pausa. F5 guarda. Para continuar la prueba, SIN volver a copiarla:

```sh
./bin/voyager-native --journey-resume "$HOME/voyager-prueba201-selene"
```

## Resto del juego
`./jugar.sh` abre el inicio habitual; `./expediciones.sh` abre el gestor de expediciones. Se mantiene el acceso experimental. Las novedades que requieren generación sólo aparecen en mundos nuevos elegibles: cargar mundos antiguos no inserta puestos ni repone minerales. Haz copias de tus partidas antes de probar esta versión. Native41/42 requieren lectores200/201 respectivamente; un ejecutable196 no lee las partidas nuevas.

## Requisitos
Linux x86_64 con SDL2, zlib, OpenGL1.4 y libstdc++. Binario dinámico compilado en Debian13/glibc; no sirve para Linux32 ni musl y no garantiza compatibilidad con glibc/libstdc++ antiguas. Consulta `ldd bin/voyager-native`; recompila en tu distribución con C++17, make, pkg-config y dependencias SDL2/OpenGL/zlib (`make -B -j1 all`). Fuentes y assets exactos incluidos, sin corpus de pruebas completo.

`sha256sum -c SHA256SUMS` verifica el contenido extraído. QA de implementación: normal/i686/sanitizadores/SDL-GL en arneses. QA del binario64: ELF/dependencias/ABI, arranque normal/gestor y partida de prueba extraída, directorio externo y destino existente rechazado. F5/recarga/minería/consumo se prueban en Host SDL de las mismas fuentes, no mediante automatización de teclado del binario distribuido. Xvfb/Mesa software y audio dummy: NO mediciones reales de FPS/EM250, audio/mando físico ni Void musl. Arte y sonido Selene adaptados al escritorio, no paridad píxel/onda. UI general pausada y fortalezas/oleadas/F0 aplazadas; S0 ordinaria conservada.
''')
files={str(p.relative_to(stage)):sha(p)for p in stage.rglob('*')if p.is_file()};(stage/'SHA256SUMS').write_text(''.join(h+'  '+n+'\n'for n,h in sorted(files.items())))
with zipfile.ZipFile(Z,'x',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
 for p in sorted(stage.rglob('*')):
  if p.is_file():z.write(p,N+'/'+str(p.relative_to(stage)))
 assert z.testzip() is None
extract=S/'extracted';extract.mkdir()
with zipfile.ZipFile(Z)as z:
 for n in z.namelist():assert n.startswith(N+'/') and '..' not in Path(n).parts
 z.extractall(extract)
T=extract/N
for p in T.rglob('*'):
 if p.is_file():assert sha(p)==sha(stage/p.relative_to(T))
for p in [T/'bin/voyager-native',*T.glob('*.sh')]:p.chmod(0o755)
run('checksums',['sha256sum','-c','SHA256SUMS'],T)
# Isolated homes: no scan/save into real user's personal config or data.
E['XDG_DATA_HOME']=str(S/'user-data');E['XDG_CONFIG_HOME']=str(S/'user-config');E['HOME']=str(S/'home');Path(E['HOME']).mkdir()
run('startup',['xvfb-run','-a',T/'jugar.sh','--start-page','title','--frames','3'],S)
run('manager',['xvfb-run','-a',T/'expediciones.sh','--journey-slots',S/'slots','--journey-frames','3'],S)
play=S/'test-session';run('demo-launch',['xvfb-run','-a',T/'probar-selene.sh',play,'--journey-frames','5'],S)
assert (play/'journey.vyjourney').is_file();run('demo-resume',['xvfb-run','-a',T/'bin/voyager-native','--journey-resume',play,'--journey-frames','3'],S)
before=sha(play/'journey.vyjourney');refused=subprocess.run([T/'probar-selene.sh',play],cwd=S,env=E,capture_output=True,text=True);assert refused.returncode!=0 and sha(play/'journey.vyjourney')==before
(Q/'existing-destination.log').write_text(refused.stderr)
assert inputs=={str(p.relative_to(R)):sha(p)for folder in ['src','assets']for p in (R/folder).rglob('*')if p.is_file()}
proof={'version':'0.201.0','tag':'ronda-201','commit':head,'file':str(Z),'bytes':Z.stat().st_size,'sha256':sha(Z),'binary_sha256':sha(binary),'ELF':'64-bit x86-64','CRC':'PASS','extracted_checksums':'PASS','startup_manager_demo_resume_other_cwd':'PASS','existing_destination_refused':'PASS','source_inputs':inputs,'qa':str(Q),'limits':'Xvfb Mesa software/dummy audio, not physical performance or musl compatibility; F5/input tested in source-matched SDL harness, not injected in distribution.'}
(D/(N+'.json')).write_text(json.dumps(proof,indent=2)+'\n');print('LINUX64_201_PACKAGE_PASS',Z,proof['bytes'],proof['sha256'],flush=True)
