#!/usr/bin/env python3
"""Risk-scoped settings floor168 matrix and explicitly requested playable32 QA."""
from pathlib import Path
import os,sys,json,hashlib,subprocess,shutil,importlib.util
R=Path(__file__).resolve().parents[1];mode=sys.argv[1];base=Path(sys.argv[2]).resolve();S=base/('resolution168-'+mode)
assert mode in ('audit','native','i686','sanitizers','sdl','smoke') and not base.is_relative_to(R)
S.mkdir(exist_ok=False)
spec=importlib.util.spec_from_file_location('delivery',R/'tools/deliver-playable168.py');d=importlib.util.module_from_spec(spec);spec.loader.exec_module(d)
E=d.environment();runtime=S/'runtime';runtime.mkdir(mode=0o700);E['XDG_RUNTIME_DIR']=str(runtime)
if mode=='audit':
 assert subprocess.check_output(['git','rev-parse','ronda-167'],cwd=R,text=True).strip()=='3abfea8d19726f1e30b83ba2863dba916dec107a'
 assert (R/'tests/settings_tests.cpp').read_bytes()==subprocess.check_output(['git','show','ronda-167:tests/settings_tests.cpp'],cwd=R)
 for n,h in json.loads((R/'assets/RUNTIME-SHA256.json').read_text()).items():assert d.sha(R/'assets'/n)==h
 p=json.loads((R/'rounds/000168-resolution-floor.json').read_text())
 for n,h in p['protect_files'].items():assert d.sha(Path(n))==h
 d.run(S,'diff-check',['git','diff','--check'],cwd=R)
 # Compile-free input audit: no schema, owners, economy or game assertions modified.
 changed=set(subprocess.check_output(['git','diff','--name-only','ronda-167'],cwd=R,text=True).splitlines());assert changed<=set(p['changes'])
 print('Historical settings assertions byteexact; assets/protected/scope PASS')
elif mode in ('native','i686','sanitizers'):
 (S/'reference').mkdir();(S/'tools').mkdir()
 # Historical generated oracles were pruned before168. Recreate from the exact
 # retained1.6.7 source and UNMODIFIED historical exporter, never native output.
 shutil.copytree(R/'reference/original-1.6.7',S/'reference/original-1.6.7')
 shutil.copy2(R/'tools/export_settings.cjs',S/'tools/export_settings.cjs')
 oracle_env=E.copy();oracle_env['NODE_NO_WARNINGS']='1'
 d.run(S,'original-settings-oracle',['node','--experimental-vm-modules',S/'tools/export_settings.cjs'],marker='41895 mono wind samples',env=oracle_env)
 flags=['-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=3','--param=ggc-min-heapsize=12288']
 if mode=='i686':flags+=['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse']
 else:E.pop('PKG_CONFIG_LIBDIR',None)
 if mode=='sanitizers':
  flags[1]='-O0';flags+=['-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie'];E.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1:quarantine_size_mb=64:thread_local_quarantine_size_kb=256:malloc_context_size=20',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
 sdl=subprocess.check_output(['pkg-config','--cflags','sdl2'],env=E,text=True).split();libs=subprocess.check_output(['pkg-config','--libs','sdl2'],env=E,text=True).split()+['-lz']
 B=S/'settings-tests';d.run(S,'build',['g++',*flags,*sdl,R/'tests/resolution168_tests.cpp','-o',B,*libs],env=E)
 assert B.read_bytes()[:5]==(b'\x7fELF\x01'if mode=='i686'else b'\x7fELF\x02')
 d.run(S,'cases',[B],marker='RESOLUTION168_CASES_PASS',env=E)
elif mode=='sdl':
 T=d.prepare(base)
 d.run(S,'interactive',['xvfb-run','-a',sys.executable,R/'tests/resolution168_interactive.py',T/'bin/voyager-native-i686',S/'interactive'],marker='RESOLUTION168_INTERACTIVE_PASS',env=E,limit=300)
elif mode=='smoke':
 T=base/'playable168'/d.NAME
 result=d.smoke(base,T,'stage')
 (S/'results.json').write_text(json.dumps(result,indent=2)+'\n')
print('RESOLUTION168_'+mode.upper()+'_PASS')
