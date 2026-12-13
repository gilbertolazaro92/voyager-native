#!/usr/bin/env python3
import contextlib,importlib.util,io,json,os,subprocess,tempfile,unittest,zipfile
from pathlib import Path
R=Path(__file__).resolve().parents[1];spec=importlib.util.spec_from_file_location('packer',R/'tools/pack_source_snapshot.py');m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
class PackTests(unittest.TestCase):
 def setUp(self):
  self.t=tempfile.TemporaryDirectory();self.addCleanup(self.t.cleanup);self.base=Path(self.t.name);self.root=self.base/'project';self.root.mkdir();self.dest=self.base/'version.zip';(self.root/'package.json').write_text('{"version":"0.128.0"}');(self.root/'cierres').mkdir();(self.root/'cierres/RONDA-128.md').write_text('Closed fake round\n');(self.root/'src').mkdir();(self.root/'src/code.hpp').write_text('CODE\n');self.git('init','-q');self.git('add','.');self.git('-c','user.name=Test','-c','user.email=test@localhost','-c','commit.gpgSign=false','commit','-qm','fake');self.git('-c','tag.gpgSign=false','tag','ronda-128')
 def git(self,*args):return subprocess.check_output(['git',*args],cwd=self.root,text=True).strip()
 def pack(self,original=None):
  with contextlib.redirect_stdout(io.StringIO()):return m.pack(self.root,self.dest,original)
 def test_exact_manifest_bundle_and_reference_with_no_generated_or_credentials(self):
  for name in ('bin/game','node_modules/a','.env','tokens.json'):
   p=self.root/name;p.parent.mkdir(parents=True,exist_ok=True);p.write_text('MUST NOT UPLOAD')
  p=self.root/'reference/old/oracle.tsv';p.parent.mkdir(parents=True);p.write_text('PRESERVE')
  ref=self.base/'original137';ref.mkdir();(ref/'package.json').write_text('{"version":"1.7.37"}');(ref/'source.js').write_text('UNMODIFIED ORIGINAL');(self.root/'reference').mkdir(exist_ok=True);(self.root/'reference/BASE-1750-DELTA-145.json').write_text('{"files":[]}');self.git('add','.');self.git('-c','user.name=Test','-c','user.email=test@localhost','-c','commit.gpgSign=false','commit','-qm','reference');self.git('-c','tag.gpgSign=false','tag','-f','ronda-128')
  head=self.git('rev-parse','HEAD');result=self.pack(ref)
  with zipfile.ZipFile(self.dest) as z:
   files=z.namelist();manifest=json.loads(z.read('voyager-native/MANIFEST-SNAPSHOT.json'));self.assertEqual(head,manifest['head']);self.assertTrue(result['all_member_sha256_verified']);self.assertTrue(result['reference137_complete']);self.assertIn('voyager-native/reference/old/oracle.tsv',files);self.assertIn('voyager-native/VERSION-GIT.bundle',files);self.assertIn('voyager-native/reference/original-1.7.37/source.js',files)
   for key in ('bin/game','node_modules/a','.env','tokens.json'):self.assertNotIn('voyager-native/'+key,files)
  before=self.dest.read_bytes()
  with self.assertRaises(RuntimeError):self.pack(ref)
  self.assertEqual(before,self.dest.read_bytes());self.assertEqual(head,self.git('rev-parse','HEAD'))
 def test_authoritative_identity_not_stale_package(self):
  (self.root/'package.json').write_text('{"version":"0.167.0"}')
  (self.root/'src/build_identity.hpp').write_text('#define VY_PORT_VERSION "0.128.0"\n')
  self.git('add','.');self.git('-c','user.name=Test','-c','user.email=test@localhost','-c','commit.gpgSign=false','commit','-qm','identity');self.git('-c','tag.gpgSign=false','tag','-f','ronda-128')
  self.assertEqual(self.pack()['version'],'0.128.0')
 def test_active_identity_mismatch_rejected(self):
  (self.root/'reference').mkdir();(self.root/'reference/active-version.json').write_text('{"port_source_version":"0.127.0"}')
  self.git('add','.');self.git('-c','user.name=Test','-c','user.email=test@localhost','-c','commit.gpgSign=false','commit','-qm','mismatch');self.git('-c','tag.gpgSign=false','tag','-f','ronda-128')
  with self.assertRaises(RuntimeError):self.pack()
  self.assertFalse(self.dest.exists())
 def test_reject_dirty_closed_sources(self):
  (self.root/'src/code.hpp').write_text('UNCOMMITTED')
  with self.assertRaises(RuntimeError):self.pack()
  self.assertFalse(self.dest.exists())
 def test_symlink_refused_without_following(self):
  (self.root/'link').symlink_to(self.base)
  with self.assertRaises(RuntimeError):self.pack()
  self.assertFalse(self.dest.exists())
 def test_output_inside_project_refused(self):
  self.dest=self.root/'nested.zip'
  with self.assertRaises(RuntimeError):self.pack()
  self.assertFalse(self.dest.exists())
if __name__=='__main__':
 suite=unittest.defaultTestLoader.loadTestsFromTestCase(PackTests);result=unittest.TextTestRunner(stream=__import__('sys').stdout,verbosity=2).run(suite)
 if not result.wasSuccessful():raise SystemExit(1)
 print('SOURCE_SNAPSHOT_TESTS_PASS tests='+str(result.testsRun))
