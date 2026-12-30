"""Read files of the Tournament Checkers 3.20 DOS release.  The archive is only read, never written."""
import io, zipfile
from pathlib import Path

ZIP = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Tournament Checkers/'
           'Tournament Checkers 3.20 DOS.zip')


def read(*names):
    with zipfile.ZipFile(ZIP) as outer, zipfile.ZipFile(io.BytesIO(outer.read('CHECKERS.ZIP'))) as inner:
        return [inner.read(n) for n in names]
