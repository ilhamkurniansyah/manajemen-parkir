"""Memeriksa bahwa potongan tiap anggota, kalau digabung, utuh kembali.

Gabungan potongan disusun mengikuti urutan asli berkas sumber, lalu
dibangun dengan CMake untuk membuktikan tidak ada fungsi yang hilang
atau tertukar.
"""

import os
import re
import shutil
import subprocess
import sys
from collections import Counter

ROOT = r"D:\pemda\parkir-qt"
PAKET = r"D:\pemda\parkir-paket"
BUILD = r"C:\Users\ilham\AppData\Local\Temp\opencode\uji-gabung"
CMAKE = r"D:\tools\CMake_64\bin\cmake.exe"

CLASS_RE = re.compile(r"^(?:[\w:<>,\*&\s]*?)(ParkingStore|MainWindow)::(~?\w+)\s*\(")


def parse(path):
    """Daftar berurutan (nama, teks, awal_baris) untuk satu berkas .cpp."""
    lines = open(path, encoding="utf-8").read().split("\n")
    blocks = []
    index = 0
    while index < len(lines):
        match = CLASS_RE.match(lines[index])
        if not match:
            index += 1
            continue
        start = index
        name = match.group(2)
        if lines[index].rstrip().endswith(";"):
            blocks.append((name, lines[index].rstrip(), start))
            index += 1
            continue
        end = index
        while end < len(lines) and "{" not in lines[end]:
            end += 1
        balance = lines[end].count("{") - lines[end].count("}")
        while balance > 0 and end + 1 < len(lines):
            end += 1
            balance += lines[end].count("{") - lines[end].count("}")
        blocks.append((name, "\n".join(lines[index:end + 1]).rstrip(), start))
        index = end + 1
    return blocks, lines


core_blocks, _ = parse(os.path.join(ROOT, "src", "core.cpp"))
win_blocks, _ = parse(os.path.join(ROOT, "src", "mainwindow.cpp"))

paket = []
for folder in sorted(os.listdir(PAKET)):
    path = os.path.join(PAKET, folder, "kode", "bagian_kode.cpp")
    if os.path.exists(path):
        paket.append((folder, path))

print("== cakupan fungsi ==")
pool = []
for folder, path in paket:
    blocks, _ = parse(path)
    print(f"  {folder}: {len(blocks)} fungsi")
    for name, text, _ in blocks:
        pool.append((name, text, folder))

expected = Counter([n for n, _, _ in core_blocks] + [n for n, _, _ in win_blocks])
got = Counter([n for n, _, _ in pool])

missing = sorted(set(expected) - set(got))
extra = {n: got[n] for n in got if got[n] != expected.get(n, 0)}

print("  hilang        :", missing or "tidak ada")
print("  jumlah beda   :", extra or "tidak ada")
print("  fungsi sumber :", sum(expected.values()), "| fungsi paket:", sum(got.values()))

if missing or extra:
    print("GAGAL: pembagian tidak bersih")
    sys.exit(1)

# ---------------------------------------------------------------- gabung ulang

if os.path.isdir(BUILD):
    shutil.rmtree(BUILD)
shutil.copytree(ROOT, BUILD, ignore=shutil.ignore_patterns("build", ".git", "*.docx"))


def rebuild(target, source_blocks, used):
    """Susun ulang berkas: kepala berkas asli + tiap potongan paket berurutan."""
    _, lines = parse(target)
    first = min(start for _, _, start in source_blocks)
    parts = ["\n".join(lines[:first]).rstrip()]

    for name, _, _ in source_blocks:
        text, folder = used[name].pop(0)
        parts.append(text)

    open(target, "w", encoding="utf-8").write("\n\n".join(parts) + "\n")


used = {}
for name, text, folder in pool:
    used.setdefault(name, []).append((text, folder))

rebuild(os.path.join(BUILD, "src", "core.cpp"), core_blocks, used)
rebuild(os.path.join(BUILD, "src", "mainwindow.cpp"), win_blocks, used)

sisa = {n: len(v) for n, v in used.items() if v}
print("  sisa tak terpakai:", sisa or "tidak ada")

print("\n== bangun hasil gabungan ==")
env = os.environ.copy()
env["PATH"] = r"D:\compiler mingw\ucrt64\bin;D:\tools\CMake_64\bin;D:\tools\Ninja;" + env["PATH"]

configure = subprocess.run(
    [CMAKE, "-S", BUILD, "-B", os.path.join(BUILD, "build"), "-G", "Ninja",
     "-DCMAKE_PREFIX_PATH=D:/compiler mingw/ucrt64",
     "-DCMAKE_BUILD_TYPE=Release"],
    capture_output=True, text=True, env=env,
)
if configure.returncode != 0:
    print(configure.stdout[-3000:])
    print(configure.stderr[-3000:])
    sys.exit(1)
print("  configure: ok")

build = subprocess.run([CMAKE, "--build", os.path.join(BUILD, "build")],
                       capture_output=True, text=True, env=env)
if build.returncode != 0:
    for line in (build.stdout + build.stderr).split("\n"):
        if "error" in line.lower():
            print("  " + line.strip())
    print("GAGAL: gabungan potongan tidak dapat dikompilasi")
    sys.exit(1)

print("  kompilasi: ok")
exe = os.path.join(BUILD, "build", "parkir.exe")
print("  parkir.exe:", "ada" if os.path.exists(exe) else "TIDAK ADA")
print("\nSELESAI: lima paket menyusun ulang program utuh.")
