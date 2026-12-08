#!/usr/bin/env python3
"""Actual SDL i686 book: cabined modal, keyboard and pointer, separate-process unread persistence."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/field-book-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy')
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.12)
def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.25);press('F9')
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None
 return dict(v.split('=') for v in next(l for l in out.splitlines() if l.startswith('BOOK_FINAL ')).split()[1:])
def book():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 23',' 24'));i=next(i for i,l in enumerate(lines) if l.startswith('BOOK15 '));return lines[i:i+3]
def click(x,y):xdo('mousemove','--window',wid,x*2,y*2);xdo('click','1');time.sleep(.15)
def capture(name):
 d=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines());x,y,w,h=[int(d[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa'/name)
try:
 subprocess.check_call([str(R/'bin/field-book-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,stdout=subprocess.DEVNULL)
 before=book();assert before[0]=='BOOK15 1 2 1' and before[2].strip()=='9',before
 boot();press('F5');assert book()==before;press('Escape','k');time.sleep(.2);capture('native-field-book-index-034.png')
 # Modal consumes destructive/global commands rather than falling through.
 saved=slot.read_bytes();press('c','i','F2','r','F5');assert slot.read_bytes()==saved
 press('Return');capture('native-field-book-sheet-034.png');press('Escape','Escape','F5');after=book();assert after[0]=='BOOK15 1 2 0',after
 final=close();assert final['known']=='2' and final['unread']=='0' and final['pages']=='1' and final['logs']=='0',final
 boot();press('F5');assert book()==after;press('Escape');click(240,32);time.sleep(.15)
 # Known wood on page2, unknown page1, then sheet/index close through hitboxes.
 press('Left','Return','Right');click(90,62);press('Escape');click(410,255);press('F5');assert book()==after
 final=close();assert final['pages']=='1' and final['open']=='0' and final['logs']=='0',final
 (R/'qa/field-book-interactive34.log').write_text('\n'.join(logs)+'\nPASS actual SDL i686 book: modal input isolation, keyboard/raton, v15 separate-process unread/read continuation without log replay, GL0.\n')
 print('PASS actual SDL i686 book: keyboard/pointer/modal/save15/unread separate-process restart GL0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
