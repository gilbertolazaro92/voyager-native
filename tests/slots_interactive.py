#!/usr/bin/env python3
"""Real SDL i686 manual slots, confirmation defaults, delete and autosave lifecycle."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/slots-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy')
pref=Q/'config/voyager-native-prototype/opening.txt';pref.parent.mkdir(parents=True);pref.write_text('mark done\nlanguage en\nmuted 1\n')
data=Q/'data/voyager-native-dev-0.20';outputs=[];p=None

def xdo(*args):return subprocess.check_output(['xdotool',*map(str,args)],text=True,timeout=8).strip()
def press(*keys):
 for key in keys:xdo('key',key);time.sleep(.18)
def boot():
 global p
 p=subprocess.Popen([str(R/'bin/voyager-native-i686')],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.3)
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=8)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;outputs.append(out);p=None;return out
def slot(i):return data/f'slot{i}.vyn'
try:
 boot();press('Return','Return') # title -> play -> new
 for i in range(1,4):
  press('F5',*(['Down']*(i-1)),'Return');assert slot(i).exists(),i
 original=slot(1).read_bytes();press('F5','Return','Return');assert slot(1).read_bytes()==original # cancel default
 press('Return','Right','Return');assert slot(1).read_bytes()!=original # explicit overwrite
 old=slot(2).read_bytes();press('F9','Down','Delete','Return');assert slot(2).read_bytes()==old # delete cancel default
 press('Delete','Right','Return');assert not slot(2).exists();assert slot(1).exists() and slot(3).exists()
 press('Escape','F10');assert (data/'autosave.vyn').exists()
 auto=(data/'autosave.vyn').read_bytes();press('Return','Return') # fresh expedition, do not touch existing slots
 assert slot(1).exists() and slot(3).exists();press('F9','Down','Down','Down','Return');press('F5','Down','Return');assert slot(2).exists() # load auto then save manual 2
 assert (data/'autosave.vyn').read_bytes()==auto # manual does not overwrite auto
 press('F10');at_menu=(data/'autosave.vyn').read_bytes();out=close();assert (data/'autosave.vyn').read_bytes()==at_menu # no double autosave from title
 assert out.count('MANUAL_SLOT=')==5 and 'ERASED_SLOT=2' in out and out.count('AUTOSAVE_NATIVE=1')==2,out
 boot();press('Return','Down','Return');out=close();assert 'FRONTEND=game' in out and 'AUTOSAVE_NATIVE=1' in out # continue + close
 # Corrupt manual stays visible/deletable without being mistaken for empty.
 slot(3).write_text('VOYAGER-NATIVE-PROTOTYPE 99\n');boot();press('Return','Down','Down','Return','Down','Down','Return');assert slot(3).read_text().endswith('99\n');press('Escape','Delete','Right','Return');assert not slot(3).exists();out=close();assert 'FRONTEND=pending' in out and 'ERASED_SLOT=3' in out and 'AUTOSAVE_NATIVE=1' not in out,out
 (R/'qa/slots-interactive.log').write_text('\n'.join(outputs)+'\nPASS three manual slots, overwrite/delete cancel-default and explicit-confirm, isolated auto, fresh expedition, load auto, continue, corrupt-slot error/delete, title close no autosave.\n')
 print('PASS real SDL i686 slots: 3 manuals, overwrite/delete confirmations, auto load/separation, new/continue/F10/close, corrupt-file recovery. GL errors 0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
