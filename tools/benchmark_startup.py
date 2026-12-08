#!/usr/bin/env python3
"""Compare CPU compositors with an archived 0.11 ZIP. No GPU/target-FPS claim.
Usage: python3 tools/benchmark_startup.py /path/to/voyager-native-0.11.0.zip
The old ZIP is backed up in Drive; not shipped redundantly in current release.
"""
from pathlib import Path
import tempfile,subprocess,zipfile,shutil,json,statistics,sys,platform
R=Path(__file__).resolve().parents[1];Q=R/'qa'
version=json.loads((R/'package.json').read_text())['version'];tag=version.split('.')[1]
old=Path(sys.argv[1]).resolve();report={'optimized_version':version,'scope':'CPU render only; 322 frames per build; no window/audio/GPU; includes lazy decoding; host not Atom/GMA950','host':platform.machine(),'architectures':{}}
with tempfile.TemporaryDirectory(prefix='startup-benchmark-',dir=Q) as tmp:
 T=Path(tmp);(T/'src').mkdir();(T/'tools').mkdir();shutil.copy2(R/'tools/startup_benchmark.cpp',T/'tools')
 with zipfile.ZipFile(old) as z:
  for n in z.namelist():
   bits=n.split('/')
   if len(bits)==3 and bits[1]=='src':(T/'src'/bits[2]).write_bytes(z.read(n))
 for arch,flags in [('native',[]),('i686',['-m32','-march=i686','-mtune=atom','-msse2','-mfpmath=sse'])]:
  rows={}
  for name,base in [('baseline',T),('optimized',R)]:
   exe=T/f'{name}-{arch}'
   cmd=['g++','-O2','-std=c++17','-ffp-contract=off',*flags,*subprocess.check_output(['pkg-config','--cflags','sdl2'],text=True).split(),str(base/'tools/startup_benchmark.cpp'),'-o',str(exe),*subprocess.check_output(['pkg-config','--libs','sdl2','gl'],text=True).split(),'-lz']
   subprocess.run(cmd,check=True)
   text=subprocess.check_output([str(exe),'--corpus'],cwd=R,text=True)
   (Q/f'startup-{name}{tag}-{arch}.txt').write_text(text);rows[name]=[l.split() for l in text.splitlines()]
  assert len(rows['baseline'])==len(rows['optimized'])==322
  assert all(b[:3]==a[:3] for b,a in zip(rows['baseline'],rows['optimized'])),'Visual hash changed'
  data={'identical_RGBA_hashes':322}
  for section,select in [('all',lambda r:True),('ship_transition_30_to_32',lambda r:int(r[1])>=150)]:
   b=[float(r[3]) for r in rows['baseline'] if select(r)];a=[float(r[3]) for r in rows['optimized'] if select(r)]
   data[section]={'samples':len(a),'baseline_mean_ms':statistics.mean(b),'optimized_mean_ms':statistics.mean(a),'mean_speedup':statistics.mean(b)/statistics.mean(a),'optimized_max_ms':max(a)}
  report['architectures'][arch]=data
(Q/f'startup-performance{tag}.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report,indent=2))
