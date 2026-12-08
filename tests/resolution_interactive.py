#!/usr/bin/env python3
"""i686 SDL: true internal resolution, unchanged window, persistence and letterboxed input."""
from pathlib import Path
import os,subprocess,time,shutil
R=Path(__file__).resolve().parents[1];Q=R/'qa/resolution-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy')
cfg=Q/'config/voyager-native-prototype/settings.txt';cfg.parent.mkdir(parents=True);cfg.write_text('quality 2\nfps 30\nzoom 137\nresolution 6\n')
wm=None
if "window id #" not in subprocess.check_output(["xprop","-root","_NET_SUPPORTING_WM_CHECK"],text=True):
 wm=subprocess.Popen(["openbox"],env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL);time.sleep(.35)
res=[(240,135),(320,180),(400,225),(480,270),(640,360),(800,450),(960,540)];p=None;logs=[]
def xdo(*args):return subprocess.check_output(['xdotool',*map(str,args)],text=True,timeout=10).strip()
def press(*keys):
 for key in keys:xdo('key',key);time.sleep(.16)
def prefs():return dict(line.split() for line in cfg.read_text().splitlines())
def geometry():
 d=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines());return int(d['WIDTH']),int(d['HEIGHT'])
def click(x,y):
 w,h=geometry();scale=min(w//480,h//270);ox=(w-480*scale)//2;oy=(h-270*scale)//2
 xdo('mousemove','--window',wid,ox+x*scale,oy+y*scale);xdo('click','1');time.sleep(.18)
def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--start-page','title','--language','en','--freeze'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.3)
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=10)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out,out;logs.append(out);p=None;return out
try:
 boot();assert geometry()==(960,540);press('F2');click(330,130);click(160,196)
 assert prefs()['internalResolution']=='4' and geometry()==(960,540)
 press('Left');assert prefs()['internalResolution']=='3'
 for i in [4,5,6,0,1,2,3]:
  press('Return');assert geometry()==(960,540),(i,geometry());assert prefs()['internalResolution']==str(i)
  assert prefs()['zoom']=='137' and prefs()['quality']=='2'
 # Window can still be resized independently. Input uses output letterboxing, not internal texels.
 xdo('windowsize',wid,640,360);time.sleep(.2);assert geometry()==(640,360)
 click(100,167);press('Home');assert prefs()['zoom']=='75';press('Tab')
 press('F11');time.sleep(.7);assert geometry()==(1024,600),geometry()
 press('Right');assert prefs()['internalResolution']=='4';assert geometry()==(1024,600)
 press('F11');time.sleep(.7);assert geometry()==(640,360),geometry()
 press('Right','Right');assert prefs()['internalResolution']=='6'
 out=close();assert 'INTERNAL_RESOLUTION=640x360 REQUESTED=960x540' in out,out
 boot();assert geometry()==(960,540) and prefs()['zoom']=='75'
 out=close();assert 'INTERNAL_RESOLUTION=960x540 REQUESTED=960x540' in out,out
 assert not list((Q/'data').rglob('*.vyn'))
 (R/'qa/resolution-interactive27.log').write_text('\n'.join(logs)+'\nPASS seven internal sizes, ignore old window index, unchanged window, click/keyboard/wrap, zoom independence, letterboxed input, fullscreen/restore and effective drawable cap; no save side effects.\n')
 print('PASS internal resolution SDL i686: seven choices; window unchanged; pointer/zoom/fullscreen/persistence/cap; no saves.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
 if wm is not None:wm.terminate();wm.wait(timeout=5)
