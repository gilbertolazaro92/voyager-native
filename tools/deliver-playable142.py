#!/usr/bin/env python3
"""Explicitly requested142 Linux x86_64 build/test/package. No upload or cleanup.
prepare SCRATCH builds only ELF64 and tests the real executable before closure.
pack SCRATCH NEW.zip runs only after exact142 commit/tag, rechecks inputs and
packages the tested bytes; CRC/SHA of every member, extracted launcher tests.
"""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time,shutil,zipfile,tarfile,re
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];S=Path(sys.argv[2]).resolve()/'playable142';V='0.142.0';NAME='voyager-native-'+V+'-linux-x86_64';T=S/NAME
assert mode in ('prepare','pack')and not S.is_relative_to(R)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true')
def run(name,args,marker=None,env=None,cwd=None,limit=1200):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd or R,env=env or E,capture_output=True,text=True,timeout=limit);(S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr);print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-900:],p.stderr[-1600:],flush=True);assert p.returncode==0 and not p.stderr,name;assert not marker or marker in p.stdout,name;return p.stdout

def menu(name,binary,entry):
 helper=S/'normal-menu-test.py'
 if not helper.exists():
  with tarfile.open(R/'qa/playable122-dual/build-methods.tar.xz')as t:helper.write_bytes(t.extractfile('normal-menu-test.py').read())
 # Audited historical XTest harness, unchanged; checks passed binary SHA and
 # normal new/cancel/F5/continue/load/close, no version-specific implementation.
 run(name,['xvfb-run','-a',sys.executable,helper,binary,S/name,entry],'RELEASE122_NORMAL_NEW_CONTINUE_LOAD_PASS=1',limit=300)
 result=json.loads((S/name/'results.json').read_text());assert result['binary_sha256']==sha(binary)

def smoke(tree,prefix,comprehensive=False):
 b=tree/'bin/voyager-native-x86_64';assert b.read_bytes()[:5]==b'\x7fELF\x02'
 text=run(prefix+'-help',[b,'--help'],V,cwd=S);assert '1.7.37'in text
 tests=[('title',['--start-page','title','--frames','3']),('surface',['--game','--quality','1','--frames','3'])]
 if comprehensive:
  tests=[('surface-'+kind,['--game','--planet-type',kind,'--planet-seed','27','--quality','1','--frames','3'])for kind in ('normal','garden','desert','barren','scorched','frozen','regolith')]+[('quality6',['--game','--quality','6','--frames','2']),('title',['--start-page','title','--frames','3']),('settings',['--show-settings','--frames','2']),('help-page',['--show-help','--frames','2'])]
 for label,args in tests:
  p=S/(prefix+'-profile-'+label);p.mkdir();env=E.copy();runtime=p/'runtime';runtime.mkdir(mode=0o700);env.update(HOME=str(p/'home'),XDG_DATA_HOME=str(p/'data'),XDG_CONFIG_HOME=str(p/'config'),XDG_CACHE_HOME=str(p/'cache'),XDG_RUNTIME_DIR=str(runtime));report=S/(prefix+'-'+label+'.json')
  run(prefix+'-'+label,['xvfb-run','-a',b,*args,'--hardware-report',report,'--capture',S/(prefix+'-'+label+'.bmp')],'GL_ERRORS=0',env=env,cwd=S)
  v=json.loads(report.read_text());assert v['port_version']==V and v['guide_version']=='1.7.37'and v['pointer_bits']==64 and v['gl']['errors_observed']==0
 demo=S/(prefix+'-paid-session');demo.mkdir();shutil.copy2(tree/'demo/servicios.vyjourney',demo/'journey.vyjourney');before=sha(demo/'journey.vyjourney')
 report=S/(prefix+'-paid-resume.json')
 run(prefix+'-paid-resume',['xvfb-run','-a',b,'--journey-resume',demo,'--journey-frames','3','--hardware-report',report],cwd=S)
 v=json.loads(report.read_text());assert v['port_version']==V and v['pointer_bits']==64 and v['gl']['errors_observed']==0
 assert sha(demo/'journey.vyjourney')==before,'Preview rewrote paid checkpoint'
 menu(prefix+'-normal-menu',b,tree/'jugar.sh')

