#!/usr/bin/env python3
"""Empaqueta únicamente el proyecto actual; no busca ZIP, cachés ni copias vecinas."""
import hashlib
from pathlib import Path
import shutil
import sys
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
import make


def release(dest):
    if dest == ROOT or ROOT in dest.parents:
        raise SystemExit('Elige una carpeta de salida fuera del proyecto.')
    dest.mkdir(parents=True, exist_ok=True)
    make.main()
    xdc = dest / f'voyager-{make.VERSION}.xdc'
    project = dest / f'voyager-{make.VERSION}-proyecto.zip'
    shutil.copyfile(ROOT / 'voyager.xdc', xdc)
    root_files = ['README.md', 'art.py', 'font.py', 'font_extra.py', 'make.py', 'package.json',
                  'template.html', 'icon.png', 'index.html', 'voyager.xdc', 'docs/archivo/desarrollo-alfa6.zip', 'docs/archivo/desarrollo-1.0.zip', 'docs/archivo/verificacion-1.1.zip', 'docs/archivo/verificacion-1.4.zip', 'docs/iniciativa/encuentros.json', 'docs/pradera/visita.json', 'docs/pradera/pastos.json']
    # Lista positiva. build/ sólo contiene datos reconstruibles; no se distribuye.
    paths = [ROOT / n for n in root_files] + sorted((ROOT / "docs/ruta").glob("*.json"))
    paths.extend(sorted((ROOT/'docs/vestigios').glob('*.json')))
    paths.extend(sorted((ROOT/'docs/alcaudon').glob('*.json')))
    for name in ['src', 'docs', 'test', 'scripts', 'assets', 'art']:
        paths.extend(p for p in (ROOT / name).rglob('*') if p.is_file() and not p.is_symlink()
                     and not any(t.startswith('.') or t == '__pycache__' for t in p.relative_to(ROOT).parts)
                     and p.suffix.lower() in {'.py', '.js', '.md', '.png'})
    # 1.6.5 · Sin cifrado no hay dependencia externa que archivar en el proyecto.
    with ZipFile(project, 'w') as z:
        for p in sorted(paths):
            name = 'voyager/' + p.relative_to(ROOT).as_posix()
            i = ZipInfo(name, (2026, 11, 18, 0, 0, 0))
            i.create_system, i.external_attr = 3, (0o100644 << 16)
            z.writestr(i, p.read_bytes(), compress_type=ZIP_DEFLATED, compresslevel=9)
    with ZipFile(project) as z:
        assert z.testzip() is None and z.read('voyager/voyager.xdc') == xdc.read_bytes()
    for p in [xdc, project]:
        print(f'{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.name}  ({p.stat().st_size} bytes)')


if __name__ == '__main__':
    if len(sys.argv) != 2:
        raise SystemExit('Uso: python3 scripts/release.py CARPETA_DE_SALIDA')
    release(Path(sys.argv[1]).resolve())
