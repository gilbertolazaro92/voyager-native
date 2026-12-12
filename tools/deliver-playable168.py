#!/usr/bin/env python3
"""Explicit i686 playable168: build once, test real executable, pack after closure.
No Drive operations, no historical overwrite, no workspace cleanup.
"""
from pathlib import Path
import os,sys,json,hashlib,subprocess,time,shutil,zipfile,tarfile,re
R=Path(__file__).resolve().parents[1]
ROUND=os.environ.get('VOYAGER_DELIVERY_ROUND','168')
assert ROUND in ('168','169'), 'Only explicitly requested delivery rounds'
VERSION='0.'+ROUND+'.0';TAG='ronda-'+ROUND;STAGING='playable'+ROUND
NAME='voyager-native-'+VERSION+'-linux-i686'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def environment():
 e=os.environ.copy();e.update(PKG_CONFIG_LIBDIR='/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig',SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true');return e
def run(S,name,args,marker=None,cwd=None,env=None,limit=3600):
 t=time.monotonic();p=subprocess.run(list(map(str,args)),cwd=cwd or S,env=env or environment(),capture_output=True,text=True,timeout=limit)
 (S/(name+'.log')).write_text(p.stdout);(S/(name+'-stderr.log')).write_text(p.stderr)
 print(name,'exit='+str(p.returncode),'seconds='+str(round(time.monotonic()-t,3)),p.stdout[-1300:],p.stderr[-2200:],flush=True)
 assert p.returncode==0 and not p.stderr,(name,p.returncode)
 assert marker is None or marker in p.stdout,name
 return p.stdout

def prepare(base):
 S=base/STAGING;S.mkdir();T=S/NAME;T.mkdir();(T/'bin').mkdir()
 inputs={str(p.relative_to(R)):sha(p) for folder in ('src','assets') for p in (R/folder).rglob('*') if p.is_file()}
 (S/'inputs.json').write_text(json.dumps(inputs,indent=2)+'\n')
 for folder in ('src','assets'):shutil.copytree(R/folder,T/folder)
 shutil.copy2(R/'Makefile',T/'Makefile')
 E=environment();sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],env=E,text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],env=E,text=True).split()+['-lz']
 flags=['-std=c++17','-O2','-g0','-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
 B=T/'bin/voyager-native-i686';run(S,'build-i686',['g++',*flags,*sdl,T/'src/main.cpp','-o',B,*libs])
 assert B.read_bytes()[:5]==b'\x7fELF\x01' and int.from_bytes(B.read_bytes()[18:20],'little')==3
 elf=run(S,'elf',['file',B],'ELF 32-bit');deps=run(S,'dependencies',['ldd',B]);assert 'not found' not in deps
 abi=run(S,'abi',['readelf','--version-info',B]);versions={key:sorted(set(re.findall(key+r'_[0-9.]+',abi)),key=lambda x:tuple(map(int,x.split('_')[1].split('.'))))[-1]for key in ('GLIBC','GLIBCXX','CXXABI')}
 launcher='#!/bin/sh\nset -eu\nBASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\nexec "$BASE/bin/voyager-native-i686" --assets "$BASE/assets" "$@"\n'
 (T/'jugar-i686.sh').write_text(launcher);(T/'jugar-i686.sh').chmod(0o755)
 (T/'jugar.sh').write_text(launcher);(T/'jugar.sh').chmod(0o755)
 # Journey CLI has no --assets option: manager uses vector art and embedded resources.
 (T/'gestor-expediciones.sh').write_text('#!/bin/sh\nset -eu\nBASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\nexec "$BASE/bin/voyager-native-i686" --journey-menu "$@"\n');(T/'gestor-expediciones.sh').chmod(0o755)
 (T/'recompilar-i686.sh').write_text('#!/bin/sh\nset -eu\ncd "$(dirname -- "$0")"\nexec make -B -j1 ARCH=i686 all\n');(T/'recompilar-i686.sh').chmod(0o755)
 (T/'LEEME.md').write_text('''# Voyager Native 0.168.0 — Linux i686

Base 1.7.50 **parcial**, incluye las implementaciones hasta168 (hábitat N01,
armario por mundo y nombre persistente). Fortalezas/oleadas/F0 aplazados.
No es paridad global con el original ni conversor universal de partidas Web.

Extraer TODO en una carpeta NUEVA, sin sobrescribir instalaciones ni partidas:

    bash jugar-i686.sh

Abre el menú normal: JUGAR → NUEVA PARTIDA / ALONDRA, ranura VACÍA y confirmar
CREAR (cancelar es la opción predeterminada). Continuar/Cargar reanudan la partida.
Gestor independiente: `bash gestor-expediciones.sh`.
Controles: A/D o flechas para moverse; E/X contextual; Espacio acción principal;
Tab panel; F5 guardar; Esc pausa. Ayuda y mandos disponibles en el juego.
La placa N01 admite texto, Enter firma y Tab/X/B cancela; guardar no firma borrador.
El selector gráfico ofrece480×272,640×360,800×450,960×540, sin modificar la ventana.
Las preferencias anteriores bajas migran al mínimo; las superiores se conservan.
La fragmentación de texto a640 preexistente NO se declara corregida por esta entrega.
El selector es del render clásico; Expediciones conserva su propio render vectorial.

El lanzador SIEMPRE usa ELF32 i686/SSE2, incluso en un host de64bits.
Requiere Linux, loader32 y bibliotecas32 SDL2, OpenGL1.4, zlib y libstdc++.
Compilado con GCC14 en Debian13/glibc2.41. Consultar VERSION.json para ABI mínima
referenciada. NO es un binario universal musl/Void antiguo/Windows/macOS.
No instalar libc de otra distribución. Si la ABI no coincide, recompilar en el
equipo objetivo con C++17, make, pkg-config y desarrollo SDL2/GL/zlib32:

    bash recompilar-i686.sh

En host64 multilib: exportar PKG_CONFIG_LIBDIR al directorio .pc de i386 de su
propia distribución. Flags i686/SSE2/Atom, sin -march=native. Incluye fuentes y
assets necesarios; no necesita navegador, Node ni JavaScript para jugar.

Diagnóstico: `file bin/voyager-native-i686`, `ldd bin/voyager-native-i686`.
Integridad tras extraer: `sha256sum -c SHA256SUMS`.
Para probar sin usar sus partidas habituales:

    XDG_DATA_HOME="$PWD/perfil-prueba/data" XDG_CONFIG_HOME="$PWD/perfil-prueba/config" bash jugar-i686.sh

Conservar copias de partidas: lectores anteriores no admiten formatos nuevos
como Native38. No se incluyen partidas personales ni ranuras QA en este paquete.
QA: ejecutable real32, selector teclado/ratón/recarga, menú normal/crear/cancelar/
guardar/continuar/cargar y gestor; Xvfb/MesaGL1.4/audio dummy. NO prueba física
Atom/GMA950/FPS/audio/mando, ni promesa de rendimiento. VERSION.json y
VERIFICACION.json describen la verificación; los resultados de CPU de ajustes
64/32 y sanitizadores están en el cierre de fuentes168.
'''.replace('0.168.0',VERSION).replace('hasta168','hasta'+ROUND).replace('fuentes168','fuentes'+ROUND) + ('\nCorrección169: la imagen se ajusta continuamente a la ventana/maximizado, sin subir el raster interno. Mantiene proporciones16:9.\n' if ROUND=='169' else ''))
 v={'version':VERSION,'base':'1.7.50','scope':'partial','architecture':'ELF32 i686 SSE2','binary_sha256':sha(B),'binary_bytes':B.stat().st_size,'ELF':elf.strip(),'ABI':versions,'build_flags':flags,'dependencies_build_environment':deps,'physical_hardware_tested':False,'only_game_architecture':32}
 (T/'VERSION.json').write_text(json.dumps(v,indent=2)+'\n')
 assert inputs=={str(p.relative_to(R)):sha(p) for folder in ('src','assets')for p in(R/folder).rglob('*')if p.is_file()}
 return T

def menu(base,T,label):
 S=base/STAGING;helper=S/'normal-menu-test.py'
 if not helper.exists():
  with tarfile.open(R/'qa/playable122-dual/build-methods.tar.xz')as t:helper.write_bytes(t.extractfile('normal-menu-test.py').read())
 Q=S/label
 run(S,label,['xvfb-run','-a',sys.executable,helper,T/'bin/voyager-native-i686',Q,T/'jugar-i686.sh'],'RELEASE122_NORMAL_NEW_CONTINUE_LOAD_PASS=1',limit=300)
 v=json.loads((Q/'results.json').read_text());assert v['binary_sha256']==sha(T/'bin/voyager-native-i686')
 return v

def smoke(base,T,label,comprehensive=True):
 S=base/STAGING;B=T/'bin/voyager-native-i686';assert B.read_bytes()[:5]==b'\x7fELF\x01'
 assert VERSION in run(S,label+'-help',[T/'jugar-i686.sh','--help'])
 modes=[('title',['--start-page','title']),('intro',['--start-page','intro']),('settings',['--show-settings']),('surface',['--game'])]
 if comprehensive:modes += [('surface-'+kind,['--game','--planet-type',kind,'--planet-seed','27'])for kind in ('garden','desert','barren','scorched','frozen','regolith')]
 for kind,args in modes:
  Q=S/(label+'-'+kind);Q.mkdir();E=environment();E.update(HOME=str(Q/'home'),XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'))
  output=run(S,label+'-'+kind,['xvfb-run','-a',T/'jugar-i686.sh',*args,'--frames','3'],env=E,marker='GL_ERRORS=0',limit=120)
  assert 'POINTER_BITS=32' in output
  assert 'REQUESTED=480x272' in output
 Q=S/(label+'-manager-profile');Q.mkdir();E=environment();E.update(XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'))
 report=Q/'manager-report.json'
 run(S,label+'-manager',['xvfb-run','-a',T/'gestor-expediciones.sh','--journey-frames','3','--hardware-report',report],env=E,marker='HARDWARE_REPORT_WRITTEN=1',limit=120)
 v=json.loads(report.read_text());assert v['pointer_bits']==32 and v['gl']['errors_observed']==0
 return menu(base,T,label+'-normal-menu')

def pack(base,destination):
 S=base/STAGING;T=S/NAME;Z=destination
 assert Z.is_absolute() and not Z.exists() and not Z.is_relative_to(R)
 head=subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip();assert head==subprocess.check_output(['git','rev-parse',TAG],cwd=R,text=True).strip()
 assert not subprocess.check_output(['git','status','--porcelain','--untracked-files=no'],cwd=R,text=True).strip()
 inputs=json.loads((S/'inputs.json').read_text())
 for n,h in inputs.items():assert sha(R/n)==h==sha(T/n),n
 v=json.loads((T/'VERSION.json').read_text());assert sha(T/'bin/voyager-native-i686')==v['binary_sha256'];v.update(commit=head,tag=TAG);(T/'VERSION.json').write_text(json.dumps(v,indent=2)+'\n')
 # Test the exact ZIP-extracted binary and launcher from another working directory.
 candidate=S/'candidate.zip'
 def archive(path):
  with zipfile.ZipFile(path,'x',zipfile.ZIP_DEFLATED,compresslevel=9)as z:
   for p in sorted(T.rglob('*')):
    if p.is_file():z.write(p,NAME+'/'+p.relative_to(T).as_posix())
   assert z.testzip() is None
 archive(candidate);extract=S/'extracted';extract.mkdir()
 with zipfile.ZipFile(candidate)as z:
  for n in z.namelist():assert n.startswith(NAME+'/')and '..' not in Path(n).parts
  z.extractall(extract)
 X=extract/NAME
 for p in [*X.glob('*.sh'),X/'bin/voyager-native-i686']:p.chmod(0o755)
 for p in T.rglob('*'):
  if p.is_file():assert sha(p)==sha(X/p.relative_to(T))
 result=smoke(base,X,'extracted',False)
 receipt={'status':'PASS','bits':32,'binary_sha256':sha(X/'bin/voyager-native-i686'),'zip_extracted_all_files_match':True,'normal_new_cancel_save_continue_load':result,'GL_errors':0,'physical_hardware_tested':False}
 (T/'VERIFICACION.json').write_text(json.dumps(receipt,indent=2)+'\n')
 (T/'SHA256SUMS').write_text(''.join(sha(p)+'  '+p.relative_to(T).as_posix()+'\n'for p in sorted(T.rglob('*'))if p.is_file()and p.name!='SHA256SUMS'))
 Z.parent.mkdir(parents=True,exist_ok=True);archive(Z)
 with zipfile.ZipFile(Z)as z:
  assert z.testzip() is None
  for p in T.rglob('*'):
   if p.is_file():assert hashlib.sha256(z.read(NAME+'/'+p.relative_to(T).as_posix())).hexdigest()==sha(p)
 report={'status':'PASS','path':str(Z),'bytes':Z.stat().st_size,'sha256':sha(Z),'binary_sha256':v['binary_sha256'],'ABI':v['ABI'],'commit':head,'tag':TAG,'all_members_sha_verified':True,'extracted_launcher_tested':True,'bits':32,'drive_uploaded':False}
 Z.with_suffix('.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report,indent=2));print('PLAYABLE'+ROUND+'_PACK_PASS')

if __name__=='__main__':
 mode=sys.argv[1];base=Path(sys.argv[2]).resolve();assert not base.is_relative_to(R)
 if mode=='prepare':prepare(base)
 elif mode=='smoke':smoke(base,base/STAGING/NAME,'stage')
 elif mode=='pack':pack(base,Path(sys.argv[3]).resolve())
 else:raise ValueError(mode)
