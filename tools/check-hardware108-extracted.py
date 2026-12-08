#!/usr/bin/env python3
"""Light extraction check; explicitly i686 ONLY. Not another game build."""
from pathlib import Path
import subprocess,tempfile,os,json
R=Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory(prefix='vy108-extracted-')as t:
 p=Path(t);src=p/'test.cpp';src.write_text('#include "'+str(R/'src/build_identity.hpp')+'"\n#include <string_view>\nstatic_assert(std::string_view(vy::build::version)=="0.108.0");\nstatic_assert(std::string_view(vy::build::base)=="1.6.14");\n#include "'+str(R/'tests/hardware108_tests.cpp')+'"\n')
 c=subprocess.run(['g++','-std=c++17','-O1','-m32','-march=i686','-msse2','-mfpmath=sse',str(src),'-o',str(p/'cpu')],capture_output=True,text=True);assert c.returncode==0 and not c.stderr,c.stderr
 c=subprocess.run([str(p/'cpu')],capture_output=True,text=True);assert c.returncode==0 and not c.stderr and 'pointerBits=32'in c.stdout;print(c.stdout,end='')
for n in ['probar-hardware.sh','recompilar.sh','recompilar-i686.sh']:
 p=subprocess.run(['bash','-n',str(R/n)],capture_output=True,text=True);assert p.returncode==0 and not p.stderr
print('HARDWARE108_EXTRACTED_I686_PASS=1')
