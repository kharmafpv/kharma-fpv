#!/usr/bin/env python3
"""Apply the KHARMA FPV look to the ExpressLRS settings script (elrsV3.lua).

Usage: elrs_theme.py <original elrsV3.lua> <output file>

Only the drawing code is changed. Functions that talk to the module must stay identical, or nothing is
written. Each supported script version has a file in versions/; other versions are refused.
"""
import hashlib, importlib.util, pathlib, re, sys

HERE = pathlib.Path(__file__).resolve().parent


def load_versions():
    found = {}
    for path in sorted((HERE / "versions").glob("r*.py")):
        spec = importlib.util.spec_from_file_location(path.stem, path)
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        found[module.SHA256] = (path.stem, module)
    return found


def functions(text):
    return dict(re.findall(r"(?ms)^local function (\w+)(\(.*?^end\n)", text))


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    original = pathlib.Path(sys.argv[1]).read_bytes().replace(b"\r\n", b"\n")
    versions = load_versions()
    match = versions.get(hashlib.sha256(original).hexdigest())
    if not match:
        found = re.search(rb"Lua (r\d+)", original)
        sys.exit("Unsupported file (%s). Supported, unmodified only: %s" % (
            found.group(1).decode() if found else "unknown version", ", ".join(v for v, _ in versions.values())))
    original = original.decode()
    text = original

    def sub(old, new):  # replace text that occurs exactly once
        nonlocal text
        assert text.count(old) == 1, "expected once: " + old[:60]
        text = text.replace(old, new)

    def func(name, new):  # replace a whole top level function
        found = re.findall(r"(?ms)^local function %s\(.*?^end\n" % name, text)
        assert len(found) == 1, name
        sub(found[0], new)

    def at(marker):
        return text.index(marker)

    def cut(start, end, new):
        nonlocal text
        text = text[:start] + new + text[end:]

    match[1].patch((HERE / "ui.lua").read_text(), sub, func, at, cut)

    before, after = functions(original), functions(text)
    talk = [name for name in before if "crossfireTelemetry" in before[name]]
    for name in talk:
        assert before[name] == after.get(name), "module communication changed: " + name
    assert original.count("crossfireTelemetry") == text.count("crossfireTelemetry")
    pathlib.Path(sys.argv[2]).write_bytes(text.encode())
    print("%s: wrote %s" % (match[0], sys.argv[2]))
    print("Changed:", ", ".join(n for n in before if before[n] != after.get(n)))
    print("Unchanged communication functions:", ", ".join(talk))


if __name__ == "__main__":
    main()
