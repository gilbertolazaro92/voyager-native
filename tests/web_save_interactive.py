#!/usr/bin/env python3
"""Real SDL i686 web JSON review: categorized messages, no conversion or bank/source mutation."""
import os,pathlib,subprocess,time,shutil,hashlib
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];D=R/'qa/web-review';shutil.rmtree(D,ignore_errors=True);D.mkdir(parents=True)
source=R/'qa/exchange-interactive/data';assert source.exists(),'Run exchange_interactive.py first'
shutil.copytree(source,D/'data');outputs=[]
def digests(folder):return {str(p.relative_to(folder)):hashlib.sha256(p.read_bytes()).hexdigest() for p in folder.rglob('*') if p.is_file()}
def xdo(*args):return subprocess.check_output(['xdotool',*map(str,args)],text=True,timeout=8).strip()
def press(*args):
 for k in args:xdo('key',k);time.sleep(.15)
files=['web-save-valid.json','web-save-bad-crc.json','web-save-future.json'];bad=D/'invalid.json';bad.write_text('{"game":"Voyager/save-bank",');paths=[*(R/'reference'/p for p in files),bad];original={str(p):p.read_bytes() for p in paths};before=digests(D/'data')
for lang in ['es','en']:
 env=dict(os.environ,XDG_DATA_HOME=str(D/'data'),XDG_CONFIG_HOME=str(D/'config'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');p=None
 try:
  p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--start-page','import-file','--language',lang,'--freeze'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
  wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.3)
  geo=dict(l.split('=') for l in xdo('getwindowgeometry','--shell',wid).splitlines());x,y,w,h=[int(geo[k]) for k in ['X','Y','WIDTH','HEIGHT']]
  for case,path in zip(['valid','checksum','future','invalid'],paths):
   press('ctrl+a');xdo('type','--clearmodifiers','--delay','1',path);press('Return');time.sleep(.2)
   assert digests(D/'data')==before and all(q.read_bytes()==original[str(q)] for q in paths),'Review mutated data'
   ImageGrab.grab(bbox=(x,y,x+w,y+h)).save(R/f'qa/native-web-review-{case}-{lang}.png')
  press('Escape','ctrl+q');out=p.communicate(timeout=8)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out
  assert out.count('TRANSFER_NOTICE=')==4 and 'IMPORTED_NATIVE=' not in out,out
  for text in (['JSON web valido: 1','CRC32 incorrecto','formato futuro','JSON web invalido'] if lang=='es' else ['Valid web JSON: 1','incorrect CRC32','Future web edition','Invalid or over-limit']):assert text in out,(text,out)
  outputs.append(out)
 finally:
  if p is not None and p.poll() is None:p.kill();p.wait()
(R/'qa/web-review.log').write_text('\n'.join(outputs)+'\nPASS eight ES/EN i686 JSON review screens: valid/CRC/future/invalid messages, no bank/local/auto/source mutation or conversion.\n')
print('PASS real SDL i686 web JSON review ES/EN: valid, CRC32, future and malformed; bank/local/auto/source unchanged, GL errors 0. No playable conversion.')
