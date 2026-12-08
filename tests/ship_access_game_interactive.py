#!/usr/bin/env python3
"""Real SDL/i686: normal C access, mid-phase saves/restarts and failed load preservation."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/access-game-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy')
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.09)
def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.25);press('F9')
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None
 return out
def save():
 press('F5');raw=slot.read_text();lines=raw.splitlines();assert lines[0].endswith((' 8',' 9',' 10',' 11',' 12',' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24')),lines[0]
 return {k:next(l for l in lines if l.startswith(k+' ')) for k in ['ACCESS8','PASSENGER8','EVA4','SHIP7']}
def phase(s):return s['ACCESS8'].split()[1]
def wait_phase(wanted):
 for i in range(14):
  press('Escape');time.sleep(.14);press('Escape');s=save()
  if phase(s)==wanted:return s
 raise AssertionError((wanted,s))
def capture():
 d=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines());x,y,w,h=[int(d[k]) for k in ['X','Y','WIDTH','HEIGHT']]
 ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa/native-access-030.png')
def bad_support():
 raw=slot.read_text();lines=raw.splitlines();i=next(i for i,l in enumerate(lines) if l.startswith('ACCESS8 '));f=lines[i].split();f[3]=str(float(f[3])+1);lines[i]=' '.join(f);body='\n'.join(lines[:-1])+'\n';h=14695981039346656037
 for c in body.encode():h=((h^c)*1099511628211)&((1<<64)-1)
 slot.write_text(body+'CHECKSUM '+str(h)+'\n')
try:
 subprocess.run([str(R/'bin/ship-surface-tests-i686'),'--fixture',str(slot),'surface'],cwd=R,check=True)
 boot();press('Escape','Escape');outside=save();assert phase(outside)=='outside'
 press('c');assert save()==outside # paused action cannot board
 press('Escape','c');xdo('keydown','e','w','d','space');time.sleep(.12);press('Escape');xdo('keyup','e','w','d','space');boarding=save();assert phase(boarding)=='boarding',boarding
 assert slot.read_text().splitlines()[4]=='0','mining escaped the access lock'
 close();boot();assert save()==boarding # help prevents any simulation after restart
 press('Escape','Escape')
 closing=wait_phase('closing');press('F9');assert save()==closing
 ready=wait_phase('ready');press('Escape');time.sleep(3.3);capture();press('Escape');ready=save();press('r');assert save()==ready
 close();boot();assert save()==ready;press('Escape','Escape');ready=save()
 bad_support();bad=slot.read_bytes();press('F9');assert slot.read_bytes()==bad;assert save()==ready
 press('Escape','c');time.sleep(.15);press('Escape');opening=save();assert phase(opening)=='opening',opening
 press('F9');assert save()==opening
 disembark=wait_phase('disembark');close();boot();assert save()==disembark;press('Escape','Escape')
 final=wait_phase('outside');assert float(final['PASSENGER8'].split()[1])==1
 out=close()
 (R/'qa/access-game-interactive27.log').write_text('\n'.join(logs)+'\nPASS normal C; boarding/closing/ready/opening/disembark saves; restart in boarding/ready/disembark; bad support preserves source and active state; exit returns EVA scale1; GL0.\n')
 print('PASS real SDL i686 normal access: five transition/seated saves, three restarts, paused input, invalid load and full exit. GL_ERRORS=0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
