#!/usr/bin/env python3
"""Versioned source/runtime/selected QA archive. Keep only one temporary package locally.
Historical/generated corpora may be pruned from the workspace: see WORKSPACE.md.
Never package user saves, caches, sanitizer/test binaries or interactive working directories.
"""
import pathlib, zipfile, hashlib, json
R=pathlib.Path(__file__).resolve().parents[1]
version=json.loads((R/'package.json').read_text())['version']
round_id=str(int(version.split('.')[1]))
mode_file=R/'qa/delivery-mode.json'
if mode_file.is_file():
 mode=json.loads(mode_file.read_text())
 if mode.get('version')==version and mode.get('mode')=='source-only':
  raise SystemExit('Source-only round: game executables remain048. Use the current tools/source_roundNN.py; do not label old binaries as a new game release.')
O=R.parent/'entregas';O.mkdir(exist_ok=True)
dest=O/f'voyager-native-{version}.zip'
keep_qa={'baseline29.sha256.json','pruned30.json','closure36.json','pending36.json','closure37.json','backup37.json','pruned37.json','closure38.json','backup38.json','pruned38.json','closure39.json','backup39.json','pruned39.json','closure40.json','backup40.json','pruned40.json','closure41.json','backup41.json','pruned41.json','closure42.json','backup42.json','pruned42.json','closure43.json','backup43.json','pruned43.json','closure44.json','backup44.json','pruned44.json','closure45.json','backup45.json','pruned45.json','closure46.json','backup46.json','pruned46.json','closure47.json','backup47.json','pruned47.json'}
exclude_parts={'node_modules','__pycache__','.git','.cache','sanitizer29','sanitizer30','sanitizer31','sanitizer32','sanitizer33','sanitizer34','sanitizer35','sanitizer36','sanitizer37','sanitizer38','sanitizer39','sanitizer40','sanitizer41','sanitizer42','sanitizer43','sanitizer44','sanitizer45','sanitizer46','sanitizer47','sanitizer48'}
with zipfile.ZipFile(dest,'w',zipfile.ZIP_DEFLATED,compresslevel=9) as z:
 for p in sorted(R.rglob('*')):
  if not p.is_file():continue
  rel=p.relative_to(R)
  if any(a in exclude_parts for a in rel.parts):continue
  if rel.parts[0]=='bin' and p.name not in {'voyager-native','voyager-native-i686'}:continue
  if rel.parts[0]=='qa':
   if len(rel.parts)!=2:continue
   selected=(p.name in keep_qa or p.name.endswith(round_id+'.log') or p.name.endswith(round_id+'.json') or p.name.endswith('-0'+round_id+'.png'))
   if '.trial.' in p.name or not selected or p.name in {f'progress{round_id}.json',f'package{round_id}.log',f'targeted{round_id}-first.log',f'backup{round_id}.json',f'closure{round_id}.json',f'package-final{round_id}.json',f'post-cleanup{round_id}.log',f'targeted{round_id}.log',f'release{round_id}.log',f'build{round_id}.log',f'frost-cpu{round_id}.log',f'frost-game{round_id}.log',f'frost-game-build{round_id}.log',f'water-cpu{round_id}.log',f'water-game{round_id}.log',f'water-game-build{round_id}.log',f'water-cpu-build{round_id}.log',f'npm{round_id}.log'}:continue
  if len(rel.parts)==1 and p.suffix=='.log':continue
  z.write(p,f'voyager-native-{version}/{rel.as_posix()}')
 if z.testzip():raise RuntimeError('ZIP CRC failure')
sha=hashlib.sha256(dest.read_bytes()).hexdigest()
(O/f'voyager-native-{version}.sha256').write_text(f'{sha}  {dest.name}\n')
print(dest,'bytes',dest.stat().st_size,'SHA256',sha)
