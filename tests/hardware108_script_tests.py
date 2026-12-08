#!/usr/bin/env python3
"""No real game/SDL/compiler in these script tests. Explicit fake binary."""
from pathlib import Path
import tempfile,shutil,subprocess,os,json,unittest
R=Path(__file__).resolve().parents[1]
class HardwareScript(unittest.TestCase):
 def setUp(self):
  self.tmp=tempfile.TemporaryDirectory(prefix='voyager108-script-');self.addCleanup(self.tmp.cleanup);self.root=Path(self.tmp.name);self.pkg=self.root/'paquete con espacios';self.pkg.mkdir();(self.pkg/'bin').mkdir();(self.pkg/'assets').mkdir();(self.pkg/'demo').mkdir()
  shutil.copy2(R/'probar-hardware.sh',self.pkg/'probar-hardware.sh')
  for name in ['journey','regreso','estacion']:(self.pkg/'demo'/f'{name}.vyjourney').write_text('FAKE LAB NOT REAL SAVE')
  self.binary=self.pkg/'bin/voyager-native-i686';self.binary.write_text('''#!/usr/bin/env python3
import json,os,sys
from pathlib import Path
a=sys.argv[1:]
if a==['--help']:
 print('OLD' if os.environ.get('MOCK_OLD') else 'Voyager108 --hardware-report --probe-seconds');sys.exit(0)
with open(os.environ['MOCK_LOG'],'a')as f:f.write(json.dumps(dict(args=a,env={n:os.environ.get(n)for n in ['HOME','XDG_DATA_HOME','XDG_CONFIG_HOME','XDG_CACHE_HOME','XDG_RUNTIME_DIR','LIBGL_ALWAYS_SOFTWARE','MESA_GL_VERSION_OVERRIDE']}))+'\\n')
assert '--hardware-report'in a and '--probe-seconds'in a
assert not any('--x86_64'in v for v in a)
assert Path(os.environ['XDG_RUNTIME_DIR']).stat().st_mode&0o777==0o700
p=Path(a[a.index('--hardware-report')+1]);assert not p.exists()
if os.environ.get('MOCK_FAIL')and '--planet-type'in a and a[a.index('--planet-type')+1]=='garden':sys.exit(9)
p.write_text('{"mock":true}')
''');self.binary.chmod(0o755)
  self.log=self.root/'calls.jsonl';self.env=os.environ.copy();self.env['MOCK_LOG']=str(self.log);self.env.pop('LIBGL_ALWAYS_SOFTWARE',None);self.env.pop('MESA_GL_VERSION_OVERRIDE',None)
  self.personal=self.root/'personal';self.personal.mkdir();(self.personal/'save').write_text('DO NOT TOUCH');self.env['HOME']=str(self.personal);self.env['XDG_DATA_HOME']=str(self.personal)
 def run_script(self,*args):return subprocess.run(['bash',str(self.pkg/'probar-hardware.sh'),*map(str,args)],env=self.env,text=True,capture_output=True)
 def test_success_isolated_paths_and_no_forced_software(self):
  target=self.root/'informe con espacios';p=self.run_script(target,2);self.assertEqual(p.returncode,0,p.stderr);calls=[json.loads(s)for s in self.log.read_text().splitlines()];self.assertEqual(len(calls),13)
  for c in calls:
   for n in ['HOME','XDG_DATA_HOME','XDG_CONFIG_HOME','XDG_CACHE_HOME','XDG_RUNTIME_DIR']:self.assertTrue(c['env'][n].startswith(str(target)))
   self.assertIsNone(c['env']['LIBGL_ALWAYS_SOFTWARE']);self.assertIsNone(c['env']['MESA_GL_VERSION_OVERRIDE']);self.assertEqual(c['args'][-1],'2')
  self.assertEqual((self.personal/'save').read_text(),'DO NOT TOUCH');self.assertIn('Fallos: 0',(target/'RESULTADOS.txt').read_text())
  for n in ['journey','regreso','estacion']:self.assertEqual((target/f'demo-{n}/journey.vyjourney').read_text(),'FAKE LAB NOT REAL SAVE')
 def test_existing_and_symlink_targets_never_reused(self):
  target=self.root/'existing';target.mkdir();(target/'x').write_text('sentinel');self.assertNotEqual(self.run_script(target).returncode,0);self.assertEqual((target/'x').read_text(),'sentinel');link=self.root/'link';link.symlink_to(target,target_is_directory=True);self.assertNotEqual(self.run_script(link).returncode,0);self.assertFalse(self.log.exists())
 def test_invalid_duration_before_creating_directory(self):
  for v in ['0','1','61','02','2.5','-1','120','9999999999999','nan']:
   target=self.root/('bad'+v);self.assertNotEqual(self.run_script(target,v).returncode,0);self.assertFalse(target.exists())
 def test_old_binary_rejected_before_directory(self):
  self.env['MOCK_OLD']='1';target=self.root/'old';self.assertNotEqual(self.run_script(target).returncode,0);self.assertFalse(target.exists())
 def test_failures_do_not_skip_remaining_cases(self):
  self.env['MOCK_FAIL']='1';target=self.root/'failed';p=self.run_script(target,2);self.assertNotEqual(p.returncode,0);text=(target/'RESULTADOS.txt').read_text();self.assertIn('FALLO superficie-garden-baja codigo=9',text);self.assertIn('OK expedicion-estacion',text);self.assertIn('Fallos: 1',text)
 def test_missing_demo_is_not_run(self):
  (self.pkg/'demo/regreso.vyjourney').unlink();target=self.root/'missing';p=self.run_script(target,2);self.assertEqual(p.returncode,0);self.assertIn('NO_EJECUTADO expedicion-regreso',(target/'RESULTADOS.txt').read_text())
if __name__=='__main__':unittest.main()
