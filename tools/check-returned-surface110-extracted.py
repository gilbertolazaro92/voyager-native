#!/usr/bin/env python3
"""Extracted source integration proof without building/distributing the game."""
from pathlib import Path
import subprocess,sys
R=Path(__file__).resolve().parents[1]
p=subprocess.run([sys.executable,'-B',str(R/'tools/check-returned-surface110.py'),'extracted'],cwd=R,capture_output=True,text=True)
print(p.stdout,end='');assert p.returncode==0 and not p.stderr,(p.returncode,p.stderr)
s=(R/'src/build_identity.hpp').read_text();assert '#define VY_PORT_VERSION "0.110.0"' in s and '#define VY_BASE_VERSION "1.6.14"' in s
print('RETURNED_SURFACE110_EXTRACTED_PASS=1')
