#!/usr/bin/env python3
from pathlib import Path
import subprocess,sys
R=Path(__file__).resolve().parents[1]
p=subprocess.run([sys.executable,'-B',str(R/'tools/check-ground-cargo112.py'),'extracted'],cwd=R,capture_output=True,text=True);print(p.stdout,end='');assert p.returncode==0 and not p.stderr,(p.returncode,p.stderr)
assert '#define VY_PORT_VERSION "0.112.0"' in (R/'src/build_identity.hpp').read_text()
print('GROUND_CARGO112_EXTRACTED_PASS=1')
