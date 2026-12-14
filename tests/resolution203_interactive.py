#!/usr/bin/env python3
"""Real App window: three choices, stable legacy IDs, wrap, pointer and restart."""
from pathlib import Path
import os,sys,subprocess,time,json
B=Path(sys.argv[1]).resolve();Q=Path(sys.argv[2]).resolve();Q.mkdir()
env=os.environ.copy();env.update(XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'))
cfg=Q/'config/voyager-native-prototype/settings.txt';cfg.parent.mkdir(parents=True);cfg.write_text('quality 2\nfps 30\nzoom 137\ninternalResolution 0\n')
p=None;logs=[]
def xdo(*args):return subprocess.check_output(['xdotool',*map(str,args)],text=True,timeout=15).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.22)
def prefs():return dict(l.split() for l in cfg.read_text().splitlines())
def geometry():
 d=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines());return int(d['WIDTH']),int(d['HEIGHT'])
def click(x,y):
 w,h=geometry();vw=w if w*270<=h*480 else h*480//270;vh=w*270//480 if w*270<=h*480 else h;ox=(w-vw)//2;oy=(h-vh)//2
 xdo('mousemove','--window',wid,int(ox+x*vw/480),int(oy+y*vh/270));xdo('click',1);time.sleep(.25)
def boot():
 global p,wid
 p=subprocess.Popen([str(B),'--assets',str(Path(__file__).resolve().parents[1]/'assets'),'--start-page','title','--language','en','--freeze'],cwd=B.parent.parent,env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.45)
def close(expected):
 global p
 press('ctrl+q');out,err=p.communicate(timeout=20);assert p.returncode==0 and not err and 'GL_ERRORS=0' in out,(out,err);assert expected in out,out;logs.append(out);p=None
try:
 boot();assert geometry()==(960,540);press('F2');click(330,130);click(160,196)
 assert prefs()['internalResolution']=='5' and geometry()==(960,540),prefs()
 press('Left');assert prefs()['internalResolution']=='3'
 for i in [5,6,3,5,6,3]:
  press('Return');assert prefs()['internalResolution']==str(i),prefs();assert geometry()==(960,540);assert prefs()['zoom']=='137' and prefs()['quality']=='2'
 # Physical window remains independent of the internal raster setting.
 xdo('windowsize',wid,640,360);time.sleep(.25);assert geometry()==(640,360)
 click(160,196);assert prefs()['internalResolution']=='5'
 xdo('windowsize',wid,960,540);time.sleep(.25);press('Left');assert prefs()['internalResolution']=='3'
 close('INTERNAL_RESOLUTION=480x272 REQUESTED=480x272')
 boot();assert prefs()['internalResolution']=='3';close('INTERNAL_RESOLUTION=480x272 REQUESTED=480x272')
 cfg.write_text('internalResolution 6\nquality 2\nfps 30\nzoom 137\n')
 boot();close('INTERNAL_RESOLUTION=960x540 REQUESTED=960x540')
 cfg.write_text('internalResolution 4\nquality 2\nfps 30\nzoom 137\n')
 boot();press('F2');click(330,130);click(160,196);assert prefs()['internalResolution']=='6';press('Left');assert prefs()['internalResolution']=='5' and prefs()['zoom']=='137' and prefs()['quality']=='2';close('INTERNAL_RESOLUTION=800x450 REQUESTED=800x450')
 boot();close('INTERNAL_RESOLUTION=800x450 REQUESTED=800x450')
 assert not list((Q/'data').rglob('*.vyn')) and not list((Q/'data').rglob('*.vyjourney'))
 (Q/'results.json').write_text(json.dumps({'status':'PASS','sizes':['480x272','800x450','960x540'],'legacy_low_migrated':True,'legacy_high_preserved':True,'unchanged_window':True,'no_save_side_effects':True,'logs':logs},indent=2)+'\n')
 print('RESOLUTION203_INTERACTIVE_PASS three_choices floor480x272 migration wrap mouse keyboard resize restart GL_ERRORS=0')
finally:
 if p is not None and p.poll()is None:p.kill();p.wait()
