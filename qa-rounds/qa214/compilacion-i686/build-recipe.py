from pathlib import Path
import os,sys,json,hashlib,subprocess,shutil,zipfile,tempfile,re
R=Path('/home/user/voyager-native');Q=Path('/home/user/qa214/compilacion-i686');D=Path('/home/user/entregas');N='voyager-native-0.214.0-linux-i686';Z=D/(N+'.zip')
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
head=subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip();assert head=='a1f7464882cfbbaa469182d5105b44dd2483f5ea'
assert head==subprocess.check_output(['git','rev-parse','ronda-214'],cwd=R,text=True).strip()
assert not subprocess.check_output(['git','status','--porcelain','--untracked-files=no'],cwd=R,text=True).strip()
assert not Z.exists() and not Q.exists();Q.mkdir();D.mkdir(exist_ok=True)
S=Path(tempfile.mkdtemp(prefix='playable214-i686-',dir='/home/user/.cache'));T=S/N;T.mkdir();(T/'bin').mkdir()
frozen={str(p.relative_to(R)):sha(p)for d in ['src','assets']for p in(R/d).rglob('*')if p.is_file()}
for d in ['src','assets']:shutil.copytree(R/d,T/d)
shutil.copy2(R/'Makefile',T/'Makefile')
E=os.environ.copy();E.update(PKG_CONFIG_LIBDIR='/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true',LP_NUM_THREADS='1',PYTHONDONTWRITEBYTECODE='1',VOYAGER_DIAGNOSTICS='0')
for n in ['runtime','home','data','config']:(S/n).mkdir(mode=0o700)
E.update(XDG_RUNTIME_DIR=str(S/'runtime'),HOME=str(S/'home'),XDG_DATA_HOME=str(S/'data'),XDG_CONFIG_HOME=str(S/'config'))
def run(name,args,cwd=S,marker=None):
 print(name,flush=True);p=subprocess.run(list(map(str,args)),cwd=cwd,env=E,capture_output=True,text=True,timeout=3600);(Q/(name+'.log')).write_text(p.stdout);(Q/(name+'-stderr.log')).write_text(p.stderr);assert p.returncode==0,(name,p.returncode,p.stderr[-3000:]);assert not p.stderr,(name,p.stderr[-3000:]);assert marker is None or marker in p.stdout,(name,p.stdout[-1000:]);return p.stdout
flags=['-std=c++17','-O2','-g0','-DNDEBUG','-ffp-contract=off','-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse','--param=ggc-min-expand=5','--param=ggc-min-heapsize=16384']
cflags=subprocess.check_output(['pkg-config','--cflags','sdl2'],env=E,text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],env=E,text=True).split()
binary=T/'bin/voyager-native-i686';run('build',['g++',*flags,*cflags,T/'src/main.cpp','-o',binary,*libs,'-lz']);run('strip',['strip','--strip-unneeded',binary]);assert binary.read_bytes()[:5]==b'\x7fELF\x01'
elf=run('elf',['file',binary]);assert '32-bit' in elf and int.from_bytes(binary.read_bytes()[18:20],'little')==3
ldd=run('dependencies',['ldd',binary]);assert 'not found' not in ldd
abi=run('abi',['readelf','--version-info',binary]);requirements={prefix:sorted(set(re.findall(prefix+r'_[0-9.]+',abi)),key=lambda s:tuple(map(int,s.split('_')[-1].split('.'))))[-1]for prefix in ['GLIBC','GLIBCXX','CXXABI']}
for n,body in {'jugar.sh':'exec "$BASE/bin/voyager-native-i686" --assets "$BASE/assets" "$@"\n','expediciones.sh':'exec "$BASE/bin/voyager-native-i686" --journey-menu "$@"\n'}.items():
 p=T/n;p.write_text('#!/bin/sh\nset -eu\nBASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\n'+body);p.chmod(0o755)
