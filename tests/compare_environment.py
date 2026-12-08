#!/usr/bin/env python3
"""Compare the same extracted environment components at the same camera/time.
Run under Xvfb. This does not claim full-game or real-browser pixel equivalence.
"""
from pathlib import Path
import os,subprocess,json
from PIL import Image
R=Path(__file__).resolve().parents[1];qa=R/'qa';qa.mkdir(exist_ok=True)
env=dict(os.environ,MESA_GL_VERSION_OVERRIDE='1.4',XDG_CONFIG_HOME=str(qa/'compare-config'),XDG_DATA_HOME=str(qa/'compare-data'))
results=[]
for scene,focus in [('start',None),('edge',1272),('seam',8)]:
 for detail,quality in [(1,2),(3,4)]:
     label='environment' if scene=='start' else scene
     bmp=qa/f'native-{label}-detail{detail}.bmp'
     p=subprocess.run([str(R/'bin/voyager-native-i686'),'--quality',str(quality),'--frames','1','--freeze','--environment-only','--capture',str(bmp)]+(['--focus-x',str(focus)] if focus is not None else []),cwd=R,env=env,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,check=True)
     assert 'POINTER_BITS=32' in p.stdout and 'GL_ERRORS=0' in p.stdout
     native=Image.open(bmp).convert('RGB').resize((480,270),Image.Resampling.NEAREST);native.save(bmp.with_suffix('.png'))
     original=Image.open(qa/f'original-{label}-detail{detail}.png').convert('RGB')
     exact=over=0;worst=0;total=480*270;error=0
     oa=original.tobytes();na=native.tobytes()
     for a,b in zip([oa[i:i+3] for i in range(0,480*270*3,3)],[na[i:i+3] for i in range(0,480*270*3,3)]):
         delta=[abs(x-y) for x,y in zip(a,b)];d=max(delta);worst=max(d,worst);error+=sum(delta)
         if d==0:exact+=1
         if d>2:over+=1
     result={'scene':scene,'detail':detail,'native_quality':quality,'pixels':total,'exact_pixels':exact,'exact_percent':100*exact/total,'maximum_channel_difference':worst,'pixels_differing_more_than_2':over,'mean_absolute_channel_difference':error/(total*3)}
     results.append(result);print(json.dumps(result))
     assert over==0 and exact/total>(.99 if scene=='start' else .90),result
(qa/'environment-comparison.json').write_text(json.dumps(results,indent=2)+'\n')
print('PASS 32-bit environment comparison, same camera, noon, time zero, no actors/UI/weather.')
