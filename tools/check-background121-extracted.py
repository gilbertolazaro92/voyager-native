#!/usr/bin/env python3
from pathlib import Path
import subprocess,sys
R=Path(__file__).resolve().parents[1]
p=subprocess.run([sys.executable,'-B','tools/check-background121.py','extracted'],cwd=R,capture_output=True,text=True);print(p.stdout,end='');assert p.returncode==0 and not p.stderr,p.stderr
assert '#define VY_PORT_VERSION "0.121.0"'in(R/'src/build_identity.hpp').read_text()
print('BACKGROUND121_EXTRACTED_PASS=1')
