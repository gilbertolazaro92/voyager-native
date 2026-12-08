#!/usr/bin/env python3
"""Real SDL mining aim uses inverse world zoom at both limits."""
import os,pathlib,subprocess,time,shutil,struct
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/zoom-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
raw=(R/'assets/world.bin').read_bytes();seed,cols,rows=struct.unpack_from('<III',raw,4);spawnx,spawny=struct.unpack_from('<dd',raw,16);surface=struct.unpack_from('<'+'f'*cols,raw,32+cols*rows)
px=(spawnx-150)%(cols*16);left=int((px-8)//16);right=int((px+8-1e-5)//16);boots=min(surface[i%cols] for i in range(left,right+1));tx=min(range(left,right+1),key=lambda i:surface[i%cols]);ty=int(surface[tx%cols]//16)
outputs=[]
def xdo(*args):return subprocess.check_output(['xdotool',*map(str,args)],text=True,timeout=8).strip()
for z in [75,180]:
 env=dict(os.environ,XDG_CONFIG_HOME=str(Q/str(z)/'config'),XDG_DATA_HOME=str(Q/str(z)/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');p=None
 try:
  p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--zoom',str(z)],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
  wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.4)
  zoom=z/100;camx=px-240/zoom;camy=boots-182/zoom;sx=int((tx*16+8-camx)*zoom*2);sy=int((ty*16+7-camy)*zoom*2)
  xdo('mousemove','--window',wid,sx,sy);xdo('mousedown','1');time.sleep(1.1);xdo('mouseup','1');xdo('key','F5');time.sleep(.2)
  save=Q/str(z)/'data/voyager-native-dev-0.20/slot1.vyn';lines=save.read_text().splitlines();assert int(lines[4])>=1,(z,lines)
  xdo('key','ctrl+q');out=p.communicate(timeout=8)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;outputs.append(out)
 finally:
  if p is not None and p.poll() is None:p.kill();p.wait()
(R/'qa/zoom-interactive.log').write_text('\n'.join(outputs)+'\nPASS inverse mouse targeting mines reachable boot tile at 75 and 180 percent zoom.\n')
print('PASS real SDL i686 inverse mining aim at 75% and 180% zoom; GL errors 0.')
