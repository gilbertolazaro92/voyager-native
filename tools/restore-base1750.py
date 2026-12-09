#!/usr/bin/env python3
"""Reconstruct verified original1.7.50 from preserved137 + exact delta, no network.
New destination only. Never overwrites historical sources or executes contents.
"""
from pathlib import Path,PurePosixPath
import hashlib,json,tarfile,sys
R=Path(__file__).resolve().parents[1]
sha=lambda b:hashlib.sha256(b).hexdigest()
def restore(destination,old=None):
 meta=json.loads((R/'reference/BASE-1750-DELTA-145.json').read_text());old=Path(old or meta['previous_complete_workspace']).resolve();dest=Path(destination).resolve()
 if dest.exists()or dest==old or old.is_relative_to(dest)or dest.is_relative_to(R):raise RuntimeError('Need fresh destination outside project/old source')
 archive=R/meta['delta_archive'];raw=archive.read_bytes();assert len(raw)==meta['delta_bytes']and sha(raw)==meta['delta_sha256'],'Delta archive mismatch'
 rows=meta['files'];expected={row['path']:row for row in rows};assert len(expected)==755
 def safe(name):
  p=PurePosixPath(name)
  if p.is_absolute()or not p.parts or any(x in ('.','..')for x in p.parts)or '\\'in name:raise RuntimeError('Unsafe reference path')
  return p
 changes={}
 with tarfile.open(archive,'r:xz')as t:
  for member in t.getmembers():
   safe(member.name)
   if not member.isfile()or member.name in changes:raise RuntimeError('Nonregular/duplicate delta entry')
   row=expected[member.name];assert row['status']in ('changed','new');b=t.extractfile(member).read();assert len(b)==row['bytes']and sha(b)==row['new_sha256'];changes[member.name]=b
 assert set(changes)=={row['path']for row in rows if row['status']!='same'}
 # Validate every old dependency before creating even the first output file.
 for row in rows:
  safe(row['path'])
  if row['old_sha256']is not None:assert sha((old/row['path']).read_bytes())==row['old_sha256'],'Original137 mismatch '+row['path']
 dest.mkdir(parents=True,exist_ok=False)
 for row in rows:
  name=row['path'];b=changes[name]if name in changes else(old/name).read_bytes();assert sha(b)==row['new_sha256'];out=dest/name;out.parent.mkdir(parents=True,exist_ok=True)
  with out.open('xb')as f:f.write(b)
 # Included pyc are archival bytes only. Never import/run reconstructed sources.
 for row in rows:assert sha((dest/row['path']).read_bytes())==row['new_sha256']
 print('ORIGINAL1750_RESTORED_PASS files='+str(len(rows)),flush=True)
 return dest
if __name__=='__main__':
 if len(sys.argv)not in (2,3):raise SystemExit('Usage: restore-base1750.py NEW_DEST [PRESERVED_137]')
 restore(sys.argv[1],sys.argv[2]if len(sys.argv)>2 else None)
