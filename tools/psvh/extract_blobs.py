#!/usr/bin/env python3
"""extract_blobs.py <official FGNG .elf> <out dir>

The parts of FGNG that run on the GPU and inside the game (core.img and the five stubs), taken out of an official release
by the symbols it carries. They are built from core/, gpu/ and shaders/ with PSBC; this fork changes only the loader, so it
links the release's own, byte for byte (tools/psvh/build_loader.sh). Prints each part's length and SHA-256.
SPDX-License-Identifier: GPL-3.0-or-later"""
import struct, sys, os, hashlib
elf, out = sys.argv[1:3]; b = open(elf, "rb").read(); os.makedirs(out, exist_ok=True)
phoff, shoff = struct.unpack_from("<QQ", b, 32); phn = struct.unpack_from("<H", b, 56)[0]; shn = struct.unpack_from("<H", b, 60)[0]
ph = [struct.unpack_from("<IIQQQQQQ", b, phoff + 56 * i) for i in range(phn)]; sh = [struct.unpack_from("<IIQQQQIIQQ", b, shoff + 64 * i) for i in range(shn)]
def off(va):
    for t, f, o, v, p, fs, ms, a in ph:
        if t == 1 and v <= va < v + fs: return o + va - v
    raise SystemExit(f"{va:#x} is not in the file")
want = {"ng_stub_bin": "stub.bin", "ng_regstub_bin": "regstub.bin", "ng_applystub_bin": "applystub.bin", "ng_sizestub_bin": "sizestub.bin", "ng_padstub_bin": "padstub.bin", "ng_core_img": "core.img", "ng_card_licence": "card_licence.txt", "ng_webui_gz": "webui.gz"}
syms = {}
for s in sh:
    if s[1] == 2:
        st = sh[s[6]]
        for i in range(s[5] // 24):
            n, info, oth, idx, v, size = struct.unpack_from("<IBBHQQ", b, s[4] + 24 * i); e = b.index(b"\0", st[4] + n); syms[b[st[4] + n:e].decode()] = (v, size)
for k, f in want.items():
    v, n = syms[k]; d = b[off(v):off(v) + n]; ln = struct.unpack_from("<I", b, off(syms[k + "_len"][0]))[0]
    assert ln == n, (k, ln, n); open(os.path.join(out, f), "wb").write(d); print(f"{f:18} {n:7} {hashlib.sha256(d).hexdigest()}")
