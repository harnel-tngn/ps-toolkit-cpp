import re
import sys
from pathlib import Path
from datetime import datetime

re_include = re.compile(r'^\s*#\s*include\s*"([^"]+)"')
re_pragma_once = re.compile(r"^\s*#\s*pragma\s+once\b")


def bundle(path: Path, included=None, lines=None):
    if included is None:
        included = set()
    if lines is None:
        lines = list()
        lines.append(f"// Compiled on {datetime.now()}")

    path = path.resolve()
    if path in included:
        return lines

    included.add(path)
    for line in path.read_text(encoding="utf-8").splitlines():
        if re_pragma_once.match(line):
            continue

        m = re_include.match(line)
        if not m:
            lines.append(line)
            continue

        target = path.parent / m.group(1)

        if not target.is_file():
            sys.exit(f'bundle: {path}: cannot find "{m.group(1)}"')

        bundle(target, included, lines)

    lines.append("\n")
    return lines


def main():
    lines = bundle(Path(sys.argv[1]))
    text = "\n".join(lines)
    print(text)


if __name__ == "__main__":
    main()
