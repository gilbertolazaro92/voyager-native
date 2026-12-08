#!/usr/bin/env python3
"""Full CPU intro corpus compared to 0.11 hashes, including transition/ES/EN/buttons."""
from pathlib import Path
import subprocess,sys
R=Path(__file__).resolve().parents[1]
expected=[line.split() for line in (R/'reference/startup-frames-0.11.tsv').read_text().splitlines() if not line.startswith('#')]
actual=[line.split()[:3] for line in subprocess.check_output([str(Path(sys.argv[1]).resolve()),'--corpus'],cwd=R,text=True).splitlines()]
assert expected==actual,'Startup RGBA corpus changed'
print('PASS 322 CPU intro frames match 0.11 RGBA hashes exactly (ES/EN, 0..32s, buttons/mute/skip, ship transition).')
