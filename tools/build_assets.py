#!/usr/bin/env python3
"""Bake original art into one legacy-GL-safe 1024x1024 RGBA texture (build only)."""
import sys, json, pathlib, struct, hashlib
from PIL import Image
ROOT=pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'reference/original-1.6.7'))
import art
A=art.build_assets(); images=[]
for name,t in A['tiles'].items():
    im=Image.new('RGBA',(16,16)); pix=im.load()
    for y,row in enumerate(t['rows']):
        for x,key in enumerate(row):
            col=A['tilePal'].get(key)
            if col: pix[x,y]=tuple(bytes.fromhex(col[1:]))+(255,)
    images.append(('tile_'+name.replace('-','_'),im))
for ch in range(32,127):
    glyph=A['font'].get(chr(ch)) if ch != 32 else None
    im=Image.new('RGBA',(6,9)); pix=im.load()
    if glyph:
        for y,row in enumerate(glyph):
            for x,v in enumerate(row):
                if v not in '0 .':pix[x,y]=(255,255,255,255)
    images.append(('font_'+str(ch),im))
for name in json.loads((ROOT/'reference/frames.json').read_text()):
    images.append((name,Image.open(ROOT/'reference'/f'{name}.png').convert('RGBA')))
atlas=Image.new('RGBA',(1024,1024)); x=y=rowh=1; rects={}
for name,im in images:
    if x+im.width+1>1024:x=1;y+=rowh+1;rowh=0
    if y+im.height+1>1024:raise RuntimeError('Atlas overflow')
    atlas.paste(im,(x,y));rects[name]=(x,y,im.width,im.height)
    x+=im.width+1;rowh=max(rowh,im.height)
(ROOT/'assets/atlas.rgba').write_bytes(atlas.tobytes())
atlas.save(ROOT/'assets/atlas.png')
(ROOT/'assets/world.bin').write_bytes((ROOT/'reference/world.bin').read_bytes())
header=['// Generated from Voyager 1.6.7 original art. Do not edit.','#pragma once','namespace vy {','struct Sprite { int x,y,w,h; };']
for name,box in rects.items():header.append(f'inline constexpr Sprite {name} = {{{",".join(map(str,box))}}};')
header.append('inline constexpr Sprite glyphs[] = {'+','.join('font_'+str(i) for i in range(32,127))+'};')
for state,count in [('idle',8),('walk',16),('jet',4),('air',4)]:
    header.append('inline constexpr Sprite eva_'+state+'[] = {'+','.join(f'eva_{state}_{i}' for i in range(count))+'};')
# IDs match world.js. The last two are not used by the seed fixture and must not be faked.
names=['bedrock','grass','dirt','stone','sand','sandstone','snow','ice','ash','bedrock','ore_copper','ore_iron','ore_gold','crystal']
for v in range(3):header.append(f'inline constexpr Sprite tiles{v}[] = {{'+','.join('tile_'+s+(f'_{v}' if v else '') for s in names)+'};')
header.append('}')
(ROOT/'src/assets.hpp').write_text('\n'.join(header)+'\n')
presets=json.loads((ROOT/'reference/presets.json').read_text()); h=['// Generated from core/effects.js 1.6.7.','#pragma once','namespace vy {','struct Quality { const char* id; int originalScale,stars,maxParticles,clouds,ridges,variants; double particles; bool glow,blend,sunHalo,wind; };','inline constexpr Quality qualities[] = {']
for id,p in presets.items():
    fields=[f'"{id}"',p['resolutionScale'],p['starCount'],p['maxParticles'],p['cloudLayers'],p['ridgeLayers'],p['tileVariants'],p['particleMultiplier'],str(p['glow']).lower(),str(p['blend']).lower(),str(p['sunHalo']).lower(),str(p['wind']).lower()]
    h.append('  {'+','.join(map(str,fields))+'},')
h.extend(['};','}']);(ROOT/'src/quality.hpp').write_text('\n'.join(h)+'\n')
manifest={str(p.relative_to(ROOT)):hashlib.sha256(p.read_bytes()).hexdigest() for p in [ROOT/'assets/atlas.rgba',ROOT/'assets/world.bin']}
(ROOT/'assets/SHA256.json').write_text(json.dumps(manifest,indent=2)+'\n')
print(f'Original atlas packed: 1024x1024, used through row {y+rowh}; 6 original presets exported.')
