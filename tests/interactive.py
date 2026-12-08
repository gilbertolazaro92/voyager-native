#!/usr/bin/env python3
"""Short real SDL event smoke test. Run under xvfb-run; needs xdotool."""
import os,pathlib,subprocess,struct,time,json,shutil
ROOT=pathlib.Path(__file__).resolve().parents[1]
QA=ROOT/'qa/interactive';shutil.rmtree(QA,ignore_errors=True);QA.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(QA/'config'),XDG_DATA_HOME=str(QA/'data'),MESA_GL_VERSION_OVERRIDE='1.4')
p=subprocess.Popen([str(ROOT/'bin/voyager-native-i686'),'--game'],cwd=ROOT,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
def xdo(*args):return subprocess.check_output(['xdotool',*map(str,args)],text=True,timeout=8).strip()
try:
    wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0]
    xdo('windowfocus','--sync',wid);time.sleep(.3)
    xdo('key','F2','3','F2');time.sleep(.2)
    settings=(QA/'config/voyager-native-prototype/settings.txt').read_text()
    assert 'quality 2' in settings
    raw=(ROOT/'assets/world.bin').read_bytes();seed,cols,rows=struct.unpack_from('<III',raw,4);spawnx,spawny=struct.unpack_from('<dd',raw,16)
    surface=struct.unpack_from('<'+'f'*cols,raw,32+cols*rows)
    px=(spawnx-150)%(cols*16);left=int((px-8)//16);right=int((px+8-1e-5)//16);boots=min(surface[i%cols] for i in range(left,right+1))
    camx=px-240;camy=boots-182;tx=min(range(left,right+1),key=lambda i:surface[i%cols]);ty=int(surface[tx%cols]//16)
    sx=int((tx*16+8-camx)*2);sy=int((ty*16+7-camy)*2)
    xdo('mousemove','--window',wid,sx,sy);xdo('mousedown','1');time.sleep(1.1);xdo('mouseup','1');time.sleep(.1)
    xdo('key','F5');time.sleep(.2)
    slot=QA/'data/voyager-native-dev-0.20/slot1.vyn';saved=slot.read_text().splitlines()
    assert int(saved[4])>=1, saved
    beforex=float(saved[2].split()[0]);xdo('keydown','d');time.sleep(.6);xdo('keyup','d');xdo('key','F9');time.sleep(.15);xdo('key','F5');time.sleep(.15)
    after=slot.read_text().splitlines();assert abs(float(after[2].split()[0])-beforex)<.01
    xdo('key','ctrl+q');output=p.communicate(timeout=8)[0];assert p.returncode==0,output
    assert 'GL_ERRORS=0' in output and 'POINTER_BITS=32' in output
    print(output.strip());print('PASS real SDL events: quality selection, mouse mining, save, movement, reload, clean quit.')
    (ROOT/'qa/interactive.log').write_text(output+'\nPASS real SDL event test\n')
finally:
    if p.poll() is None:p.kill();p.wait()
