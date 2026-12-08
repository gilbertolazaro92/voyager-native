#!/usr/bin/env python3
"""Tool regression in disposable FAKE repos; optional labelled smoke of delivered122, not123."""
import contextlib
import hashlib
import importlib.util
import io
import json
import os
from pathlib import Path
import subprocess
import sys
import tarfile
import tempfile
import unittest
import zipfile

R = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('round_close', R / 'tools/round_close.py')
m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)


class ClosingTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(prefix='round-close-test-')
        self.addCleanup(self.tmp.cleanup)
        self.base = Path(self.tmp.name)
        self.root = self.base / 'proyecto con espacios'; self.root.mkdir()
        (self.root / 'src').mkdir(); (self.root / 'src/base.hpp').write_text('OLD CODE\n')
        (self.root / 'qa').mkdir(); (self.root / 'qa/old.log').write_text('OLD EVIDENCE\n')
        self.old = m.inventory(self.root)
        (self.root / 'tools').mkdir(); (self.root / 'tools/new.py').write_text('NEW CODE\n')
        (self.root / 'rounds').mkdir(); self.planpath = self.root / 'rounds/000001.json'
        self.plan = dict(id='test-1', tag='ronda-test-1', closure='cierres/uno.md', bootstrap_git=True,
                         changes=['tools/new.py', 'rounds/000001.json'], changed='New isolated tool, no game changes.',
                         not_tested='Real game/hardware; tests use fake commands.', risks='Fake tree only.',
                         next='Next test.', tests={g: [self.case(g)] for g in m.GROUPS})
        self.write()

    def case(self, name):
        return dict(name=name, argv=['{python}', '-c', 'print("PASS_' + name + '")'], expect='PASS_' + name)

    def write(self):
        self.planpath.write_text(json.dumps(self.plan))

    def close(self, level='enfocada'):
        with contextlib.redirect_stdout(io.StringIO()):
            return m.execute(self.root, self.planpath, level, self.base / 'scratch')

    def refused(self, level='enfocada'):
        with self.assertRaises((m.Refuse, FileExistsError)):
            self.close(level)

    def preserved(self):
        for n, h in self.old.items(): self.assertEqual(m.digest(self.root / n), h)

    def test_focused_commit_tag_hashes_max15_no_remote_no_zip(self):
        p = self.close(); text = p.read_text(); self.assertLessEqual(len(text.splitlines()), 15)
        self.assertIn('No probado:', text); self.assertIn('normal, i686, sanitizadores, sdl_gl', text)
        head = m.git(self.root, 'rev-parse', 'HEAD').stdout
        self.assertEqual(head, m.git(self.root, 'rev-parse', 'refs/tags/ronda-test-1').stdout)
        self.assertIn(m.digest(self.root / 'tools/new.py'), m.git(self.root, 'log', '-1', '--format=%B').stdout)
        self.assertEqual('', m.git(self.root, 'diff', '--cached', '--name-only').stdout)
        self.assertFalse(list(self.base.rglob('*.zip'))); self.preserved()
        # HistoricalQA intentionally remains untracked; actual files are intact.
        self.assertNotIn('qa/old.log', m.git(self.root, 'ls-files').stdout)
        self.assertIn('src/base.hpp', m.git(self.root, 'ls-files').stdout)
        # Second run never overwrites, never creates another commit/tag.
        self.refused(); self.assertEqual(head, m.git(self.root, 'rev-parse', 'HEAD').stdout)
        self.assertEqual(text, p.read_text())

    def test_explicit_new_nested_reference_is_committed_without_history_import(self):
        p = self.root / 'reference/new-oracle/bodies.tsv'
        p.parent.mkdir(parents=True); p.write_text('NEW ORIGINAL REFERENCE\n')
        old = self.root / 'reference/old-oracle/bodies.tsv'
        old.parent.mkdir(parents=True); old.write_text('KEEP OLD UNTRACKED\n')
        self.plan['changes'].append('reference/new-oracle/bodies.tsv'); self.write()
        self.close()
        tracked = m.git(self.root, 'ls-files').stdout.splitlines()
        self.assertIn('reference/new-oracle/bodies.tsv', tracked)
        self.assertNotIn('reference/old-oracle/bodies.tsv', tracked)
        self.assertEqual('KEEP OLD UNTRACKED\n', old.read_text()); self.preserved()

    def test_noop_tracked_nested_reference_still_rejected(self):
        p = self.root / 'reference/new-oracle/bodies.tsv'
        p.parent.mkdir(parents=True); p.write_text('NEW ORIGINAL REFERENCE\n')
        self.plan['changes'].append('reference/new-oracle/bodies.tsv'); self.write()
        self.close()
        p2 = self.root / 'rounds/000002.json'
        plan = dict(self.plan, id='test-2', tag='ronda-test-2', closure='cierres/dos.md',
                    changes=['rounds/000002.json', 'reference/new-oracle/bodies.tsv'])
        p2.write_text(json.dumps(plan))
        with self.assertRaises(m.Refuse), contextlib.redirect_stdout(io.StringIO()):
            m.execute(self.root, p2, 'enfocada', self.base / 'scratch')
        self.assertFalse((self.root / 'cierres/dos.md').exists()); self.preserved()

    def test_shared_owner_auto_escalates_all_groups(self):
        (self.root / 'src/strata.hpp').write_text('NEW SHARED\n')
        self.plan['changes'].append('src/strata.hpp'); self.write()
        text = self.close().read_text(); self.assertIn('enfocada → completa (dueño compartido)', text)
        self.assertIn('normal, i686, sanitizadores, sdl_gl.', text); self.preserved()

    def test_missing_required_matrix_blocks_before_git(self):
        self.plan['shared_owners'] = True; del self.plan['tests']['i686']; self.write()
        self.refused(); self.assertFalse((self.root / '.git').exists())
        self.assertFalse((self.root / self.plan['closure']).exists())

    def test_explicit_hito_requires_full_and_optional_new_zip(self):
        archive = self.base / 'fuentes.zip'; self.plan['milestone_archive'] = str(archive); self.write()
        self.close('hito'); self.assertTrue(archive.is_file())
        with zipfile.ZipFile(archive) as z:
            self.assertIsNone(z.testzip()); self.assertFalse(any('/.git/' in n for n in z.namelist()))
        self.preserved()

    def test_archive_disabled_outside_hito(self):
        archive = self.base / 'no.zip'; self.plan['milestone_archive'] = str(archive); self.write()
        self.close('completa'); self.assertFalse(archive.exists()); self.preserved()

    def test_failure_and_absent_success_marker_do_not_close(self):
        for fail in ('import sys; print("PASS_enfocadas"); sys.exit(9)', 'print("not the marker")'):
            self.plan['tests']['enfocadas'][0]['argv'] = ['{python}', '-c', fail]; self.write()
            self.refused(); self.assertFalse((self.root / self.plan['closure']).exists())
            self.assertEqual('', m.git(self.root, 'tag', '--list').stdout)
        self.preserved()

    def test_nonempty_stderr_rejected_without_explicit_permission(self):
        self.plan['tests']['enfocadas'][0]['argv'] = ['{python}', '-c', 'import sys; print("PASS_enfocadas"); print("error",file=sys.stderr)']
        self.write(); self.refused(); self.preserved()

    def test_timeout_no_commit(self):
        self.plan['tests']['enfocadas'][0].update(argv=['{python}', '-c', 'import time; time.sleep(3)'], timeout=.03)
        self.write(); self.refused(); self.assertFalse((self.root / self.plan['closure']).exists()); self.preserved()

    def test_test_mutation_detected_not_undone_or_published(self):
        code = 'from pathlib import Path; Path("src/base.hpp").write_text("MUTATED"); print("PASS_enfocadas")'
        self.plan['tests']['enfocadas'][0]['argv'] = ['{python}', '-c', code]; self.write()
        self.refused(); self.assertFalse((self.root / self.plan['closure']).exists())
        self.assertEqual('MUTATED', (self.root / 'src/base.hpp').read_text())
        self.assertEqual('', m.git(self.root, 'tag', '--list').stdout)

    def test_path_traversal_absolute_symlink_and_multiline_rejected(self):
        original = dict(self.plan)
        for bad in ('../outside.md', '/tmp/outside.md'):
            self.plan['closure'] = bad; self.write(); self.refused()
        self.plan = original; (self.root / 'link').symlink_to(self.base, target_is_directory=True)
        self.plan['closure'] = 'link/out.md'; self.write(); self.refused()
        self.plan['closure'] = 'cierres/uno.md'; self.plan['next'] = 'line1\nline2'; self.write(); self.refused()
        self.preserved()

    def test_protected_manifest_blocks_tamper(self):
        (self.root / 'qa/frozen.json').write_text(json.dumps(self.old))
        self.plan['protect_manifests'] = ['qa/frozen.json']; self.write()
        (self.root / 'src/base.hpp').write_text('wrong')
        self.refused(); self.assertFalse((self.root / '.git').exists())

    def test_existing_closure_and_tag_never_overwritten(self):
        p = self.root / self.plan['closure']; p.parent.mkdir(); p.write_text('KEEP')
        self.refused(); self.assertEqual('KEEP', p.read_text()); self.assertFalse((self.root / '.git').exists())

    def test_refuse_deletion_and_unplanned_tracked_or_new_source(self):
        self.close()
        # New round with an unplanned deletion after a legitimate completed baseline.
        p2 = self.root / 'rounds/000002.json'; new = dict(self.plan, id='test-2', tag='ronda-test-2', closure='cierres/dos.md', changes=['rounds/000002.json'])
        p2.write_text(json.dumps(new)); (self.root / 'src/base.hpp').unlink()
        with self.assertRaises(m.Refuse), contextlib.redirect_stdout(io.StringIO()):
            m.execute(self.root, p2, 'enfocada', self.base / 'scratch')
        self.assertFalse((self.root / 'cierres/dos.md').exists())
        # Do not restore/undo on behalf of caller. A new unplanned source also blocks.
        self.assertFalse((self.root / 'src/base.hpp').exists())

    def test_staged_work_not_committed(self):
        self.close(); head = m.git(self.root, 'rev-parse', 'HEAD').stdout
        (self.root / 'src/base.hpp').write_text('STAGED BY SOMEONE ELSE')
        m.git(self.root, 'add', '--', 'src/base.hpp')
        p2 = self.root / 'rounds/000002.json'; p2.write_text(json.dumps(dict(self.plan, id='test-2', tag='ronda-test-2', closure='cierres/dos.md', changes=['rounds/000002.json'])))
        with self.assertRaises(m.Refuse), contextlib.redirect_stdout(io.StringIO()):
            m.execute(self.root, p2, 'enfocada', self.base / 'scratch')
        self.assertEqual(head, m.git(self.root, 'rev-parse', 'HEAD').stdout)
        self.assertIn('src/base.hpp', m.git(self.root, 'diff', '--cached', '--name-only').stdout)

    def test_no_bootstrap_without_explicit_plan_permission(self):
        self.plan['bootstrap_git'] = False; self.write(); self.refused()
        self.assertFalse((self.root / '.git').exists()); self.preserved()

    def test_app_save_economy_and_explicit_shared_require_matrix(self):
        for name in ['src/main.cpp', 'src/save_repository.hpp', 'src/economy.hpp']:
            p = self.root / name; p.write_text('NEW SHARED\n')
            plan = dict(self.plan, changes=self.plan['changes'] + [name])
            plan['tests'] = {'enfocadas': [self.case('focused')], 'humo': [self.case('smoke')]}
            with self.assertRaises(m.Refuse):
                m.validate(self.root, plan, 'rounds/000001.json', 'enfocada')
        self.preserved()

    def test_existing_bytecode_is_not_a_source_change_or_git_import(self):
        p = self.root / 'tools/__pycache__/old.cpython-313.pyc'; p.parent.mkdir(); p.write_bytes(b'KEEP CACHE')
        self.close(); self.assertEqual(b'KEEP CACHE', p.read_bytes())
        self.assertNotIn('__pycache__', m.git(self.root, 'ls-files').stdout)
        self.preserved()

    def test_unplanned_new_source_and_existing_tag_block(self):
        self.close(); head = m.git(self.root, 'rev-parse', 'HEAD').stdout
        (self.root / 'src/unplanned.hpp').write_text('NOT IN PLAN')
        p2 = self.root / 'rounds/000002.json'
        new = dict(self.plan, id='test-2', tag='ronda-test-2', closure='cierres/dos.md', changes=['rounds/000002.json'])
        p2.write_text(json.dumps(new))
        with self.assertRaises(m.Refuse), contextlib.redirect_stdout(io.StringIO()):
            m.execute(self.root, p2, 'enfocada', self.base / 'scratch')
        self.assertEqual(head, m.git(self.root, 'rev-parse', 'HEAD').stdout)
        new['changes'].append('src/unplanned.hpp'); new['tag'] = 'ronda-test-1'; p2.write_text(json.dumps(new))
        with self.assertRaises(m.Refuse), contextlib.redirect_stdout(io.StringIO()):
            m.execute(self.root, p2, 'enfocada', self.base / 'scratch')
        self.assertEqual(head, m.git(self.root, 'rev-parse', 'HEAD').stdout)

    def test_hidden_secret_not_imported_and_existing_zip_not_overwritten(self):
        (self.root / '.env').write_text('FAKE_SECRET_FOR_TEST_ONLY')
        archive = self.base / 'fuentes.zip'; archive.write_bytes(b'KEEP ZIP')
        self.plan['milestone_archive'] = str(archive); self.write()
        self.refused('hito'); self.assertEqual(b'KEEP ZIP', archive.read_bytes())
        self.assertNotIn('.env', m.git(self.root, 'ls-files').stdout)
        self.preserved()


