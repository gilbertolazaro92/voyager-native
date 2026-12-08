#!/usr/bin/env python3
"""Restore selected pruned development files from the verified full release ZIP.
Usage: python3 tools/restore-pruned.py /path/to/voyager-native-0.29.0.zip --prefix reference/lighting-1.6.7/
Omit --prefix to restore all archived files removed by the space cleanup.
The existing game needs none of these files to run. No network access or credentials.
"""
import argparse, hashlib, json, pathlib, zipfile
ROOT = pathlib.Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('archive', type=pathlib.Path)
p.add_argument('--prefix', default='', help='Restore only paths starting with this project-relative prefix')
p.add_argument('--manifest',type=pathlib.Path,default=ROOT/'tools/pruned-workspace.json',help='Recovery manifest (029 default; qa/pruned30.json or qa/pruned31.json)')
a = p.parse_args()
m = json.loads(a.manifest.read_text())
#030 used a flat archive identity; normalize it without trusting an arbitrary member path.
if isinstance(m['archive'],str):
    m={'archive':{'name':m['archive'],'sha256':m['sha256'],'member_prefix':m['archive'].removesuffix('.zip')+'/'},'recoverable':m['archived_removed']}
def digest(path):
    h = hashlib.sha256()
    with path.open('rb') as f:
        for b in iter(lambda: f.read(1048576), b''): h.update(b)
    return h.hexdigest()
if digest(a.archive) != m['archive']['sha256']:
    raise SystemExit('Wrong release ZIP or checksum mismatch. Nothing restored.')
selected = [r for r in m['recoverable'] if r['path'].startswith(a.prefix)]
with zipfile.ZipFile(a.archive) as z:
    for r in selected:
        rel = pathlib.PurePosixPath(r['path'])
        if rel.is_absolute() or '..' in rel.parts: raise SystemExit('Unsafe manifest path')
        data = z.read(m['archive']['member_prefix']+r['path'])
        if len(data)!=r['bytes'] or hashlib.sha256(data).hexdigest()!=r['sha256']:
            raise SystemExit('Archived file mismatch: '+r['path'])
        dest = ROOT/r['path']
        if dest.exists() and digest(dest)!=r['sha256']:
            raise SystemExit('Refusing to overwrite changed file: '+r['path'])
    for r in selected:
        dest = ROOT/r['path']
        if dest.exists(): continue
        info = z.getinfo(m['archive']['member_prefix']+r['path'])
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(z.read(info))
        dest.chmod((info.external_attr >> 16) & 0o777 or 0o644)
print(f'Restored/verified {len(selected)} files. Delete the downloaded ZIP afterwards to keep the workspace small.')