if mode=='prepare':
 S.mkdir(exist_ok=False);T.mkdir();(T/'bin').mkdir();runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
 assert json.loads((R/'package.json').read_text())['version']==V
 inputs={str(p.relative_to(R)):sha(p)for folder in ('src','assets')for p in(R/folder).rglob('*')if p.is_file()};(S/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n')
 for folder in ('src','assets'):shutil.copytree(R/folder,T/folder)
 flags=['-std=c++17','-O2','-g0','-m64','-march=x86-64','-mtune=generic','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288'];sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split()+['-lz'];b=T/'bin/voyager-native-x86_64'
 run('build64',['g++',*flags,*sdl,R/'src/main.cpp','-o',b,*libs],limit=1500)
 assert b.read_bytes()[:5]==b'\x7fELF\x02'and int.from_bytes(b.read_bytes()[18:20],'little')==62
 for n in ('jugar.sh','expedicion.sh','volar-alondra.sh'):
  (T/n).write_text('#!/bin/sh\nset -eu\nBASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\nexec "$BASE/bin/voyager-native-x86_64" "$@"\n');(T/n).chmod(0o755)
 (T/'gestor-expediciones.sh').write_text('#!/bin/sh\nset -eu\nBASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\nexec "$BASE/bin/voyager-native-x86_64" --journey-menu "$@"\n');(T/'gestor-expediciones.sh').chmod(0o755)
 (T/'demo').mkdir();source=S.parent/'services142-sdl/host/slot/journey.vyjourney';assert source.is_file(),'Real paid SDL fixture required';shutil.copy2(source,T/'demo/servicios.vyjourney')
 (T/'probar-servicios.sh').write_text('''#!/bin/sh
set -eu
BASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
[ "$#" -eq 1 ] || { echo 'Uso: bash probar-servicios.sh CARPETA_NUEVA'; exit 64; }
mkdir -- "$1"
cp -- "$BASE/demo/servicios.vyjourney" "$1/journey.vyjourney"
exec "$BASE/bin/voyager-native-x86_64" --journey-resume "$1"
''');(T/'probar-servicios.sh').chmod(0o755)
 for n in ('Makefile','recompilar.sh','recompilar-i686.sh','COMPILAR-DEBIAN13.md'):shutil.copy2(R/n,T/n)
 (T/'README.md').write_text('''# Voyager Native0.142.0 — Linux x86_64

Guia1.7.37, migracion PARCIAL desde1.6.14. SOLO64bits. No Windows/macOS,
no CPU/kernel exclusivamente32bits. SDL2, OpenGL1.4, zlib y runtimeC++ requeridos.
Compilado GCC14/Debian13 O2/x86-64 generico, no -march=native. Consulta VERSION.json
para ABI GLIBC/GLIBCXX y pruebas; Linux viejo puede requerir recompilar fuentes.
No shaders/FBO/navegador/JSruntime. Mesa no acredita Atom/GMA950/FPS fisicos.

Extraer TODO el ZIP en carpeta NUEVA. `bash jugar.sh` abre inicio normal:
JUGAR > NUEVA PARTIDA / ALONDRA > ranura VACIA > elegir CREAR (CANCELAR es defecto).
Continuar/Cargar usan expediciones completas. A/D mover, E embarcar, espera asiento,
Espacio despegar, W/arriba subir. Tab abre panel, F5 guarda. Raton/teclado/mando.
Viajes normales: elegir destino seguro, confirmar, cerrar panel para avanzar,
guardar llegada y aceptar. Fortalezas/oleadas/F0: No porteado / En construccion.

Esta entrega incluye cielo/vegetacion/luces/audio/servicios137 integrados126–142,
no paridadglobal. B-01 muestra siete mejoras: rango, efecto, precio y MAX; Mineria
x1.25 cuesta3CR+2Cu, x1.50 cuesta6CR+2Cu+1Fe. Solo mochila no favorita.
Pagina Entorno separa filtros de6/9/12CR, no cura ni previene todo tipo de dano.
ORBE indicaL=libres, R=resto, lotes/precio/cooldown. Rueda sobre panel o Tab+flechas
permite otras paginas de acciones. Los precios proceden del modelo que cobra.

Demo OPCIONAL: `bash probar-servicios.sh CARPETA_NUEVA`. Copia un checkpointQA
con compras efectuadas en pruebas, NO una partida del usuario ni una campana
legitimamente ganada desde cero: el stock inicial es fixture explicitamente dotado.
Tiene mineria2/salud3/tresfiltros,9CR,kit y favoritos conservados. Empieza en pausa;
Esc reanuda, E abre ORBE cuando corresponda. Nunca sobrescribe carpeta existente.

Guardados con mejora minera usan taller nativov4: ejecutables anteriores los
rechazan. Conservar copias y no mezclar carpetas/versiones. NO partidasWeb137.
No se toca la entrega122dual anterior. El proyecto/historia/referencias/QA se
entrega en OTRO ZIP de fuentes. Este paquete incluye fuentes necesarias para
recompilar; `bash recompilar.sh --x86_64` SOLO64 (sin esa opcion compila ambas).
BancoDEBUG/libroequipoWeb/perfilesK-A/campanafortaleza no completados.
''')
 smoke(T,'stage',True)
 abi=run('abi',['readelf','--version-info',b]);run('dependencies',['ldd',b]);run('elf',['file',b],'ELF 64-bit')
 assert inputs=={str(p.relative_to(R)):sha(p)for folder in ('src','assets')for p in(R/folder).rglob('*')if p.is_file()},'Sources changed during build/test'
 versions={name:sorted(set(re.findall(name+r'_[0-9.]+',abi)),key=lambda x:tuple(map(int,x.split('_')[-1].split('.'))))[-1:]for name in ('GLIBC','GLIBCXX')}
 proof={'status':'PASS','version':V,'guide':'1.7.37_PARTIAL','pointer_bits':64,'no_i686_build':True,'binary_sha256':sha(b),'flags':flags,'abi':versions,'inputs_sha256':sha(S/'inputs.json'),'normal_menu_and_all_member_pack_test':'prepare real binary normal new/cancel/F5/continue/load; pack must still test extraction','render':'Xvfb/MesaGL1.4 software/audio dummy; no hardware/FPS claim'};(S/'prepared.json').write_text(json.dumps(proof,indent=2)+'\n');print('PLAYABLE142_PREPARE64_PASS',flush=True)
else:
 assert len(sys.argv)==4;dest=Path(sys.argv[3]).resolve();assert not dest.exists()and not dest.is_relative_to(R)
 proof=json.loads((S/'prepared.json').read_text());assert proof['status']=='PASS'and proof['pointer_bits']==64 and sha(T/'bin/voyager-native-x86_64')==proof['binary_sha256']
 for n,h in json.loads((S/'inputs.json').read_text()).items():assert sha(R/n)==sha(T/n)==h,n
 def git(*args):return subprocess.check_output(['git',*args],cwd=R,text=True).strip()
 head=git('rev-parse','HEAD');assert head==git('rev-parse','ronda-142')and not git('status','--porcelain','--untracked-files=no')
 proof.update(head=head,tag='ronda-142');(T/'VERSION.json').write_text(json.dumps(proof,indent=2)+'\n');(T/'cierres').mkdir();shutil.copy2(R/'cierres/RONDA-142.md',T/'cierres/RONDA-142.md')
 files={str(p.relative_to(T)):sha(p)for p in sorted(T.rglob('*'))if p.is_file()};(T/'SHA256SUMS').write_text(''.join(h+'  '+n+'\n'for n,h in files.items()))
 dest.parent.mkdir(parents=True,exist_ok=True)
 with zipfile.ZipFile(dest,'x',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
  for p in sorted(T.rglob('*')):
   if p.is_file():assert not p.is_symlink();z.write(p,NAME+'/'+str(p.relative_to(T)))
  assert z.testzip()is None
  for n,h in files.items():assert hashlib.sha256(z.read(NAME+'/'+n)).hexdigest()==h
  X=S/'extracted';X.mkdir();z.extractall(X)
 extracted=X/NAME
 for p in [extracted/'bin/voyager-native-x86_64',*extracted.glob('*.sh')]:p.chmod(0o755)
 elfs=[str(p.relative_to(extracted))for p in extracted.rglob('*')if p.is_file()and p.read_bytes()[:4]==b'\x7fELF'];assert elfs==['bin/voyager-native-x86_64'],elfs
 run('extracted-manifest',['sha256sum','-c','SHA256SUMS'],cwd=extracted);smoke(extracted,'extracted')
 data=dest.read_bytes();result={'status':'PASS','path':str(dest),'version':V,'head':head,'size':len(data),'md5':hashlib.md5(data).hexdigest(),'sha256':hashlib.sha256(data).hexdigest(),'members':len(files)+1,'only_elf64':True,'binary_sha256':proof['binary_sha256'],'all_members_verified':True,'extracted_smoke_and_normal_menu':'PASS'};(S/'package.json').write_text(json.dumps(result,indent=2)+'\n');print('PLAYABLE142_PACKAGE64_PASS '+json.dumps(result),flush=True)
