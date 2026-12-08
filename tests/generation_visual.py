#!/usr/bin/env python3
"""Diagnostic tile-index maps, not artwork/gameplay-equivalence screenshots."""
from pathlib import Path
import subprocess,struct,json
from PIL import Image,ImageDraw
R=Path(__file__).resolve().parents[1];out=subprocess.check_output([str(R/'bin/generation-tests-i686'),'--dump'],cwd=R,text=True);rows=[]
palette=['#070c18','#628f58','#795e48','#686b72','#cebc81','#a38b61','#dceaf3','#8dbfda','#645c60','#34333c','#bf804f','#a4a6ad','#e6c461','#ac91d8','#7357a0','#d76444']
for line in (R/'reference/generation/manifest.txt').read_text().splitlines():
 id,seed,w,base,air,ground,type=line.split();w,air,ground=map(int,[w,air,ground]);rows_n=air+ground
 source=(R/f'reference/generation/{id}.bin').read_bytes()[32:32+w*rows_n];native=(R/f'qa/generated/{id}.tiles').read_bytes();assert source==native,id
 rows.append(dict(case=id,type=type,seed=seed,width=w,tiles=len(native),mismatches=0))
 if id not in ['planet-02','planet-14','planet-18','planet-22','planet-26']:continue
 image=Image.frombytes('P',(w,rows_n),native);colors=[]
 for color in palette:colors.extend(bytes.fromhex(color[1:]))
 image.putpalette(colors+[0]*(768-len(colors)));image=image.convert('RGB').resize((w*3,rows_n*3),Image.Resampling.NEAREST)
 canvas=Image.new('RGB',(max(768,w*3),rows_n*3+76),'#0a101d');canvas.paste(image,(0,70));draw=ImageDraw.Draw(canvas);draw.text((12,10),f'NATIVE GENERATION | {type.upper()} | SEED {seed} | {w} COLUMNS',fill='#a2e6dd');draw.text((12,30),'DIAGNOSTIC TILE MAP, NOT FINAL ART | ORIGINAL COMPARISON: 0 TILE MISMATCHES',fill='#f1c66f');draw.text((12,48),'SURFACE / CAVES / ORE / BEDROCK | NO GALAXY OR FREE SEED SELECTION YET',fill='#9baac3');canvas.save(R/f'qa/native-generation-map-{type}.png')
(R/'qa/generation-comparison.json').write_text(json.dumps(rows,indent=2)+'\n');(R/'qa/generation-visual.log').write_text(out+'PASS tile-index diagnostic maps; 44 native arrays equal complete original tile arrays.\n')
print('PASS 44 full native tile-array comparisons, 5 diagnostic maps (not final terrain art or new playable destinations).')
