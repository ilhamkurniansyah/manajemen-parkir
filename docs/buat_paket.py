"""Membuat paket tugas per anggota: potongan kode program dan panduan push.

Laporan dan tangkapan layar tidak disertakan; keduanya diurus terpisah.
"""

import os
import re
import shutil
import subprocess

ROOT = r"D:\pemda\parkir-qt"
OUT = r"D:\pemda\parkir-paket"
RAR_DIR = r"D:\pemda\parkir-rar"
RAR_EXE = r"C:\Program Files\WinRAR\rar.exe"
REPO = "https://github.com/ilhamkurniansyah/manajemen-parkir"

# ---------------------------------------------------------------- ekstraksi kode

CLASS_RE = re.compile(r"^(?:[\w:<>,\*&\s]*?)(ParkingStore|MainWindow)::(~?\w+)\s*\(")


def split_blocks(path):
    """Daftar blok berurutan: (nama, teks). Overload tetap tersimpan semua."""
    with open(path, encoding="utf-8") as handle:
        lines = handle.read().split("\n")
    blocks = []
    index = 0
    while index < len(lines):
        match = CLASS_RE.match(lines[index])
        if not match:
            index += 1
            continue
        name = match.group(2)
        if lines[index].rstrip().endswith(";"):
            blocks.append((name, lines[index].rstrip()))
            index += 1
            continue
        end = index
        while end < len(lines) and "{" not in lines[end]:
            end += 1
        balance = lines[end].count("{") - lines[end].count("}")
        while balance > 0 and end + 1 < len(lines):
            end += 1
            balance += lines[end].count("{") - lines[end].count("}")
        blocks.append((name, "\n".join(lines[index:end + 1]).rstrip()))
        index = end + 1
    return blocks, lines


CORE_BLOCKS, CORE_LINES = split_blocks(os.path.join(ROOT, "src", "core.cpp"))
WIN_BLOCKS, WIN_LINES = split_blocks(os.path.join(ROOT, "src", "mainwindow.cpp"))

CORE_NAMES = [n for n, _ in CORE_BLOCKS]
WIN_NAMES = [n for n, _ in WIN_BLOCKS]

first_win = min(i for i, line in enumerate(WIN_LINES)
                if any(text.startswith(line) for _, text in WIN_BLOCKS))
WIN_PRELUDE = "\n".join(WIN_LINES[:first_win]).rstrip()

CORE_HEADER = open(os.path.join(ROOT, "src", "core.h"), encoding="utf-8").read().rstrip()


def pick(blocks, names):
    """Semua blok yang namanya disebut, mengikuti urutan asli berkas."""
    wanted = set(names)
    chosen = [text for name, text in blocks if name in wanted]
    found = {name for name, _ in blocks if name in wanted}
    missing = wanted - found
    if missing:
        raise SystemExit("fungsi tidak ditemukan: " + ", ".join(sorted(missing)))
    return "\n\n".join(chosen)


# ---------------------------------------------------------------- pembagian

PEOPLE = [
    {
        "folder": "1 - Daffa (Ketua & Data)",
        "nama": "Daffa",
        "berkas": "Daffa",
        "peran": "Ketua & Data",
        "sumber": "core",
        "kode": ["ParkingStore", "~ParkingStore", "clear", "add", "remove", "findById",
                 "insertionOrder", "snapshot", "arrayOrder", "displayRows", "restore",
                 "save", "load", "colorNames", "brandNames"],
        "program": ["data/parkir.csv"],
        "tugas": [
            "Menyimpan data kendaraan pada Array berkapasitas 120 dan Linked List buatan sendiri.",
            "Menambah, menghapus, dan menelusuri data lewat senarai serta array penunjuk.",
            "Menulis dan membaca berkas CSV sebelas kolom.",
            "Menyiapkan 30 data awal pada data/parkir.csv.",
            "Menggabungkan modul anggota lain menjadi satu program yang dapat dibangun.",
        ],
    },
    {
        "folder": "2 - Alan Fata (Sorting & Searching)",
        "nama": "Alan Fata",
        "berkas": "Alan-Fata",
        "peran": "Sorting & Searching",
        "sumber": "core",
        "kode": ["merge", "mergeSort", "binarySearch", "buildBst", "rebuildBst",
                 "bstSearch", "clearBst", "height", "nodes", "bstHeight", "bstNodeCount"],
        "program": [],
        "tugas": [
            "Mengurutkan plat kendaraan dengan Merge Sort, bukan Bubble Sort.",
            "Mencari plat pada data terurut dengan Binary Search.",
            "Membangun Binary Search Tree seimbang dari plat yang sudah terurut.",
            "Menghitung jumlah simpul dan tinggi pohon untuk halaman peringkat.",
        ],
    },
    {
        "folder": "3 - Natan (Graph)",
        "nama": "Natan",
        "berkas": "Natan",
        "peran": "Graph, Dijkstra, dan Heap",
        "sumber": "core",
        "kode": ["buildings", "adjacency", "shortestPath", "durationRanking"],
        "program": [],
        "tugas": [
            "Menyusun data jarak enam gedung kampus dalam bentuk Adjacency List.",
            "Mencari rute terpendek dengan Dijkstra memakai binary heap yang ditulis sendiri.",
            "Menyusun peringkat durasi parkir dengan heap maksimum.",
        ],
    },
    {
        "folder": "4 - GUI Qt",
        "nama": "GUI Qt",
        "berkas": "GUI-Qt",
        "peran": "Antarmuka Qt",
        "sumber": "window",
        "kode": ["MainWindow", "buildUi", "buildBoardPage", "buildDataPage", "buildQueuePage",
                 "buildRoutePage", "buildRankPage", "navigate", "tickClock",
                 "setStatus", "logLine", "validateForm", "addVehicle", "updateVehicle",
                 "removeVehicle", "sortMerge", "searchBinary", "searchBst", "saveFile",
                 "loadFile", "computeRoute", "computeRanking", "fillTable",
                 "selectRow", "refreshAll"],
        "program": ["src/main.cpp", "src/flaptable.h", "src/flaptable.cpp",
                    "resources/style.qss", "resources.qrc", "CMakeLists.txt"],
        "tugas": [
            "Membangun lima halaman: papan live, data kendaraan, antrean dan undo, rute gedung, peringkat durasi.",
            "Menyusun tabel, form, tombol, dan kombo yang memanggil fungsi struktur data.",
            "Menegakkan validasi input sebelum data masuk struktur.",
            "Mengatur tampilan tabel dengan FlapDelegate dan berkas gaya style.qss.",
        ],
    },
    {
        "folder": "5 - Ilham Kurniansyah (Stack & Queue)",
        "nama": "Ilham Kurniansyah",
        "berkas": "Ilham-Kurniansyah",
        "peran": "Stack & Queue",
        "sumber": "window",
        "kode": ["pushUndo", "dropUndo", "undo", "enqueueVehicle", "dequeueVehicle"],
        "program": [],
        "tugas": [
            "Menyimpan keadaan papan pada Stack dan mengembalikannya lewat tombol undo.",
            "Mengelola antrean kendaraan dengan Queue, masuk pertama keluar pertama.",
            "Menjalankan pengujian antarmuka dan mencatat hasilnya.",
            "Menggabungkan modul anggota lain dan menyiapkan video presentasi.",
        ],
    },
]

