#!/usr/bin/env python3
"""Parametrized source-only round audit/pack/close. No network, no automatic remote pruning.

Re-running a completed phase verifies its receipt; it never repeats uploads, repacks
frozen input silently, deletes baseline files, or replays a historical round script.
"""
from pathlib import Path
import argparse
import difflib
import hashlib
import json
import shutil
import subprocess
import time
import sys
import zipfile


def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()


def read(p):
    return json.loads(p.read_text())


def write(p, value):
    p.parent.mkdir(parents=True, exist_ok=True)
    tmp = p.with_name(p.name + '.writing')
    assert not tmp.exists(), tmp
    tmp.write_text(json.dumps(value, indent=2, ensure_ascii=False) + '\n')
    tmp.replace(p)


class Round:
    def __init__(self, root, config):
        self.r = Path(root).resolve()
        self.c = config
        self.n = str(config['round'])
        assert self.n.isdigit() and len(self.n) < 5
        assert config['version'] == '0.' + self.n + '.0'
        self.q = self.r / 'qa'
        self.o = self.r.parent / 'entregas'
        self.name = 'voyager-native-' + config['version'] + '-source'
        self.z = self.o / (self.name + '.zip')
        self.prefix = self.name + '/'
        self.base = read(self.q / ('baseline' + self.n + '.json'))
        self.validation_mode = config.get('validation_mode', 'compiled')
        assert self.validation_mode in {'compiled', 'static-only'}
        if self.validation_mode == 'static-only':
            # Explicit no-build branch: never consult an arbitrary extraction command.
            assert 'extraction_command' not in config
            validator = self.path(config['static_validator'])
            assert validator.suffix == '.py' and validator.parent == self.r / 'tools'


    def path(self, name):
        p = self.r / name
        assert not Path(name).is_absolute() and '..' not in Path(name).parts
        assert p.resolve().is_relative_to(self.r), name
        return p

    def receipt(self, stem):
        return self.q / (stem + self.n + '.json')

    def retained(self):
        changed = {n for n, h in self.base.items() if n.split('/')[0] != 'bin' and
                   (not self.path(n).is_file() or sha(self.path(n)) != h)}
        assert changed == set(self.c['allowed_changes']), sorted(changed)
        if 'allowed_additions' in self.c:
            added = {str(p.relative_to(self.r)) for root in ['src', 'tests', 'tools', 'assets', 'reference']
                     for p in (self.r / root).rglob('*') if p.is_file() and '__pycache__' not in p.parts
                     and str(p.relative_to(self.r)) not in self.base}
            assert added == set(self.c['allowed_additions']), sorted(added)
        previous = read(self.path(self.c['previous_closure']))
        assert previous['status'] == 'CLOSED_SOURCE_PREPARATION_ROUND'
        inventory = self.c.get('protected_inventory')
        if inventory:
            protected = read(self.path(inventory))
            assert protected, 'Empty protected inventory'
            for n, digest in protected.items():
                p = Path(n)
                assert p.is_absolute() and p.resolve().is_relative_to(self.r.parent), n
                assert p.is_file() and not p.is_symlink() and sha(p) == digest, n
            authority = read(self.path(self.c['backup_authority']))
            assert authority['status'] == 'REMOTE4_INDEPENDENT_GET_PASS'
            assert authority['files']['zip']['parents'] == [self.c['drive_parent']]
            assert authority['files']['zip']['trashed'] is False
        else:
            # Historical configurations retain their original checks unchanged.
            for n, info in read(self.q / 'runtime48.json')['executables'].items():
                assert sha(self.path(n)) == info['sha256'], n
            for info in read(self.q / 'playable58-backup.json')['files'].values():
                assert sha(self.o / info['name']) == info['sha256'], info['name']
            assert read(self.q / 'drive-destination.json')['active_parent_id'] == self.c['drive_parent']
        return sorted(changed)

    def qa(self):
        for name, token in self.c['required_logs'].items():
            assert token in self.path(name).read_text(), name
        for name in self.c['empty_logs']:
            assert not self.path(name).read_bytes(), name

    def audit(self):
        changed = self.retained()
        # Historical QA files still retained must match their frozen bytes.
        for n, h in read(self.path(self.c['previous_frozen'])).items():
            if n.startswith('qa/') and self.path(n).exists():
                assert sha(self.path(n)) == h, n
        # Optional lexical extraction proof is DATA in each round's config.
        proof = self.c.get('extraction_equivalence')
        if proof:
            old = self.path(proof['before']).read_text()
            body = old[old.index(proof['marker']):]
            for a, b in proof['replace']:
                body = body.replace(a, b)
            shared = self.path(proof['after']).read_text()
            assert shared[shared.index(proof['marker']):] == body
        patch = []
        for n in changed:
            before = self.q / ('before' + self.n) / n
            assert before.is_file(), n
            patch.extend(difflib.unified_diff(before.read_text().splitlines(True), self.path(n).read_text().splitlines(True), fromfile='before/' + n, tofile='after/' + n))
        self.path('qa/integration' + self.n + '.patch').write_text(''.join(patch))
        write(self.receipt('change-audit'), {'status': 'PASS', 'changed_existing': changed, 'added_paths': self.c.get('allowed_additions', []),
              'existing_CXX_changes': self.c['cxx_audit_summary'],
              self.c.get('preservation_label', 'Appsrc066_native1to29_runtime048_playable058'):
                  self.c.get('preservation_summary', 'SHA256_PASS'),
              'historical_retained_QA': 'PASS', 'reference': 'original1.6.11 unchanged; old corpora not regenerated'})
        print('AUDIT' + self.n + '_PASS=1', flush=True)

    def frozen(self):
        self.retained()
        for n, h in read(self.receipt('frozen')).items():
            assert sha(self.path(n)) == h, n

    def outputs(self):
        return {'zip': self.z, 'sha256': self.o / (self.name + '.sha256'),
                'acta': self.o / (self.name + '.md'),
                'verification': self.o / (self.name + '-verification.json')}

    def packed(self):
        self.frozen()
        info = read(self.receipt('source-package'))
        for key, p in self.outputs().items():
            if key == 'zip':
                assert p.stat().st_size == info['bytes'] and sha(p) == info['sha256']
            else:
                a = read(self.receipt('local-delivery'))[key]
                assert p.stat().st_size == a['bytes'] and sha(p) == a['sha256']
        return info

    def pack(self):
        if self.receipt('source-package').exists():
            assert not self.receipt('closure').exists(), 'Already closed: verify closure; no localZIP expected'
            self.packed()
            print('SOURCE_PACKAGE' + self.n + '_ALREADY_VERIFIED=1')
            return
        assert not self.z.exists() and not self.receipt('closure').exists(), 'Incomplete pack: inspect, do not overwrite'
        self.audit()
        self.qa()
        start = time.monotonic()
        paths = [p for root in ['src', 'tests', 'tools', 'assets', 'reference']
                 for p in (self.r / root).rglob('*') if p.is_file() and '__pycache__' not in p.parts]
        paths += [p for p in self.r.iterdir() if p.is_file() and
                  (p.suffix in {'.md', '.json', '.sh'} or p.name == 'Makefile')]
        names = set(self.c['qa_include'])
        names |= {p.name for p in self.q.glob('*.json') if p.name.startswith(('closure', 'backup', 'pruned'))}
        paths += [self.q / n for n in sorted(names)]
        assert all(p.is_file() and not p.is_symlink() for p in paths)
        write(self.receipt('frozen'), {str(p.relative_to(self.r)): sha(p) for p in paths})
        paths.append(self.receipt('frozen'))
        self.o.mkdir(exist_ok=True)
        with zipfile.ZipFile(self.z, 'x', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
            for p in sorted(set(paths)):
                z.write(p, self.prefix + str(p.relative_to(self.r)))
            assert z.testzip() is None
            members = z.namelist()
        assert self.z.stat().st_size <= 100 * 1024 * 1024, 'Arena upload limit'
        (self.o / (self.name + '.sha256')).write_text(sha(self.z) + '  ' + self.z.name + '\n')
        extracted = self.q / ('extracted' + self.n)
        assert not extracted.exists()
        with zipfile.ZipFile(self.z) as z:
            for n in z.namelist():
                assert n.startswith(self.prefix) and '..' not in Path(n).parts
                assert z.read(n) == self.path(n[len(self.prefix):]).read_bytes(), n
            assert not any(n.startswith(self.prefix + 'bin/') for n in members)
            z.extractall(extracted)
        command = ([sys.executable, '-B', self.c['static_validator']]
                   if self.validation_mode == 'static-only' else self.c['extraction_command'])
        p = subprocess.run(command, cwd=extracted / self.name, capture_output=True, text=True)
        self.path('qa/extraction' + self.n + '.log').write_text(p.stdout)
        self.path('qa/extraction-build' + self.n + '.log').write_text(p.stderr)
        assert p.returncode == 0 and not p.stderr and self.c['extraction_pass'] in p.stdout, (p.stdout[-2000:], p.stderr)
        self.frozen()
        info = {'name': self.z.name, 'bytes': self.z.stat().st_size, 'sha256': sha(self.z),
                'md5': hashlib.md5(self.z.read_bytes()).hexdigest(), 'members': len(members),
                'CRC': 'PASS', 'all_members_identical': 'PASS', 'extracted_focused_build_run': ('NOT_RUN_USER_NO_COMPILE' if self.validation_mode == 'static-only' else 'PASS'), 'executables_included': False}
        if self.validation_mode == 'static-only':
            info.update(validation_mode='static-only', extracted_static_checks='PASS', native_tests='NOT_RUN_USER_NO_COMPILE')
        static = self.validation_mode == 'static-only'
        log_key, prefix_key = ('static_log', 'static_prefix') if static else ('cpu_log', 'cpu_prefix')
        validation = next(s for s in self.path(self.c[log_key]).read_text().splitlines() if s.startswith(self.c[prefix_key]))
        proof = {'version': self.c['version'], 'status': self.c['scope_status'], 'archive': info,
                 ('STATIC_REVIEW' if static else 'CPU'): validation, 'audit': read(self.receipt('change-audit')), 'QA': self.c['qa_summary'],
                 'not_run': self.c['not_run'], 'limits': self.c['limits'], 'progress': self.c['progress'],
                 'Drive_destination': self.c['drive_parent'], 'later_receipts': ['qa/backup' + self.n + '.json', 'qa/closure' + self.n + '.json']}
        write(self.o / (self.name + '-verification.json'), proof)
        note = self.path(self.c['report']).read_text() + '\n## Paquete de respaldo\n\n' + f"`{self.z.name}`; {info['bytes']}bytes; {info['members']}miembros.\n\nSHA256: `{info['sha256']}`\n\nMD5: `{info['md5']}`\n\nZIP/SHA/acta/verificación: cotejo posterior de4GET independientes(size/MD5/parent/nottrashed), sin descarga remota; recibosbackup/closure de la ronda.\n"
        (self.o / (self.name + '.md')).write_text(note)
        write(self.receipt('local-delivery'), {k: {'name': p.name, 'bytes': p.stat().st_size,
              'sha256': sha(p), 'md5': hashlib.md5(p.read_bytes()).hexdigest()} for k, p in self.outputs().items()})
        write(self.receipt('source-package'), info)
        write(self.receipt('package-timing'), {'pack_extraction_seconds': round(time.monotonic() - start, 2)})
        print('SOURCE_PACKAGE' + self.n + '_PASS=1 ' + json.dumps(info), flush=True)

    def backup(self):
        receipt = read(self.receipt('backup'))
        assert receipt['status'] == 'REMOTE4_INDEPENDENT_GET_PASS'
        local = read(self.receipt('local-delivery'))
        assert set(receipt['files']) == set(local)
        for k, a in receipt['files'].items():
            assert all(a[n] == local[k][n] for n in ['name', 'bytes', 'sha256', 'md5']), k
            assert a['id'] and a['independent_get'] == 'PASS' and not a['trashed']
            assert a['parents'] == [self.c['drive_parent']]
        return receipt

    def close(self):
        if self.receipt('closure').exists():
            assert read(self.receipt('closure'))['status'] == 'CLOSED_SOURCE_PREPARATION_ROUND'
            self.retained()
            self.backup()
            assert not self.z.exists()
            print('CLOSED_SOURCE' + self.n + '_ALREADY_VERIFIED=1')
            return
        plan = self.receipt('cleanup-plan')
        if plan.exists():
            # Resume only a preverified cleanup; frozen source and backup are still checked.
            self.frozen()
            local = read(self.receipt('local-delivery'))
            for k, p in self.outputs().items():
                if k == 'zip' and not p.exists():
                    continue
                assert sha(p) == local[k]['sha256'] and p.stat().st_size == local[k]['bytes']
        else:
            self.packed()
        self.qa()
        backup = self.backup()
        paths = {self.path(n) for n in self.c['cleanup_paths']}
        for glob in self.c['cleanup_globs']:
            assert glob.startswith(('qa/', 'tools/')) and self.n in glob
            paths |= set(self.r.glob(glob))
        entries = []
        # Preflight EVERY target before deleting ANY. Never remove baseline files.
        for p in paths:
            assert p.resolve().is_relative_to(self.r) and not p.is_symlink()
            if not p.exists():
                continue
            assert p.relative_to(self.r).parts[0] in {'qa', 'bin'}
            files = list(p.rglob('*')) if p.is_dir() else [p]
            for f in files:
                assert not f.is_symlink(), f
                if f.is_file():
                    n = str(f.relative_to(self.r))
                    assert n not in self.base, n
                    entries.append({'path': n, 'bytes': f.stat().st_size, 'sha256': sha(f)})
        if plan.exists():
            original = {a['path']: a for a in read(plan)['removed']}
            assert all(original.get(a['path']) == a for a in entries)
            entries = list(original.values())
        else:
            write(plan, {'removed': entries, 'reason': 'Own generated artifacts after verified backup4; no baseline/source/save deletion'})
        for p in paths:
            if p.is_dir():
                shutil.rmtree(p)
            elif p.exists():
                p.unlink()
        self.z.unlink(missing_ok=True)
        self.retained()
        write(self.receipt('pruned'), {'removed': entries, 'removed_zip': read(self.receipt('source-package')), 'no_remote_deletion': True})
        write(self.receipt('closure'), {'version': self.c['version'], 'status': 'CLOSED_SOURCE_PREPARATION_ROUND',
              'validation_mode': self.validation_mode,
              'compilation': 'NOT_RUN_USER_NO_COMPILE' if self.validation_mode == 'static-only' else 'See round QA',
              'archive': read(self.receipt('source-package')), 'backup': backup, 'QA': self.c['qa_summary'],
              'not_run': self.c['not_run'], 'limits': self.c['limits'], self.c.get('preservation_label', 'retained_runtime048_and_package058'): self.c.get('preservation_summary', 'SHA256_PASS'),
              'cleanup': 'Own generated artifacts/localZIP only; no remote pruning or source/personal save deletion'})
        print('CLOSED_SOURCE' + self.n + '_PASS=1', flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('config', type=Path)
    parser.add_argument('phase', choices=['audit', 'pack', 'close'])
    args = parser.parse_args()
    job = Round(Path(__file__).resolve().parents[1], read(args.config))
    getattr(job, args.phase)()


if __name__ == '__main__':
    main()
