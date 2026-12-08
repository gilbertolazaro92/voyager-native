#!/usr/bin/env python3
"""Real SDL i686 processes: new horizon selector mouse/keys, compact pause/restart/live."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/pocket-interactive46';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
pref=Q/'config/voyager-native-prototype/opening.txt';pref.parent.mkdir(parents=True);pref.write_text('mark done\nlanguage en\nmuted 1\n');cfg=pref.with_name('settings.txt')
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=15).strip()
def key(*ks):
 for k in ks:xdo('key',k);time.sleep(.15)
def boot(*args):
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),*args],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.35)
def close():
 global p
 key('ctrl+q');out=p.communicate(timeout=20)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None
 return out
def fauna():
 lines=slot.read_text().splitlines();assert lines[0].endswith(' 24');i=next(i for i,l in enumerate(lines)if l.startswith('PRAIRIE24 '));j=next(i for i,l in enumerate(lines)if l.startswith('BOOK15 '));return lines[i:j]
def capture(name):
 geo=dict(l.split('=',1)for l in xdo('getwindowgeometry','--shell',wid).splitlines());x,y,w,h=[int(geo[k])for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa'/name)
try:
 boot('--start-page','seed','--planet-seed','4','--planet-type','garden','--planet-extra','192')
 # Mouse sixth row: +192 -> +320. Geometry is scaled to actual configured window.
 geo=dict(l.split('=',1)for l in xdo('getwindowgeometry','--shell',wid).splitlines());w,h=[int(geo[k])for k in ['WIDTH','HEIGHT']];xdo('mousemove','--window',wid,w//2,round(h*134/270));xdo('click','1');time.sleep(.2)
 key('Left');capture('native-pocket-selector-046.png');key('Up','Up','Up','Up','Return') # six->? index5 to1 apply
 values=dict(l.split()for l in cfg.read_text().splitlines());assert values['planetExtra']=='192' and values['planetSeed']=='4' and values['planetType']=='garden',values
 close()
 subprocess.run(['xvfb-run','-a',str(R/'bin/pocket-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,check=True,stdout=subprocess.DEVNULL)
 boot('--game','--start-paused');key('F9','F5');before=fauna();time.sleep(.35);key('F5');assert before==fauna(),'paused compact fauna moved';close()
 boot('--game','--start-paused');key('F9','F5');assert before==fauna(),'restart lost compact state';key('Escape');time.sleep(.5);key('Escape','F5');after=fauna();assert after!=before,'compact life did not advance';capture('native-pocket-interactive-046.png');out=close();assert 'groups=1' in out and 'birds=2' in out
 boot('--game','--start-paused');key('F9','F5');assert after==fauna(),'live save failed restart';close()
 (R/'qa/pocket-interactive46.log').write_text('\n'.join(logs)+'\nPOCKET_INTERACTIVE46_PASS real SDL i6864processes horizon mouse/keyboard/persistence, compact pause/live/restart GL0\n');print('POCKET_INTERACTIVE46_PASS i6864processes selector mouse/keys compact pause/live/restart GL0')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
