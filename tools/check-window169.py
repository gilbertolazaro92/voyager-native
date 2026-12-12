#!/usr/bin/env python3
"""169 presentation-only matrix; no economy/schema rebuilds by habit."""
from pathlib import Path
import os,sys,subprocess,json,importlib.util
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('window169-'+mode);assert not base.is_relative_to(R);S.mkdir(exist_ok=False)
os.environ['VOYAGER_DELIVERY_ROUND']='169'
spec=importlib.util.spec_from_file_location('delivery',R/'tools/deliver-playable168.py');d=importlib.util.module_from_spec(spec);spec.loader.exec_module(d)
E=d.environment();runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
if mode=='audit':
 assert subprocess.check_output(['git','rev-parse','ronda-168'],cwd=R,text=True).strip()=='0e4e584d67ab9013d63e959147e6ee657ed62481'
 for n in ('src/state.hpp','src/frontend.hpp','src/journey_host.hpp','src/journey.hpp','src/surface_state.hpp','src/surface_flight_owner.hpp','src/return_flight.hpp','tests/settings_tests.cpp','tests/resolution168_tests.cpp'):
  assert (R/n).read_bytes()==subprocess.check_output(['git','show','ronda-168:'+n],cwd=R),n
 for n,h in json.loads((R/'assets/RUNTIME-SHA256.json').read_text()).items():assert d.sha(R/'assets'/n)==h
 p=json.loads((R/'rounds/000169-window-fit.json').read_text())
 for n,h in p['protect_files'].items():assert d.sha(Path(n))==h
 d.run(S,'diff-check',['git','diff','--check'],cwd=R)
elif mode in ('native','i686','sanitizers'):
 flags=['-std=c++17','-O1','-g0','-ffp-contract=off']
 if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
 if mode=='sanitizers':
  flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie'];E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64:thread_local_quarantine_size_kb=256:malloc_context_size=20',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
 B=S/'window-tests';d.run(S,'build',['g++',*flags,R/'tests/window169_tests.cpp','-o',B],env=E)
 assert B.read_bytes()[:5]==(b'\x7fELF\x01'if mode=='i686'else b'\x7fELF\x02')
 d.run(S,'cases',[B],marker='WINDOW169_CASES_PASS',env=E)
elif mode=='sdl':
 T=d.prepare(base)
 flags=['-std=c++17','-O0','-g0','-ffp-contract=off','-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],env=E,text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2','gl'],env=E,text=True).split()+['-lz']
 B=S/'painter32';d.run(S,'painter-build',['g++',*flags,*sdl,R/'tests/window169_sdl_tests.cpp','-o',B,*libs],env=E)
 d.run(S,'painter',['xvfb-run','-a',B,S/'readback'],marker='WINDOW169_SDL_CASES_PASS',env=E)
 d.run(S,'interactive',['xvfb-run','-a','-s','-screen 0 1024x600x24',sys.executable,R/'tests/window169_interactive.py',T/'bin/voyager-native-i686',S/'interactive'],marker='WINDOW169_INTERACTIVE_PASS',env=E,limit=300)
elif mode=='smoke':
 result=d.smoke(base,base/d.STAGING/d.NAME,'stage')
 (S/'results.json').write_text(json.dumps(result,indent=2)+'\n')
else:raise ValueError(mode)
print('WINDOW169_'+mode.upper()+'_PASS')
