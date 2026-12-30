"""Reads the released Tournament Checkers 3.20 NT files straight from the vendor archive (never written to).

The module is in CHECKERS.Z (InstallShield 3) of the zip file; tools/iszextract.py unpacks that."""
import subprocess, sys, tempfile, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Tournament Checkers/'
               'Tournament Checkers 3.20 NT.zip')


def read(*names):
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        with zipfile.ZipFile(ARCHIVE) as z: (tmp / 'CHECKERS.Z').write_bytes(z.read('CHECKERS.Z'))
        subprocess.run([sys.executable, '-I', str(HERE / 'tools/iszextract.py'), str(tmp / 'CHECKERS.Z'),
                        str(tmp / 'x')], check=True, stdout=subprocess.DEVNULL)
        files = {p.name: p for p in (tmp / 'x').rglob('*') if p.is_file()}
        return [files[n].read_bytes() for n in names]


if __name__ == '__main__':
    for name in ('TTICHEK.DLL', 'TTICHEK.MSG'):
        data, = read(name)
        print(name, len(data), sha256(data).hexdigest())
