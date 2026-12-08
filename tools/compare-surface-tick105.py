#!/usr/bin/env python3
"""Read-only byte comparison; only wallclock and validated checksum may differ."""
from pathlib import Path
import hashlib,re
sha=lambda b:hashlib.sha256(b).hexdigest()
def comparable(raw):
 text=raw.decode();at=text.rfind('CHECKSUM ');assert at>=0
 h=14695981039346656037
 for b in text[:at].encode():h=((h^b)*1099511628211)&((1<<64)-1)
 assert int(text[at:].split()[1])==h,'Invalid pre-normalization checksum'
 body=text[:at];body,n=re.subn(r'(?m)^(META2 )\d+( )',r'\g<1>FIXED_WALLCLOCK\2',body);assert n==1
 return body.encode()
def compare(current,previous):
 rows=[]
 for p in sorted(current.iterdir()):
  if not p.is_file():continue
  if '.vyn'not in p.name and p.suffix not in ['.bmp','.txt']:continue
  o=previous/p.name;assert o.is_file(),p
  a,b=p.read_bytes(),o.read_bytes();kind='EXACT_NO_NORMALIZATION'
  if a!=b:
   assert '.vyn'in p.name and comparable(a)==comparable(b),('PREVIOUS_APP_MECHANICS_DIFFER',p.name)
   kind='ONLY_META2_WALLCLOCK_AND_VALIDATED_FNV_CHECKSUM'
  rows.append(dict(name=p.name,bytes=len(a),sha256=sha(a),previous_sha256=sha(b),comparison=kind))
 assert len(rows)==57,len(rows)
 return rows
