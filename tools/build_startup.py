#!/usr/bin/env python3
"""Generated constants only; no JS runtime in delivered executable."""
import json,pathlib
R=pathlib.Path(__file__).resolve().parents[1];d=json.loads((R/'reference/startup.json').read_text())
h=['// Generated from Voyager 1.6.7. Do not edit.','#pragma once','#include <cstdint>','namespace vy::startup {','struct ImageDef {int w,h,x,y;};','inline constexpr ImageDef defs[] = {']
h += [f'{{{a["w"]},{a["h"]},{a["x"]},{a["y"]}}},' for a in d['images']];h+=['};']
# Small image lookup avoids a dependency on a JSON parser.
h+=['struct NamedImage {const char* name; int id;};','inline constexpr NamedImage named[] = {']
h += [f'{{{json.dumps(k)},{v}}},' for k,v in d['names'].items()];h+=['};']
for key in ['aft']:
 h += [f'inline constexpr int {key}[] = {{'+','.join(map(str,d[key]))+'};']
h+=['inline constexpr const char* grades[4][11] = {']
h += ['{'+','.join(json.dumps(v) for v in row)+'},' for row in d['grades']];h+=['};','inline constexpr const char* bottoms[4][3] = {']
h += ['{'+','.join(json.dumps(v) for v in row)+'},' for row in d['bottoms']];h+=['};']
h+=['struct Span {int x,y,w;};','struct Glyph {uint32_t ch; int w,offset,count;};']
spans=[];glyphs=[]
for ch,g in d['glyphs'].items():
 glyphs.append(f'{{{ord(ch)},{g["w"]},{len(spans)},{len(g["spans"])}}}');spans+=g['spans']
h+=['inline constexpr Span spans[] = {'+','.join('{'+','.join(map(str,v))+'}' for v in spans)+'};','inline constexpr Glyph glyphs[] = {'+','.join(glyphs)+'};']
# UI font spans, including marks, are kept distinct from the proportional film type.
spans=[];glyphs=[]
for ch,rows in d['font'].items():
 if len(ch)!=1:continue
 g=[]
 for y,row in enumerate(rows):
  for x,v in enumerate(row):
   if v=='#':g.append([x,y,1])
 glyphs.append(f'{{{ord(ch)},5,{len(spans)},{len(g)}}}');spans+=g
h+=['inline constexpr Span uiSpans[] = {'+','.join('{'+','.join(map(str,v))+'}' for v in spans)+'};','inline constexpr Glyph uiGlyphs[] = {'+','.join(glyphs)+'};']
h+=['struct Note {double beat,midi,duration,velocity;int kind;double pan;};','inline constexpr Note notes[] = {']
for beat,n,dur,vel,kind,pan in d['notes']:h.append('{'+','.join(map(str,[beat,n,dur,vel,['keel','veil','glass'].index(kind),pan]))+'},')
h+=['};','struct Layer {double ratio,amp,detune; bool triangle;};','struct Patch {double attack,release,level;int count; Layer layers[3];};','inline constexpr Patch patches[] = {']
for kind in ['keel','veil','glass']:
 p=d['patches'][kind];ls=['{'+f'{ratio},{amp},{detune},'+str(w=='triangle').lower()+'}' for ratio,w,amp,detune in p['layers']];ls+=['{}']*(3-len(ls));h.append('{'+f'{p["a"]},{p["r"]},{p["level"]},{len(p["layers"])},'+'{'+','.join(ls)+'}},')
h+=['};','struct Box {int x,y,w,h; bool contains(double a,double b)const{return a>=x&&a<x+w&&b>=y&&b<y+h;}};']
for page,rows in d['menuRows'].items():h+=['inline constexpr Box '+page+'Rows[] = {'+','.join('{'+','.join(str(r[k]) for k in ['x','y','w','h'])+'}' for r in rows)+'};']
for key,r in d['credits'].items():h+=['inline constexpr Box credits_'+key+'={'+','.join(str(r[k]) for k in ['x','y','w','h'])+'};']
for page in ['choose','ready']:
 for key in ['keys','sound']:
  rows=d['cabin'][page][key];rows=rows if isinstance(rows,list) else [rows]
  h+=['inline constexpr Box '+page+'_'+key+'[] = {'+','.join('{'+','.join(str(r[k]) for k in ['x','y','w','h'])+'}' for r in rows)+'};']
# filmKeys only depends on language for skip width
for lang in ['es','en']:
 label='ESC / '+('Saltar' if lang=='es' else 'Skip')+' / 1 s';sw=len(label)*6-1+15
 h += [f'inline constexpr Box skip_{lang}={{{480-9-sw},237,{sw},24}};']
h += ['struct Label {const char* key;const char* es;const char* en;};','inline constexpr Label slotLabels[] = {']
for key,val in d['slotMessages']['es'].items(): h.append('{'+','.join(json.dumps(v,ensure_ascii=False) for v in [key,val,d['slotMessages']['en'][key]])+'},')
h += ['};']
h+=['inline constexpr Box filmSound={9,237,77,24};','} // namespace vy::startup']
(R/'src/startup_data.hpp').write_text('\n'.join(h)+'\n')
print('Generated startup constants.')

import hashlib
files=sorted(p for p in (R/"assets").iterdir() if p.suffix in {".rgba",".bin",".vyp"})
(R/"assets/SHA256.json").write_text(json.dumps({str(p.relative_to(R)):hashlib.sha256(p.read_bytes()).hexdigest() for p in files},indent=2)+"\n")
