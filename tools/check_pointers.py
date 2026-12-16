#!/usr/bin/env python3
"""
Guards against the exact bug fixed in 3.9.5: a parameter pointer declared in the
processor's `Ptrs` struct and read in processBlock, but never assigned in the
constructor, is a null pointer that crashes on the very first audio sample.

Run manually: python3 tools/check_pointers.py
Exit code is non-zero (and prints the offending names) if anything is unwired.
"""
import re
import sys
import pathlib

SRC = pathlib.Path(__file__).resolve().parent.parent / "Source"


def main() -> int:
    h = (SRC / "PluginProcessor.h").read_text()
    c = (SRC / "PluginProcessor.cpp").read_text()

    a = h.index("struct Ptrs")
    b = h.index("} P {};")
    body = h[a:b]

    members = []
    for line in body.splitlines():
        line = line.split("//")[0].strip()
        if not line.startswith("std::atomic<float>"):
            continue
        rest = line[len("std::atomic<float>"):].rstrip(";").strip()
        for part in rest.split(","):
            part = part.strip().lstrip("*").strip()
            m = re.match(r"([A-Za-z_]\w*)", part)
            if not m:
                continue
            members.append((m.group(1), "[" in part))

    ctor_start = c.index("AudiokingsVocalsProcessor::AudiokingsVocalsProcessor()")
    ctor_end = c.index("bool AudiokingsVocalsProcessor::isBusesLayoutSupported")
    ctor = c[ctor_start:ctor_end]

    missing = []
    for name, is_array in members:
        pat = f"P.{name}[" if is_array else f"P.{name} ="
        if pat not in ctor:
            missing.append((name, is_array))

    print(f"Checked {len(members)} declared pointer members.")
    if missing:
        print("UNWIRED POINTERS FOUND (these are nullptr and WILL crash on first use):")
        for name, is_array in missing:
            print(f"  - {name}{' (array)' if is_array else ''}")
        return 1

    print("OK: every declared pointer is assigned in the constructor.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
