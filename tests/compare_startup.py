#!/usr/bin/env python3
"""Controlled original intro components vs native, not full browser equivalence."""
from pathlib import Path
import os,subprocess,json
from PIL import Image,ImageChops,ImageStat
R=Path(__file__).resolve().parents[1];Q=R/'qa'
env=dict(os.environ,SDL_AUDIODRIVER='dummy',MESA_GL_VERSION_OVERRIDE='1.4',XDG_CONFIG_HOME=str(Q/'startup-compare-config'),XDG_DATA_HOME=str(Q/'startup-compare-data'))
results=[]
for t in [0,1,4,8,10,12,12.5,14,16,16.5,18,20,20.5,21,24,28,30,31,31.8]:
 p=Q/f'native-intro-{t}.bmp'
 out=subprocess.check_output([str(R/'bin/voyager-native-i686'),'--start-page','intro','--intro-time',str(t),'--language','es','--freeze','--frames','1','--capture',str(p)],cwd=R,env=env,text=True,stderr=subprocess.STDOUT)
 assert 'POINTER_BITS=32' in out and 'GL_ERRORS=0' in out,out
 a=Image.open(p).convert('RGB').resize((480,270),Image.Resampling.NEAREST);a.save(p.with_suffix('.png'));b=Image.open(Q/f'original-intro-{t}.png').convert('RGB');d=ImageChops.difference(a,b)
 hist=d.histogram();mae=sum((i%256)*n for i,n in enumerate(hist))/(480*270*3)
 raw=d.tobytes();ds=[raw[i:i+3] for i in range(0,len(raw),3)];exact=sum(max(x)==0 for x in ds);over=sum(max(x)>8 for x in ds);maximum=max(max(x) for x in ds)
 row={'time':t,'pixels':480*270,'exact_percent':100*exact/(480*270),'mean_absolute_channel_difference':mae,'maximum_channel_difference':maximum,'pixels_over_8':over,'percent_over_8':100*over/(480*270)};results.append(row);print(json.dumps(row))
 # A declared perceptual regression bound, NOT pixel identity: alpha rounding,
 # nearest-neighbor tie rules and some actor pose rasterization still differ.
 assert mae<1.0 and over/(480*270)<.003,row
for lang in ['es','en']:
 for page,t in [('choose',0)]+[('title',t) for t in [0,1.5,2.5,4.15]]:
  tag=f'{page}-{lang}'+(f'-{t}' if page=='title' else '')
  p=Q/f'native-{tag}.bmp'
  subprocess.check_output([str(R/'bin/voyager-native-i686'),'--start-page',page,'--menu-time',str(t),'--language',lang,'--freeze','--frames','1','--capture',str(p)],cwd=R,env=env,stderr=subprocess.STDOUT)
  a=Image.open(p).convert('RGB').resize((480,270),Image.Resampling.NEAREST);a.save(p.with_suffix('.png'));b=Image.open(Q/f'original-{tag}.png').convert('RGB');d=ImageChops.difference(a,b);hist=d.histogram();mae=sum((i%256)*n for i,n in enumerate(hist))/(480*270*3)
  row={'screen':tag,'mean_absolute_channel_difference':mae};results.append(row);print(json.dumps(row));assert mae<.12,row
(Q/'startup-comparison.json').write_text(json.dumps(results,indent=2)+'\n')
print('PASS 19 intro frames and 10 cabin/title screens i686 within declared non-identical rasterization bounds. Full 1x1 remains unfinished.')
