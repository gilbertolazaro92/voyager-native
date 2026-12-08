#!/usr/bin/env python3
from pathlib import Path
import os,subprocess,sys
R=Path(__file__).resolve().parents[1];B=Path.home()/'.cache/local120/extracted';B.mkdir(parents=True,exist_ok=True)
p=subprocess.run(['g++','-std=c++17','-O1','-g0','-ffp-contract=off','--param=ggc-min-expand=2','--param=ggc-min-heapsize=8192','tests/local120_tests.cpp','-o',str(B/'cpu'),'-lz'],cwd=R,capture_output=True,text=True);assert p.returncode==0 and not p.stderr,p.stderr
p=subprocess.run([str(B/'cpu'),'--small'],cwd=R,capture_output=True,text=True);print(p.stdout,end='');assert p.returncode==0 and not p.stderr,(p.returncode,p.stderr)
s=(R/'src/build_identity.hpp').read_text();assert '#define VY_PORT_VERSION "0.120.0"'in s and '#define VY_BASE_VERSION "1.6.14"'in s
print('LOCAL120_EXTRACTED_PASS=1')