def game_smoke(scratch):
    """Read-only inputs: delivered122binary and EXACT prior successful real-X11 harness."""
    zpath = R.parent / 'entregas/voyager-native-0.122.0-linux-x86.zip'
    methods = R / 'qa/playable122-dual/build-methods.tar.xz'
    if m.digest(zpath) != 'f3fa28f1c1481c53a7648daada0323a9779e40bf6056d66f64bd56a58d57a456':
        raise RuntimeError('No sustituir el jugable122 verificado por otro')
    if m.digest(methods) != '8c60adc52e362cb599e4afd5d0f05e49bee9ce900122179d49e0357dcb45f6d1':
        raise RuntimeError('Arnés histórico distinto; no relajar comparación')
    stage = scratch / 'smoke122'; stage.mkdir()
    prefix = 'voyager-native-0.122.0-linux-x86/'
    with zipfile.ZipFile(zpath) as z:
        for n in z.namelist():
            if n.startswith(prefix + 'assets/') or n == prefix + 'bin/voyager-native-x86_64':
                target = m.local(stage, n[len(prefix):]); target.parent.mkdir(parents=True, exist_ok=True)
                with target.open('xb') as f: f.write(z.read(n))
    binary = stage / 'bin/voyager-native-x86_64'; binary.chmod(0o755)
    harness = scratch / 'normal-menu-test122.py'
    with tarfile.open(methods) as t:
        with harness.open('xb') as f: f.write(t.extractfile('normal-menu-test.py').read())
    env = os.environ.copy(); env.update(SDL_VIDEODRIVER='x11', SDL_AUDIODRIVER='dummy',
        LIBGL_ALWAYS_SOFTWARE='1', MESA_GL_VERSION_OVERRIDE='1.4', MESA_SHADER_CACHE_DISABLE='true',
        SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1', PYTHONDONTWRITEBYTECODE='1')
    runtime = scratch / 'xdg-runtime'; runtime.mkdir(mode=0o700); env['XDG_RUNTIME_DIR'] = str(runtime)
    p = subprocess.run(['xvfb-run', '-a', sys.executable, str(harness), str(binary), str(scratch / 'normal-menu122')],
                       cwd=stage, env=env, capture_output=True, text=True, timeout=180)
    print(p.stdout, end='')
    if p.returncode or p.stderr or 'RELEASE122_NORMAL_NEW_CONTINUE_LOAD_PASS=1' not in p.stdout:
        raise RuntimeError('Humo real122 falló: ' + p.stderr)
    print('ROUND_CLOSE_GAME_SMOKE122_PASS (binario entregado122, no fuentes123; Xvfb/Mesa/audio dummy)')


if __name__ == '__main__':
    if len(sys.argv) == 3 and sys.argv[1] == '--game-smoke':
        game_smoke(Path(sys.argv[2]).resolve())
    else:
        suite = unittest.defaultTestLoader.loadTestsFromTestCase(ClosingTests)
        result = unittest.TextTestRunner(stream=sys.stdout, verbosity=2).run(suite)
        if not result.wasSuccessful(): sys.exit(1)
        print('ROUND_CLOSE_TOOL_TESTS_PASS tests=' + str(result.testsRun))
