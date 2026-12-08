#!/usr/bin/env python3
"""Tests aislados del script: compilador SIMULADO; nunca compila el juego."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]

class Rebuild(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(prefix='voyager-script-test-')
        self.addCleanup(self.tmp.cleanup)
        self.r = Path(self.tmp.name) / 'fuentes con espacios'
        (self.r / 'src').mkdir(parents=True)
        (self.r / 'src/main.cpp').write_text('// FUENTE FALSA: no compilar\n')
        (self.r / 'bin').mkdir()
        for target in ['i686', 'x86_64']:
            (self.r / f'bin/voyager-native-{target}').write_bytes(b'previous')
        for script in ['recompilar.sh', 'recompilar-i686.sh']:
            shutil.copy2(ROOT / script, self.r / script)
        self.mock = Path(self.tmp.name) / 'mocks'
        self.mock.mkdir()
        self.log = Path(self.tmp.name) / 'calls.jsonl'
        mock = '''#!/usr/bin/env python3
import os,sys,json
from pathlib import Path
name=Path(sys.argv[0]).name; args=sys.argv[1:]
with open(os.environ['MOCK_LOG'],'a') as f: f.write(json.dumps([name,args,os.environ.get('PKG_CONFIG_LIBDIR'),os.environ.get('PKG_CONFIG_PATH')])+'\\n')
if name=='dpkg': print(os.environ.get('MOCK_HOST','amd64')); sys.exit(0)
if name=='pkg-config':
    trip=os.environ['PKG_CONFIG_LIBDIR']
    assert os.environ.get('PKG_CONFIG_PATH')==''
    assert os.environ.get('PKG_CONFIG_SYSROOT_DIR')==''
    if os.environ.get('MISSING_LIB') in args and 'x86_64' in trip: sys.exit(1)
    if '--cflags' in args: print('-I/fake/SDL2 -D_REENTRANT')
    if '--libs' in args: print('-lSDL2 -lGL -lz')
    sys.exit(0)
bits=32 if '-m32' in args else 64
is_game=any(x.endswith('/src/main.cpp') for x in args)
if os.environ.get('FAIL_GAME')=='1' and is_game and bits==64: sys.exit(7)
if os.environ.get('FAIL_PROBE')=='1' and not is_game: sys.exit(8)
out=Path(args[args.index('-o')+1]); data=bytearray(64)
data[:6]=bytes([127,69,76,70,1 if bits==32 else 2,1]); data[18]=3 if bits==32 else 62
if os.environ.get('BAD_ELF')=='1': data[18]=40
out.write_bytes(data)
'''
        for name in ['dpkg', 'pkg-config', 'g++', 'i686-linux-gnu-g++', 'x86_64-linux-gnu-g++']:
            p = self.mock / name; p.write_text(mock); p.chmod(0o755)
        self.env = dict(os.environ, PATH=str(self.mock)+':'+os.environ['PATH'],
                        MOCK_LOG=str(self.log), PKG_CONFIG_PATH='/wrong/host',
                        PKG_CONFIG_SYSROOT_DIR='/wrong/root')
        for k in ['CXX_I686','CXX_X86_64','OPT_LEVEL','MISSING_LIB','BAD_ELF','FAIL_GAME','FAIL_PROBE']:
            self.env.pop(k, None)

    def run_script(self, *args, code=0, wrapper=False, **env):
        p = subprocess.run(['bash',str(self.r / ('recompilar-i686.sh' if wrapper else 'recompilar.sh')),*args],
                           env=dict(self.env,**env),text=True,capture_output=True)
        self.assertEqual(p.returncode,code,p.stdout+p.stderr)
        return p

    def calls(self):
        return [json.loads(x) for x in self.log.read_text().splitlines()] if self.log.exists() else []

    def compiles(self): return [x for x in self.calls() if x[0].endswith('g++')]

    def old_intact(self):
        for t in ['i686','x86_64']:
            self.assertEqual((self.r/f'bin/voyager-native-{t}').read_bytes(),b'previous')
        self.assertFalse(list((self.r/'bin').glob('.recompilar.*')))

    def test_help(self):
        self.run_script('--help'); self.assertFalse(self.compiles())

    def test_bad_option(self): self.run_script('--unknown',code=64); self.old_intact()

    def test_bad_opt(self): self.run_script('--plan',OPT_LEVEL='-oops',code=64)

    def test_deps_amd64(self):
        p=self.run_script('--deps'); self.assertIn('--add-architecture i386',p.stdout); self.assertFalse(self.compiles())

    def test_deps_i386(self):
        p=self.run_script('--deps',MOCK_HOST='i386'); self.assertIn('--add-architecture amd64',p.stdout)

    def test_plan_no_compiler_invocation(self):
        p=self.run_script('--plan'); self.assertIn('-m32',p.stdout); self.assertIn('-m64',p.stdout)
        self.assertFalse(self.compiles()); self.old_intact()
        paths={x[2] for x in self.calls() if x[0]=='pkg-config'}
        self.assertEqual(paths,{'/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig','/usr/lib/x86_64-linux-gnu/pkgconfig:/usr/share/pkgconfig'})

    def test_missing_library_no_compilation(self):
        self.run_script(MISSING_LIB='gl',code=2); self.assertFalse(self.compiles()); self.old_intact()

    def test_missing_compiler(self):
        self.run_script(CXX_X86_64='nonexistent-voyager-compiler',code=2); self.assertFalse(self.compiles()); self.old_intact()

    def test_check_no_game(self):
        self.run_script('--check'); self.assertEqual(len(self.compiles()),2)
        self.assertFalse(any(any(a.endswith('/src/main.cpp') for a in c[1]) for c in self.compiles())); self.old_intact()

    def test_failed_probe(self):
        self.run_script('--check',FAIL_PROBE='1',code=2); self.old_intact()

    def test_wrong_elf_rejected(self):
        self.run_script(BAD_ELF='1',code=2); self.old_intact()

    def test_failed_second_game_preserves_both(self):
        self.run_script(FAIL_GAME='1',code=1); self.old_intact()

    def test_dual_build_simulated(self):
        self.run_script(); self.assertEqual(len(self.compiles()),4)
        self.assertEqual((self.r/'bin/voyager-native-i686').read_bytes()[4],1)
        self.assertEqual((self.r/'bin/voyager-native-x86_64').read_bytes()[4],2)
        self.assertFalse(list((self.r/'bin').glob('.recompilar.*')))

    def test_i386_host_dual(self):
        self.run_script('--check',MOCK_HOST='i386'); self.assertEqual(len(self.compiles()),2)
        self.assertTrue(all(x[0]=='g++' for x in self.compiles()))

    def test_cross_compilers(self):
        self.run_script('--check',CXX_I686='i686-linux-gnu-g++',CXX_X86_64='x86_64-linux-gnu-g++')
        self.assertEqual([x[0] for x in self.compiles()],['i686-linux-gnu-g++','x86_64-linux-gnu-g++'])

    def test_one_arch(self):
        self.run_script('--i686'); self.assertEqual(len(self.compiles()),2)
        self.assertEqual((self.r/'bin/voyager-native-x86_64').read_bytes(),b'previous')

    def test_old_wrapper_is_dual(self):
        self.run_script('--check',wrapper=True); self.assertEqual(len(self.compiles()),2)

    def test_launcher_prefers_new64_and_fallback(self):
        shutil.copy2(ROOT/'jugar.sh',self.r/'jugar.sh')
        u=self.mock/'uname'; u.write_text('#!/bin/sh\necho x86_64\n'); u.chmod(0o755)
        for name in ['voyager-native-x86_64','voyager-native']:
            f=self.r/'bin'/name
            f.write_text('#!/bin/sh\necho '+name+'\n'); f.chmod(0o755)
        def launch():
            return subprocess.check_output(['sh',str(self.r/'jugar.sh')],env=self.env,text=True).strip()
        self.assertEqual(launch(),'voyager-native-x86_64')
        (self.r/'bin/voyager-native-x86_64').unlink()
        self.assertEqual(launch(),'voyager-native')

    def test_packager_includes_helpers(self):
        import ast
        text=(ROOT/'tools/package_experimental.py').read_text()
        ast.parse(text)
        self.assertIn("['recompilar.sh', 'recompilar-i686.sh', 'COMPILAR-DEBIAN13.md']",text)
        self.assertNotIn('exec make -B -j1 ARCH=i686 all',text)

if __name__=='__main__': unittest.main(verbosity=2)
