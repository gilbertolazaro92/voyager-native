"""Closed-loop tests for the common packaging/cleanup tool, using only an owned fake tree."""
from pathlib import Path
import hashlib
import json
import runpy
import shutil
import sys
import tempfile

module = runpy.run_path(str(Path(__file__).resolve().parents[1] / 'tools/source_round.py'), run_name='library')
Round, sha = module['Round'], module['sha']
checks = 0


def ck(b):
    global checks
    checks += 1
    assert b


def bad(fn):
    global checks
    try:
        fn()
    except (AssertionError, FileNotFoundError):
        checks += 1
        return
    raise AssertionError('unsafe request unexpectedly accepted')


def put(p, obj):
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(json.dumps(obj))


# All scratch is under qa; never use the real project's config or delivery files.
root = Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory(prefix='source-round72-selftest-', dir=root / 'qa') as tmp:
    r = Path(tmp) / 'fake'
    q, o = r / 'qa', Path(tmp) / 'entregas'
    for p in [q, o] + [r / d for d in ['src', 'tools', 'tests', 'assets', 'reference', 'bin']]:
        p.mkdir(parents=True, exist_ok=True)
    (r / 'src/base.hpp').write_text('protected original source\n')
    (r / 'bin/protected-runtime').write_text('retained binary')
    (o / 'protected-playable.zip').write_text('retained playable')
    (r / 'README.md').write_text('round test report\n')
    put(q / 'baseline72.json', {str(p.relative_to(r)): sha(p) for p in r.rglob('*') if p.is_file()})
    put(q / 'closure71.json', {'status': 'CLOSED_SOURCE_PREPARATION_ROUND'})
    put(q / 'frozen71.json', {})
    put(q / 'runtime48.json', {'executables': {'bin/protected-runtime': {'sha256': sha(r / 'bin/protected-runtime')}}})
    put(q / 'playable58-backup.json', {'files': {'zip': {'name': 'protected-playable.zip', 'sha256': sha(o / 'protected-playable.zip')}}})
    put(q / 'drive-destination.json', {'active_parent_id': 'test-parent-not-sent-anywhere'})
    (q / 'focused72.log').write_text('CPU_TEST_PASS\nFOCUSED_72_PASS=1\n')
    (q / 'build72.log').write_text('')
    c = {'round': '72', 'version': '0.72.0', 'previous_closure': 'qa/closure71.json', 'previous_frozen': 'qa/frozen71.json', 'allowed_changes': [], 'drive_parent': 'test-parent-not-sent-anywhere', 'required_logs': {'qa/focused72.log': 'FOCUSED_72_PASS=1'}, 'empty_logs': ['qa/build72.log'], 'qa_include': ['baseline72.json', 'focused72.log', 'build72.log', 'runtime48.json', 'playable58-backup.json', 'drive-destination.json', 'change-audit72.json'], 'extraction_command': [sys.executable, '-c', 'print("FOCUSED_72_PASS=1")'], 'extraction_pass': 'FOCUSED_72_PASS=1', 'report': 'README.md', 'cpu_log': 'qa/focused72.log', 'cpu_prefix': 'CPU_TEST_PASS', 'scope_status': 'TEST', 'qa_summary': 'TEST', 'not_run': 'ALL GAMEPLAY', 'limits': 'Owned fake project only', 'progress': 'NOT APPLICABLE', 'cleanup_paths': ['qa/extracted72', 'qa/generated72', 'bin/generated72'], 'cleanup_globs': [], 'cxx_audit_summary': 'no change'}
    job = Round(r, c)
    job.audit()
    ck(json.loads((q / 'change-audit72.json').read_text())['Appsrc066_native1to29_runtime048_playable058'] == 'SHA256_PASS')
    c.update(preservation_label='retained_assets_and_binaries', preservation_summary='App intentionally changed; retained artifacts SHA256_PASS')
    job.audit()
    audited = json.loads((q / 'change-audit72.json').read_text())
    ck('Appsrc066_native1to29_runtime048_playable058' not in audited)
    ck(audited['retained_assets_and_binaries'] == c['preservation_summary'])
    #116 Current workspace may intentionally offload historical058. New configs
    # use an explicit current protected inventory and previous verified backup.
    put(q / 'protected-current72.json', {str(r / 'bin/protected-runtime'): sha(r / 'bin/protected-runtime'), str(o / 'protected-playable.zip'): sha(o / 'protected-playable.zip')})
    put(q / 'backup-current71.json', {'status': 'REMOTE4_INDEPENDENT_GET_PASS', 'files': {'zip': {'parents': [c['drive_parent']], 'trashed': False}}})
    c.update(protected_inventory='qa/protected-current72.json', backup_authority='qa/backup-current71.json')
    ck(job.retained() == [])
    (o / 'protected-playable.zip').write_text('corrupt current protected file')
    bad(job.retained)
    (o / 'protected-playable.zip').write_text('retained playable')
    put(q / 'backup-current71.json', {'status': 'REMOTE4_INDEPENDENT_GET_PASS', 'files': {'zip': {'parents': ['wrong-parent'], 'trashed': False}}})
    bad(job.retained)
    put(q / 'protected-current72.json', {})
    bad(job.retained)
    put(q / 'protected-current72.json', {'relative-path': 'bad'})
    bad(job.retained)
    del c['protected_inventory']; del c['backup_authority']
    # Old configurations still use their original runtime048/playable058 policy.
    bad(lambda: job.path('../protected'))
    bad(lambda: job.path('/tmp/unsafe'))
    (q / 'generated72').mkdir()
    (q / 'generated72/own').write_text('own scratch')
    (r / 'bin/generated72').write_text('own binary')
    job.pack()
    ck(job.z.exists())
    digest = sha(job.z)
    job.pack()
    ck(sha(job.z) == digest)
    # No verified backup => no pruning or ZIP deletion.
    bad(job.close)
    ck(job.z.exists() and (r / 'bin/generated72').exists())
    (r / 'src/base.hpp').write_text('unallowed mutation')
    bad(job.packed)
    (r / 'src/base.hpp').write_text('protected original source\n')
    delivery = json.loads((q / 'local-delivery72.json').read_text())
    backup = {'status': 'REMOTE4_INDEPENDENT_GET_PASS', 'files': {k: {**v, 'id': 'fake-' + k, 'independent_get': 'PASS', 'parents': [c['drive_parent']], 'trashed': False} for k, v in delivery.items()}}
    backup['files']['zip']['md5'] = 'wrong'
    put(q / 'backup72.json', backup)
    bad(job.close)
    ck(job.z.exists())
    backup['files']['zip']['md5'] = delivery['zip']['md5']
    put(q / 'backup72.json', backup)
    # Preflight the entire deletion list before deleting anything.
    c['cleanup_paths'].append('bin/protected-runtime')
    bad(job.close)
    ck((r / 'bin/generated72').exists() and job.z.exists())
    c['cleanup_paths'].remove('bin/protected-runtime')
    c['cleanup_paths'].append('qa/symlink72')
    (q / 'symlink72').symlink_to(r / 'src/base.hpp')
    bad(job.close)
    ck(job.z.exists())
    (q / 'symlink72').unlink()
    c['cleanup_paths'].remove('qa/symlink72')
    # Simulated interruption after verified cleanup-plan + ZIP deletion.
    entries = []
    for name in c['cleanup_paths']:
        p = r / name
        for f in (list(p.rglob('*')) if p.is_dir() else [p]):
            if f.is_file():
                entries.append({'path': str(f.relative_to(r)), 'bytes': f.stat().st_size, 'sha256': sha(f)})
    put(q / 'cleanup-plan72.json', {'removed': entries})
    job.z.unlink()
    shutil.rmtree(q / 'extracted72')
    job.close()
    ck(not job.z.exists() and not (r / 'bin/generated72').exists())
    ck(json.loads((q / 'closure72.json').read_text())['status'] == 'CLOSED_SOURCE_PREPARATION_ROUND')
    job.close()
    ck((r / 'src/base.hpp').read_text() == 'protected original source\n' and (r / 'bin/protected-runtime').exists())
    ck((o / 'protected-playable.zip').exists() and (o / (job.name + '.md')).exists())
