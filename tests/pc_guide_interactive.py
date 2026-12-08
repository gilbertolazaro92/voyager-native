#!/usr/bin/env python3
"""Actual i686 SDL/X guide modal, pages, mouse coordinates, resize, save isolation."""
import os,pathlib,subprocess,time,shutil,hashlib
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/pc-guide-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),SDL_AUDIODRIVER='dummy',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true');p=None;logs=[]
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn'
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.14)
def geo():return {k:int(v) for k,v in (l.split('=') for l in xdo('getwindowgeometry','--shell',wid).splitlines()) if k in ['X','Y','WIDTH','HEIGHT']}
def click(x,y):
 g=geo();scale=min(g['WIDTH']//480,g['HEIGHT']//270);ox=(g['WIDTH']-480*scale)//2;oy=(g['HEIGHT']-270*scale)//2
 xdo('mousemove','--window',wid,ox+x*scale,oy+y*scale);xdo('click',1);time.sleep(.2)
def image():
 g=geo();return ImageGrab.grab().crop((g['X'],g['Y'],g['X']+g['WIDTH'],g['Y']+g['HEIGHT']))
def digest():
 # Original dimmer is translucent: live FPS behind it may change. Compare opaque panel only.
 im=image();g=geo();scale=min(g['WIDTH']//480,g['HEIGHT']//270);ox=(g['WIDTH']-480*scale)//2;oy=(g['HEIGHT']-270*scale)//2
 return hashlib.sha256(im.crop((ox+39*scale,oy+31*scale,ox+441*scale,oy+239*scale)).tobytes()).hexdigest()
try:
 for lang in ['es','en']:
  p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--show-help','--language',lang],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
  wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.4)
  # Gameplay/debug and quick-save keys are consumed by guide, unlike old help overlay.
  press('F5','F9','r','n','i','c');assert not slot.exists(),'guide leaked save/game input'
  pages=[]
  for i in range(4):
   pages.append(digest());press('Right')
  assert len(set(pages))==4,'guide pages did not change'
  # Same raster on return despite covered gameplay action keys and elapsed wall time.
  assert digest()==pages[0],'reference guide was not deterministic'
  click(130,224);pad=digest();assert pad!=pages[0],'mouse device preview'
  image().save(R/f'qa/native-guide-{lang}-037.png')
  click(60,224);assert digest()!=pad,'mouse previous page'
  click(90,224);assert digest()==pad,'mouse next page'
  # Noninteger window size and letterbox: 1x logical guide, same mouse close target.
  xdo('windowsize',wid,750,490);time.sleep(.4);click(390,224)
  press('Escape','F5');assert slot.exists(),'back did not return to usable game'
  saved=slot.read_bytes();press('F1','F5','F9','space','r');assert slot.read_bytes()==saved,'guide changed paused save'
  press('F1','ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'POINTER_BITS=32' in out and 'GL_ERRORS=0' in out,out;logs.append(out);p=None
  slot.unlink()
 (R/'qa/guide-interactive37.log').write_text('\n'.join(logs)+'\nPASS actual SDLi686 bilingual4pages mouse preview/prev/next/back resize and isolated guide keys.\n')
 print('PC_GUIDE_INTERACTIVE_PASS i686 es/en 4pages mouse resize save_isolation GL0')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
