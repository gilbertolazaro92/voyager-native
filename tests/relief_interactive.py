#!/usr/bin/env python3
"""Actual SDL/i686: natural cave, T/lighting, paused save, process restart and pointer mining."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/relief-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.12)
def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.3);press('F9')
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None
 line=next(l for l in out.splitlines() if l.startswith('RELIEF_FINAL '));return dict(v.split('=') for v in line.split()[1:])
def record():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 12',' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24'));return lines,next(l for l in lines if l.startswith('RELIEF12 '))
try:
 subprocess.check_call([str(R/'bin/relief-tests-i686'),'--fixture',str(slot)],cwd=R)
 boot();press('Escape','t');time.sleep(.2)
 geo=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines());x,y,w,h=[int(geo[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa/native-relief-interactive-030.png')
 press('Escape','F5');saved,stamp=record();assert stamp=='RELIEF12 1 12345 256 234';broken=int(saved[4]);assert broken==0
 time.sleep(.4);press('F5');again,again_stamp=record();assert saved[1:5]==again[1:5] and stamp==again_stamp,'paused geometry/stamp changed'
 final=close();anchor_count=final['anchors'];assert final['enabled']=='1' and int(final['anchors'])>0 and int(final['draws'])>0 and final['uploads']=='1',final
 boot();press('F5');loaded,loaded_stamp=record();assert loaded[1:5]==saved[1:5] and loaded_stamp==stamp,'process roundtrip changed map/position/stamp';final=close();assert final['enabled']=='1' and final['uploads']=='1',final
 boot();press('Escape','t');xdo('mousemove','--window',wid,480,380);xdo('mousedown','1');time.sleep(1.3);xdo('mouseup','1');press('Escape','F5');mined,mined_stamp=record();assert int(mined[4])>broken and mined_stamp==stamp,'pointer drill did not preserve natural stamp';final=close();assert final['enabled']=='1' and final['anchors']==anchor_count,final
 boot();press('F5');reloaded,reloaded_stamp=record();assert int(reloaded[4])==int(mined[4]) and reloaded_stamp==stamp,'mining did not survive restart';final=close();assert final['enabled']=='1' and final['uploads']=='1',final
 (R/'qa/relief-interactive30.log').write_text('\n'.join(logs)+'\nPASS actualSDL i686 natural cave, headlampT, pause stability, v12 process restart, pointer mining and natural stamp retained, one fixed atlas upload, GL0.\n')
 print('PASS actual SDL i686 relief: natural cave/T/pause/v12 restart/pointer mining/stable source atlas GL0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
