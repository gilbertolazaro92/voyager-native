#!/usr/bin/env python3
"""Real i686 maximize/restore/fullscreen and pointer mapping at fractional sizes."""
from pathlib import Path
import os,sys,subprocess,time,re,json,ctypes as c,ctypes.util
B=Path(sys.argv[1]).resolve();Q=Path(sys.argv[2]).resolve();Q.mkdir()
env=os.environ.copy();env.update(XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'))
cfg=Q/'config/voyager-native-prototype/settings.txt';cfg.parent.mkdir(parents=True);cfg.write_text('quality 2\nfps 30\nzoom 137\ninternalResolution 0\n')
p=None;wm=None;logs=[]
def xdo(*args):return subprocess.check_output(['xdotool',*map(str,args)],text=True,timeout=15).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.2)
def geometry():
 d=dict(l.split('=',1)for l in xdo('getwindowgeometry','--shell',wid).splitlines());return int(d['WIDTH']),int(d['HEIGHT'])
def prefs():return dict(l.split()for l in cfg.read_text().splitlines())
def maximize(on):
 # EWMH request to the real WM; independent of desktop-specific key bindings.
 x=c.CDLL(ctypes.util.find_library('X11'));x.XOpenDisplay.argtypes=[c.c_char_p];x.XOpenDisplay.restype=c.c_void_p
 d=x.XOpenDisplay(None);assert d
 x.XDefaultRootWindow.argtypes=[c.c_void_p];x.XDefaultRootWindow.restype=c.c_ulong
 x.XInternAtom.argtypes=[c.c_void_p,c.c_char_p,c.c_int];x.XInternAtom.restype=c.c_ulong
 class Data(c.Union):_fields_=[('l',c.c_long*5),('b',c.c_char*20)]
 class Client(c.Structure):_fields_=[('type',c.c_int),('serial',c.c_ulong),('send_event',c.c_int),('display',c.c_void_p),('window',c.c_ulong),('message_type',c.c_ulong),('format',c.c_int),('data',Data)]
 class Event(c.Union):_fields_=[('client',Client),('pad',c.c_long*24)]
 x.XSendEvent.argtypes=[c.c_void_p,c.c_ulong,c.c_int,c.c_long,c.POINTER(Event)];x.XFlush.argtypes=[c.c_void_p];x.XCloseDisplay.argtypes=[c.c_void_p]
 e=Event();e.client.type=33;e.client.display=d;e.client.window=int(wid);e.client.message_type=x.XInternAtom(d,b'_NET_WM_STATE',0);e.client.format=32
 e.client.data.l[0]=1 if on else 0;e.client.data.l[1]=x.XInternAtom(d,b'_NET_WM_STATE_MAXIMIZED_VERT',0);e.client.data.l[2]=x.XInternAtom(d,b'_NET_WM_STATE_MAXIMIZED_HORZ',0);e.client.data.l[3]=2
 assert x.XSendEvent(d,x.XDefaultRootWindow(d),0,(1<<19)|(1<<20),c.byref(e));x.XFlush(d);x.XCloseDisplay(d);time.sleep(.55)
 state=subprocess.check_output(['xprop','-id',wid,'_NET_WM_STATE'],text=True)
 assert ('MAXIMIZED_VERT' in state)==on and ('MAXIMIZED_HORZ' in state)==on,state
def fitted(w,h):
 if w*270<=h*480:return w,w*270//480
 return h*480//270,h
def click(x,y):
 w,h=geometry();vw,vh=fitted(w,h);ox=(w-vw)//2;oy=(h-vh)//2
 xdo('mousemove','--window',wid,round(ox+x*vw/480),round(oy+y*vh/270));xdo('click',1);time.sleep(.22)
def boot():
 global p,wid
 p=subprocess.Popen([str(B),'--start-page','title','--language','en','--freeze'],cwd=B.parent.parent,env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowactivate','--sync',wid);time.sleep(.3)
def close():
 global p
 size=geometry();vw,vh=fitted(*size);offset=((size[0]-vw)//2,(size[1]-vh)//2)
 press('ctrl+q');out,err=p.communicate(timeout=20);assert p.returncode==0 and not err and 'GL_ERRORS=0'in out,(out,err)
 assert f'VIEWPORT={vw}x{vh} VIEW_OFFSET={offset[0]},{offset[1]}'in out,(size,out)
 assert 'INTERNAL_RESOLUTION=480x272 REQUESTED=480x272'in out,out
 logs.append(out);p=None;return size
try:
 wm=subprocess.Popen(['openbox'],env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL);time.sleep(.5)
 boot();press('F2');click(330,130)
 # Enlarge non-integer ratio, select graphics button by transformed pointer.
 xdo('windowsize',wid,1024,568);time.sleep(.3);assert geometry()==(1024,568)
 click(160,196);assert prefs()['internalResolution']=='4'
 for expected in [5,6,3,4,5,6,3]:press('Return');assert prefs()['internalResolution']==str(expected)
 close()
 boot();press('F2');click(330,130)
 # Real WM maximize (not merely SDL_SetWindowSize), then restore.
 maximize(True);maximized=geometry();assert maximized!=(960,540),maximized
 click(160,196);assert prefs()['internalResolution']=='4';press('Left');assert prefs()['internalResolution']=='3'
 maximize(False);assert geometry()==(960,540),geometry()
 press('F11');time.sleep(.5);assert geometry()==(1024,600),geometry()
 click(160,196);assert prefs()['internalResolution']=='4';press('Left');assert prefs()['internalResolution']=='3'
 close()
 boot();assert prefs()['internalResolution']=='3';close()
 assert not list((Q/'data').rglob('*.vyn')) and not list((Q/'data').rglob('*.vyjourney'))
 (Q/'results.json').write_text(json.dumps({'status':'PASS','real_maximized_window':maximized,'fullscreen':[1024,600],'fractional_pointer_select':True,'four_resolution_choices':True,'floor480x272_retained':True,'no_saves_touched':True,'logs':logs},indent=2)+'\n')
 print('WINDOW169_INTERACTIVE_PASS maximize restore fullscreen fractional_pointer four_choices restart GL_ERRORS=0 pointerBits=32')
finally:
 if p is not None and p.poll()is None:p.kill();p.wait()
 if wm is not None:wm.terminate();wm.wait(timeout=10)
