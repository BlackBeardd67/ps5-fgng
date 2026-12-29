#!/usr/bin/env bash
# build_loader.sh <blob dir> <out.elf> - this fork's loader, linked with an official release's core and stubs
# SPDX-License-Identifier: GPL-3.0-or-later
#
#   tools/psvh/extract_blobs.py ps5-fg-ng-1.0.0.elf blobs      (or ps5-fg-ng-1.0.0-lsfg4.elf on the branch lsfg4)
#   PS5_PAYLOAD_SDK=/path/to/sdk tools/psvh/build_loader.sh blobs ps5-fg-ng.elf
#
# For a PC without PSBC (the PS5 shader compiler), where `make loader` cannot make core.img. Works in Git Bash on Windows
# and on Linux: clang and ld.lld in PATH, make, python3 with Pillow. The SDK must know the console's firmware in its
# crt1.o: 14.42 came after v0.50 (ps5-payload-dev/sdk, commit dfcd88c5b30c); an older one ends before main() there, and
# the check at the end refuses such a build.
set -euo pipefail
[ $# -eq 2 ] || { sed -n 2,8p "$0"; exit 2; }
: "${PS5_PAYLOAD_SDK:?set PS5_PAYLOAD_SDK}"
cd "$(dirname "$0")/../.."
if command -v cygpath > /dev/null; then abs() { cygpath -m "$(realpath -m "$1")"; }; else abs() { realpath -m "$1"; }; fi
BLOBS=$(abs "$1"); OUT=$(abs "$2"); K=$(abs "$PS5_PAYLOAD_SDK"); G=$(abs "${BUILD:-build}/psvh")
read -r -a PY <<< "${PY:-python3 -I}"
rm -rf "$G/o"; mkdir -p "$G/o" "$(dirname "$OUT")"
for n in stub regstub applystub sizestub padstub; do "${PY[@]}" tools/bin2c.py "ng_${n}_bin" "$BLOBS/$n.bin" "$G/${n}_bin.c"; done
"${PY[@]}" tools/bin2c.py ng_core_img "$BLOBS/core.img" "$G/core_img.c"
"${PY[@]}" tools/bin2c.py ng_card_licence assets/card_glyphs.LICENCE.txt "$G/card_licence.c"
P=(pause_pink_line pause_sunset_line pause_card pause_pink_x2 pause_pink_x3 pause_sunset_x2 pause_sunset_x3)
PB=("${P[@]/#/$G/}"); PB=("${PB[@]/%/.bin}")
[ -s "${PB[-1]}" ] || "${PY[@]}" tools/gen_pause_image.py "${PB[@]}"
for p in "${P[@]}"; do
    "${PY[@]}" tools/bin2c.py "ng_${p}_bin" "$G/$p.bin" "$G/${p}_bin.c"
done
"${PY[@]}" tools/gen_webui.py switches/switches.def web/index.html "$G/webui_bin.c"
SRC=$(make -s --eval 'psvh_c: ; @echo $(LOADER_C)' psvh_c)
export K G FL="-target x86_64-sie-ps5 -fvisibility-nodllstorageclass=default -isysroot $K -isystem $K/target/include -fno-stack-protector -fno-plt -femulated-tls -Wall -Wextra -Werror -Os -ffunction-sections -fdata-sections -DNG_SWITCH_TEXT"
printf '%s\n' $SRC "$G"/*_bin.c "$G/core_img.c" "$G/card_licence.c" |
    xargs -P 8 -I{} sh -c 'clang $FL -c -o "$G/o/$(echo "{}" | tr "/:" "__").o" "{}"'
# the flags of the SDK's bin/prospero-lld
(cd "$G/o" && ld.lld -m elf_x86_64 -pie "-T$K/ldscripts/elf_x86_64.x" --eh-frame-hdr -z max-page-size=0x4000 -mllvm -emulated-tls \
    --gc-sections -o "$OUT" "-L$K/target/lib" "-L$K/target/user/homebrew/lib" "$K/target/lib/crt1.o" *.o \
    -lc -lkernel_web -lSceLibcInternal -lSceNet --hash-style=gnu 2>&1 | { grep -v 'no version information' || true; })
"${PY[@]}" - "$OUT" << 'EOF'
import struct, sys
b = open(sys.argv[1], "rb").read()
off, va, pa, size = struct.unpack_from("<QQQQ", b, struct.unpack_from("<Q", b, 32)[0] + 8)  # the first segment: the code
if struct.pack("<I", 0x14420000) not in b[off:off + size]:  # crt/kernel.c: case 0x14420000
    sys.exit("the SDK's crt1.o does not know firmware 14.42: build with a newer ps5-payload-dev/sdk")
print(f"{sys.argv[1]}: {len(b)} bytes, firmware 14.42 known")
EOF
