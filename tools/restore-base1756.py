#!/usr/bin/env python3
"""Restore exact original1.7.56 as DATA from verified1750 plus delta, offline.
Never executes original code. New destination only; historical originals untouched.
"""
from pathlib import Path,PurePosixPath
import hashlib,json,tarfile,sys,tempfile,subprocess
R=Path(__file__).resolve().parents[1]
sha=lambda b:hashlib.sha256(b).hexdigest()
def safe(name):
 p=PurePosixPath(name)
 if p.is_absolute()or not p.parts or str(p)!=name or any(x in ('.','..')for x in p.parts)or '\\'in name:raise RuntimeError('Unsafe reference path')
 return p
def restore(destination,old=None):
 rawDest=Path(destination).expanduser()
 if rawDest.exists()or rawDest.is_symlink():raise RuntimeError('Need fresh destination outside project/old source')
 dest=rawDest.resolve()
 if dest.exists()or dest.is_symlink()or dest.is_relative_to(R):raise RuntimeError('Need fresh destination outside project/old source')
 if old is None:
  # Generated scratch only; never remove an existing historical source.
  with tempfile.TemporaryDirectory(prefix='original1750-for1756-',dir=Path.home()/'.cache')as tmp:
   previous=Path(tmp)/'original1750'
   subprocess.run([sys.executable,str(R/'tools/restore-base1750.py'),str(previous)],check=True)
   return restore(dest,previous)
 old=Path(old).resolve()
 if dest==old or old.is_relative_to(dest)or dest.is_relative_to(old):raise RuntimeError('Need fresh destination outside project/old source')
 meta=json.loads((R/'reference/BASE-1756-DELTA-204.json').read_text());previous=json.loads((R/meta['previous_manifest']).read_text());expectedOld={r['path']:r['new_sha256']for r in previous['files']}
 # Validate the WHOLE old tree, including the four omitted in the new original.
 for n,h in expectedOld.items():safe(n);assert sha((old/n).read_bytes())==h,'Original1750 mismatch '+n
 rows=meta['files'];expected={r['path']:r for r in rows};assert len(expected)==len(rows)==762
 removed={r['path']:r['old_sha256']for r in meta['removed']};assert set(expectedOld)-set(expected)==set(removed)
 for n,h in removed.items():safe(n);assert h==expectedOld[n]
 archive=R/meta['delta_archive'];blob=archive.read_bytes();assert len(blob)==meta['delta_bytes']and sha(blob)==meta['delta_sha256'],'Delta archive mismatch'
 changes={}
 with tarfile.open(archive,'r:xz')as t:
  for m in t.getmembers():
   safe(m.name);assert m.isfile()and m.name not in changes,'Nonregular/duplicate delta member';row=expected[m.name];assert row['status']in ('changed','new')and m.size==row['bytes'];b=t.extractfile(m).read();assert sha(b)==row['new_sha256'];changes[m.name]=b
 assert set(changes)=={r['path']for r in rows if r['status']!='same'}
 for row in rows:
  n=row['path'];safe(n)
  if row['old_sha256']is not None:assert expectedOld[n]==row['old_sha256']
  else:assert n not in expectedOld and row['status']=='new'
  b=changes[n]if n in changes else(old/n).read_bytes();assert len(b)==row['bytes']and sha(b)==row['new_sha256']
 # All sources checked before creating the destination, no partial overwrite.
 dest.mkdir(parents=True,exist_ok=False)
 for row in rows:
  n=row['path'];b=changes[n]if n in changes else(old/n).read_bytes();out=dest/n;out.parent.mkdir(parents=True,exist_ok=True)
  with out.open('xb')as f:f.write(b)
 for row in rows:assert sha((dest/row['path']).read_bytes())==row['new_sha256']
 assert not any((dest/n).exists()for n in removed)
 print('ORIGINAL1756_RESTORED_PASS files=762',flush=True)
 return dest
if __name__=='__main__':
 if len(sys.argv)not in (2,3):raise SystemExit('Usage: restore-base1756.py NEW_DEST [VERIFIED_ORIGINAL1750]')
 restore(sys.argv[1],sys.argv[2]if len(sys.argv)>2 else None)