(T/'recompilar-i686.sh').write_text('#!/bin/sh\nset -eu\ncd "$(dirname "$0")"\nexec make -B -j1 ARCH=i686 CXXFLAGS="-O2 -std=c++17 -g0 -DNDEBUG --param=ggc-min-expand=5 --param=ggc-min-heapsize=16384" all\n');(T/'recompilar-i686.sh').chmod(0o755)
(T/'LEEME.md').write_text('''# Voyager Native 0.214.0 — Linux i686 (32 bits)

Compilación solicitada de `ronda-214`, commit `a1f7464882cfbbaa469182d5105b44dd2483f5ea`, base1.7.57 parcialmente integrada. Incluye las nueve opciones de efectos en App clásico: F2 → Gráficos → Efectos. Defaults, tres resoluciones y formatos de partidas conservados. Las preferencias de efectos se comparten con Host; la portada permite configurarlas para el juego, no cambia su propio arte.

## Ejecutar
Extrae el ZIP completo en una carpeta nueva (sin sobrescribir instalaciones ni partidas). Desde esa carpeta:

```sh
chmod +x *.sh bin/voyager-native-i686
./jugar.sh
# Gestor de expediciones:
./expediciones.sh
# Verificar integridad:
sha256sum -c SHA256SUMS
```

Los lanzadores usan siempre el ejecutable32, incluso en Linux64. Recursos y fuentes exactos incluidos; no se incluyen tus partidas, preferencias ni bibliotecas del sistema. Para una prueba aislada:

```sh
XDG_DATA_HOME="$PWD/perfil-prueba/data" XDG_CONFIG_HOME="$PWD/perfil-prueba/config" ./jugar.sh
```

## Compatibilidad
Linux x86 con SSE2 (objetivo i686/Atom); SDL2, OpenGL1.4, zlib y libstdc++ de32bits. Ejecutable dinámico glibc, generado en Debian13: NO es un binario musl ni garantiza ejecución en Void u otras distribuciones antiguas. En Linux64 también requiere el loader y las bibliotecas32. Requisitos de símbolos detectados en este binario: '''+', '.join(requirements.values())+'''. Las dependencias transitivas pueden exigir versiones adicionales.

Si el sistema destino no proporciona esa ABI, recompila allí con C++17, make, pkg-config y desarrollo SDL2/OpenGL/zlib para32bits:

```sh
./recompilar-i686.sh
# En un host64 multilib, antes configura PKG_CONFIG_LIBDIR hacia los .pc i386.
```

No instales libc de otra distribución. Para diagnosticar: `file bin/voyager-native-i686` y `ldd bin/voyager-native-i686`.

## Alcance de la comprobación
La entrega se comprueba extraída: hashes, ELF32/dependencias y arranques de portada/introducción/superficie/gestor, más regresión interactiva de las tres resoluciones sobre este ejecutable. Homes de prueba aislados. QA de implementación214 ya cerrada incluye CPUi686 y SDL64 con teclado/ratón/mando virtual y guardado/recarga. Esta compilación NO equivale a una nueva matriz de implementación ni certifica FPS, EM250/GMA950, audio/mando físicos, musl o campañaWeb. Escala/adaptativoApp y solar56App siguen pendientes. No nueva subidaDrive.
''')
files={str(p.relative_to(T)):sha(p)for p in T.rglob('*')if p.is_file() and p.name!='SHA256SUMS'};(T/'SHA256SUMS').write_text(''.join(h+'  '+n+'\n'for n,h in sorted(files.items())))
with zipfile.ZipFile(Z,'x',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
 for p in sorted(T.rglob('*')):
  if p.is_file():z.write(p,N+'/'+str(p.relative_to(T)))
 assert z.testzip() is None
X=S/'extraido';X.mkdir()
with zipfile.ZipFile(Z)as z:
 for n in z.namelist():assert n.startswith(N+'/') and '..'not in Path(n).parts
 z.extractall(X)
U=X/N
for p in U.rglob('*'):
 if p.is_file():assert sha(p)==sha(T/p.relative_to(U))
for p in [U/'bin/voyager-native-i686',*U.glob('*.sh')]:p.chmod(0o755)
run('checksums',['sha256sum','-c','SHA256SUMS'],U)
for name,args in [('title',['--start-page','title','--menu-time','7']),('intro',['--start-page','intro','--intro-time','17']),('classic',['--game','--planet-seed','27','--planet-type','garden'])]:
 run(name,['xvfb-run','-a',U/'jugar.sh',*args,'--freeze','--frames','3','--capture',S/(name+'.bmp')],marker='GL_ERRORS=0')
run('manager',['xvfb-run','-a',U/'expediciones.sh','--journey-slots',S/'slots','--journey-frames','3','--hardware-report',Q/'manager-hardware.json'],marker='HARDWARE_REPORT_WRITTEN=1')
run('resolution203-interactive',['xvfb-run','-a',sys.executable,R/'tests/resolution203_interactive.py',U/'bin/voyager-native-i686',S/'resolutions'],marker='RESOLUTION203_INTERACTIVE_PASS')
assert frozen=={str(p.relative_to(R)):sha(p)for d in ['src','assets']for p in(R/d).rglob('*')if p.is_file()}
assert not subprocess.check_output(['git','status','--porcelain','--untracked-files=no'],cwd=R,text=True).strip()
proof={'commit':head,'tag':'ronda-214','version':'0.214.0','file':str(Z),'bytes':Z.stat().st_size,'sha256':sha(Z),'binary_sha256':sha(binary),'ELF':'ELF32 i686 SSE2; interpreter /lib/ld-linux.so.2','compiler_flags':flags,'requirements':requirements,'source_assets_sha256':frozen,'extracted_checksum_CRC':'PASS','isolated_title_intro_classic_manager_GL14':'PASS','interactive_three_resolutions':'PASS','not_tested':'Physical hardware/FPS/EM250/GMA950, physical audio/controller, musl/old target distro; this build smoke does not add a32-bit SDL implementation test matrix.','scratch':str(S)}
(Q/'build-validation.json').write_text(json.dumps(proof,indent=2)+'\n');manifest={str(p.relative_to(Q)):sha(p)for p in Q.rglob('*')if p.is_file()};(Q/'SHA256.json').write_text(json.dumps(manifest,indent=2)+'\n')
print('I686214_BUILD_PASS',Z,'bytes',Z.stat().st_size,'SHA256',sha(Z),'ABI',requirements,flush=True)
