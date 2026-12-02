#!/usr/bin/env python3
import io, sys, zipfile
from elftools.elf.elffile import ELFFile

SRC = "antiprime.autobuild.geode"
OUT = "antiprime.autobuild-patched.geode"
SYMBOLS = {
    "_ZN7license16hasValidSavedKeyEv",
    "_ZN7license16hasValidSavedKeyEv.llvm",
}
PATCHES = {
    "EM_AARCH64": bytes.fromhex("20008052c0035fd6"),  # mov w0, #1; ret
    "EM_ARM": bytes.fromhex("0100a0e31eff2fe1"),      # mov r0, #1; bx lr
}
def patch_elf(data, name):
    try:
        elf = ELFFile(io.BytesIO(data))
    except Exception:
        return data, 0
    machine = elf.header["e_machine"]
    patch = PATCHES.get(machine)
    if not patch:
        return data, 0
    out = bytearray(data)
    count = 0
    for section in elf.iter_sections():
        if not hasattr(section, "iter_symbols"):
            continue
        for sym in section.iter_symbols():
            if sym.name not in SYMBOLS or sym["st_shndx"] == "SHN_UNDEF":
                continue
            target = elf.get_section(sym["st_shndx"])
            off = int(target["sh_offset"]) + int(sym["st_value"] - target["sh_addr"])
            size = int(sym["st_size"])
            if size < len(patch) or off < 0 or off + len(patch) > len(out):
                raise RuntimeError(f"{name}: invalid symbol bounds for {sym.name}")
            out[off:off+len(patch)] = patch
            count += 1
    return bytes(out), count

def main():
    total = 0
    changed = []
    with zipfile.ZipFile(SRC, "r") as zin:
        items = zin.infolist()
        with zipfile.ZipFile(OUT, "w") as zout:
            for item in items:
                data = zin.read(item.filename)
                if item.filename.endswith((".so", ".dylib")):
                    data, n = patch_elf(data, item.filename)
                    if n:
                        changed.append((item.filename, n))
                        total += n
                zout.writestr(item, data)
    if total == 0:
        raise SystemExit("ERROR: activation-check symbol was not found in supported ELF libraries; no patched mod produced.")
    print("Patched activation predicate(s):")
    for name, count in changed:
        print(f"  {name}: {count}")
    print(f"Total patched symbols: {total}")
    print(f"Output: {OUT}")
if __name__ == "__main__":
    main()