CORE_INCLUDES = '#include "core.h"\n\n#include <QFile>\n#include <QTextStream>\n#include <QDateTime>\n#include <algorithm>\n\n'

WIN_INCLUDES = (
    '#include "mainwindow.h"\n#include "flaptable.h"\n\n'
    "#include <QApplication>\n#include <QFile>\n#include <QWidget>\n"
    "#include <QVBoxLayout>\n#include <QHBoxLayout>\n#include <QFormLayout>\n"
    "#include <QGridLayout>\n#include <QFrame>\n#include <QPushButton>\n"
    "#include <QLabel>\n#include <QLineEdit>\n#include <QComboBox>\n"
    "#include <QListWidget>\n#include <QStackedWidget>\n"
    "#include <QTableWidgetItem>\n#include <QHeaderView>\n"
    "#include <QRegularExpression>\n#include <QDateTime>\n#include <QHash>\n"
    "#include <QTimer>\n#include <QMessageBox>\n#include <QDir>\n#include <QFileInfo>\n"
    "#include <QCoreApplication>\n#include <algorithm>\n\n"
)


def build_kode(person, target_dir):
    if person["sumber"] == "core":
        header = CORE_INCLUDES
        body = pick(CORE_BLOCKS, person["kode"])
    else:
        header = WIN_INCLUDES
        body = pick(WIN_BLOCKS, person["kode"])
        # fungsi bantu statis di atas konstruktor MainWindow dibutuhkan potongan ini
        helper = "\n".join(WIN_PRELUDE.split("\n")[1:]).rstrip()
        if helper:
            header += helper + "\n\n"

    banner = (
        "// ============================================================\n"
        f"// Bagian {person['nama']} - {person['peran']}\n"
        "// Potongan kode ini diambil dari proyek utuh. Berkas ini bukan\n"
        "// program mandiri: gabungkan ke src/core.cpp atau\n"
        "// src/mainwindow.cpp pada repositori sebelum membangun.\n"
        "// ============================================================\n\n"
    )
    with open(os.path.join(target_dir, "bagian_kode.cpp"), "w", encoding="utf-8") as handle:
        handle.write(banner + header + body + "\n")

    with open(os.path.join(target_dir, "core.h"), "w", encoding="utf-8") as handle:
        handle.write(CORE_HEADER + "\n")


def main():
    if os.path.isdir(OUT):
        shutil.rmtree(OUT)
    os.makedirs(OUT, exist_ok=True)

    for person in PEOPLE:
        base = os.path.join(OUT, person["folder"])
        kode_dir = os.path.join(base, "kode")
        os.makedirs(kode_dir, exist_ok=True)

        build_kode(person, kode_dir)

        for relative in person["program"]:
            source = os.path.join(ROOT, relative.replace("/", os.sep))
            if not os.path.exists(source):
                print("  lewat (tidak ada):", relative)
                continue
            target = os.path.join(base, relative.replace("/", os.sep))
            os.makedirs(os.path.dirname(target) or base, exist_ok=True)
            shutil.copy2(source, target)

        files = sum(len(f) for _, _, f in os.walk(base))
        print(f"{person['folder']}: {files} berkas")

    # ------------------------------------------------------------ bungkus RAR
    os.makedirs(RAR_DIR, exist_ok=True)
    for person in PEOPLE:
        name = f"manajemen-parkir - {person['berkas']}"
        archive = os.path.join(RAR_DIR, name + ".rar")
        if os.path.exists(archive):
            os.remove(archive)
        subprocess.run(
            [RAR_EXE, "a", "-r", "-m3", "-idq", archive, person["folder"]],
            cwd=OUT, check=True,
        )
        size = os.path.getsize(archive) / 1024
        print(f"  {name}.rar  {size:.0f} KB")


if __name__ == "__main__":
    main()