print('SOURCE_ROUND_TOOL72_PASS checks=' + str(checks) + ' PACK_CLOSE_IDEMPOTENCE=1 NO_NETWORK=1 OWNED_FAKE_TREE_ONLY=1')

#075 no-build packaging branch: the only spawned program is a Python validator.
# Uses a separate fake tree and never invokes compiler/linker/native binaries.
with tempfile.TemporaryDirectory(prefix='source-round75-static-selftest-', dir=root / 'qa') as tmp:
    r = Path(tmp) / 'fake'
    q, o = r / 'qa', Path(tmp) / 'entregas'
    for p in [q, o] + [r / d for d in ['src', 'tools', 'tests', 'assets', 'reference', 'bin']]:
        p.mkdir(parents=True, exist_ok=True)
    (r / 'src/base.hpp').write_text('protected static source\n')
    (r / 'bin/protected-runtime').write_text('historical placeholder, not executable')
    (o / 'protected-playable.zip').write_text('historical placeholder')
    (r / 'README.md').write_text('static-only report, CXX NOT COMPILED\n')
    (r / 'tools/static.py').write_text("from pathlib import Path\nassert Path('src/base.hpp').read_text() == 'protected static source\\n'\nprint('STATIC_ONLY_FAKE_PASS')\n")
    put(q / 'baseline75.json', {str(p.relative_to(r)): sha(p) for p in r.rglob('*') if p.is_file()})
    put(q / 'closure74.json', {'status': 'CLOSED_SOURCE_PREPARATION_ROUND'})
    put(q / 'frozen74.json', {})
    put(q / 'runtime48.json', {'executables': {'bin/protected-runtime': {'sha256': sha(r / 'bin/protected-runtime')}}})
    put(q / 'playable58-backup.json', {'files': {'zip': {'name': 'protected-playable.zip', 'sha256': sha(o / 'protected-playable.zip')}}})
    put(q / 'drive-destination.json', {'active_parent_id': 'test-parent-not-sent-anywhere'})
    (q / 'static75.log').write_text('STATIC_ONLY_FAKE_PASS\n')
    c = {'round': '75', 'version': '0.75.0', 'previous_closure': 'qa/closure74.json', 'previous_frozen': 'qa/frozen74.json', 'allowed_changes': [], 'drive_parent': 'test-parent-not-sent-anywhere', 'required_logs': {'qa/static75.log': 'STATIC_ONLY_FAKE_PASS'}, 'empty_logs': [], 'qa_include': ['baseline75.json', 'static75.log', 'runtime48.json', 'playable58-backup.json', 'drive-destination.json', 'change-audit75.json'], 'validation_mode': 'static-only', 'static_validator': 'tools/static.py', 'extraction_pass': 'STATIC_ONLY_FAKE_PASS', 'report': 'README.md', 'static_log': 'qa/static75.log', 'static_prefix': 'STATIC_ONLY_FAKE_PASS', 'scope_status': 'STATIC_NOT_COMPILED', 'qa_summary': 'Static only; no C++ execution', 'not_run': 'All native compilation/tests', 'limits': 'Owned fake project only', 'progress': 'NOT APPLICABLE', 'cleanup_paths': ['qa/extracted75'], 'cleanup_globs': [], 'cxx_audit_summary': 'no change'}
    bad(lambda: Round(r, {**c, 'validation_mode': 'unknown'}))
    bad(lambda: Round(r, {**c, 'extraction_command': ['forbidden-command-not-executed']}))
    bad(lambda: Round(r, {**c, 'static_validator': 'src/base.hpp'}))
    job = Round(r, c)
    subprocess_module = module['subprocess']
    original_run = subprocess_module.run
    calls = []
    def guarded_run(command, **kw):
        ck(command == [sys.executable, '-B', 'tools/static.py'])
        calls.append(command)
        return original_run(command, **kw)
    subprocess_module.run = guarded_run
    try:
        job.pack()
        ck(len(calls) == 1)
        packed = json.loads((q / 'source-package75.json').read_text())
        ck(packed['extracted_focused_build_run'] == 'NOT_RUN_USER_NO_COMPILE')
        ck(packed['extracted_static_checks'] == 'PASS' and packed['native_tests'] == 'NOT_RUN_USER_NO_COMPILE')
        proof = json.loads((o / (job.name + '-verification.json')).read_text())
        ck('CPU' not in proof and proof['STATIC_REVIEW'] == 'STATIC_ONLY_FAKE_PASS')
        digest = sha(job.z)
        job.pack()
        ck(sha(job.z) == digest and len(calls) == 1)
        delivery = json.loads((q / 'local-delivery75.json').read_text())
        put(q / 'backup75.json', {'status': 'REMOTE4_INDEPENDENT_GET_PASS', 'files': {k: {**v, 'id': 'fake-' + k, 'independent_get': 'PASS', 'parents': [c['drive_parent']], 'trashed': False} for k, v in delivery.items()}})
        job.close()
        closure = json.loads((q / 'closure75.json').read_text())
        ck(closure['validation_mode'] == 'static-only' and closure['compilation'] == 'NOT_RUN_USER_NO_COMPILE')
        ck(not job.z.exists() and (r / 'bin/protected-runtime').exists())
        job.close()
        ck(len(calls) == 1)
    finally:
        subprocess_module.run = original_run
print('SOURCE_ROUND_TOOL75_STATIC_PASS checks=' + str(checks) + ' NO_COMPILER_OR_NATIVE_EXECUTION=1 HISTORICAL_BRANCH_FAKE_ONLY=1')
