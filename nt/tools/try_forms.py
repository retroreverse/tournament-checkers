"""Working aid: build variants of a piece of source and say how far each is from the original.

    python3 -B tools/try_forms.py FILE FUNCTION variants.py

variants.py defines FORMS, a list of [(old, new), ...]; every old text is replaced wherever it occurs in src/FILE.
The source is restored.  Only counts are printed."""
import re, runpy, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent.parent


def main():
    source = HERE.parent / 'src' / sys.argv[1]
    kept = source.read_text('latin1')
    spec = runpy.run_path(sys.argv[3])
    try:
        for i, form in enumerate([[]] + spec['FORMS']):
            text = kept
            for old, new in form:
                assert old in text, old
                text = text.replace(old, new)
            source.write_text(text, 'latin1')
            out = subprocess.run([sys.executable, 'build.py', 'quick'], cwd=HERE, capture_output=True, text=True)
            bad = [l[:150] for l in (out.stdout + out.stderr).splitlines() if re.match(r'\s*Error|.*OBJ|.*Assert', l)]
            text = subprocess.run([sys.executable, '-B', 'tools/fdiff.py'], cwd=HERE, capture_output=True, text=True).stdout
            line = re.search(rf'(?m)^{sys.argv[2]} .*', text)
            print(i, bad or (line[0] if line else 'SAME'), '|', text.strip().splitlines()[-1] if text else '', flush=True)
    finally:
        source.write_text(kept, 'latin1')


if __name__ == '__main__': main()
