#!/usr/bin/env python3
"""Recover the retired, redundant 32-file1756 subset from pinned local Git data.
Does not execute original code; destination must be fresh and outside project.
"""
from pathlib import Path
import hashlib,json,subprocess,sys
R=Path(__file__).resolve().parents[1]
def restore(destination):
 raw=Path(destination);dest=raw.resolve()
 if raw.exists()or raw.is_symlink()or dest.is_relative_to(R):raise RuntimeError('Fresh destination outside project required')
 meta=json.loads((R/'reference/BASE-1756-DELTA-204.json').read_text())
 expected={r['path']:r['new_sha256']for r in meta['files']if r['status']!='same'and r['path']not in ('index.html','voyager.xdc')}
 assert len(expected)==32;contents={}
 for n,h in expected.items():
  p=Path(n);assert not p.is_absolute()and '..'not in p.parts and '\\'not in n
  b=subprocess.check_output(['git','show','18c4d98bc5feadb17af2ad48fc5e5ad7c5523095:reference/base1756-source204/'+n],cwd=R)
  assert hashlib.sha256(b).hexdigest()==h,n;contents[n]=b
 dest.mkdir(parents=True,exist_ok=False)
 for n,b in contents.items():
  p=dest/n;p.parent.mkdir(parents=True,exist_ok=True)
  with p.open('xb')as f:f.write(b)
 print('REFERENCE204_RESTORED_PASS files=32')
if __name__=='__main__':
 if len(sys.argv)!=2:raise SystemExit('Usage: restore-reference204.py NEW_DEST')
 restore(sys.argv[1])
