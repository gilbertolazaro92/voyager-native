#!/usr/bin/env python3
"""Real native i686 UI: select/export, path editing, review/cancel, import bank and save/delete."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/exchange-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');pref=Q/'config/voyager-native-prototype/opening.txt';pref.parent.mkdir(parents=True);pref.write_text('mark done\nlanguage en\nmuted 1\n');data=Q/'data/voyager-native-dev-0.20';bank=data/'imported-bank.vnbank';dest=Q/'copy with spaces.vnbank';p=None

def xdo(*args):return subprocess.check_output(['xdotool',*map(str,args)],text=True,timeout=8).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.14)
def path(text):press('ctrl+a');xdo('type','--clearmodifiers','--delay','1',str(text));time.sleep(.1)
try:
 p=subprocess.Popen([str(R/'bin/voyager-native-i686')],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.3)
 press('Return','Return','F5','Return','F5','Down','Return','F10');manuals=[(data/f'slot{i}.vyn').read_bytes() for i in [1,2]];auto=(data/'autosave.vyn').read_bytes()
 press('Return','Down','Down','Down','Return') # export selector, first local checked
 press('Down','Return',*(['Down']*5),'Return');path(dest);press('Return','Return');assert not dest.exists() # review -> cancel default
 press('Return','Right','Return');assert dest.exists();exported=dest.read_bytes();assert exported.startswith(b'VOYAGER-NATIVE-EXCHANGE 1\n2\n')
 press('Return','Down','Down','Down','Down','Return');path(dest);press('Return','Return');assert not bank.exists() # import cancel default
 press('Return','Right','Return');assert bank.exists();first=bank.read_bytes();assert (data/'autosave.vyn').read_bytes()==auto
 assert [(data/f'slot{i}.vyn').read_bytes() for i in [1,2]]==manuals and dest.read_bytes()==exported
 # Bank has only one free slot; importing a two-record file must not partly import.
 press('Return',*(['Down']*4),'Return');path(dest);press('Return');assert bank.read_bytes()==first
 press('Escape','Return');path(R/'reference/web-save-valid.json');press('Return');assert bank.read_bytes()==first and dest.read_bytes()==exported
 press('Escape','Up','Up','Return','i','Return') # Play index4 -> Load index2; imported row1 -> expedition
 press('F5','Return','Return');assert bank.read_bytes()==first # imported overwrite cancel default
 press('Return','Right','Return');assert bank.read_bytes()!=first;assert [(data/f'slot{i}.vyn').read_bytes() for i in [1,2]]==manuals
 assert (data/'autosave.vyn').read_bytes()==auto # saving imported doesn't touch auto
 press('F10','Return','Down','Down','Return','Down','Delete','Return');beforeDelete=bank.read_bytes();press('Delete','Right','Return');assert bank.read_bytes()!=beforeDelete
 assert dest.read_bytes()==exported and [(data/f'slot{i}.vyn').read_bytes() for i in [1,2]]==manuals
 press('Escape','Escape');press('ctrl+q');out=p.communicate(timeout=8)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out
 assert 'EXPORTED_NATIVE=2' in out and out.count('IMPORTED_NATIVE=2')==1 and out.count('AUTOSAVE_NATIVE=1')==2,out
 (R/'qa/exchange-interactive.log').write_text(out+'\nPASS native exchange UI: select two, paths with spaces, export/import cancel-default and confirmation, full-bank rollback, explicit web rejection, imported save/delete and local/auto/source isolation.\n')
 print('PASS real SDL i686 exchange UI: export/import, paths, review cancellation, full bank, web rejection, imported save/delete, original/local/auto isolation. GL errors 0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
