# Manajemen Parkir Kampus

Aplikasi desktop untuk mencatat kendaraan di area parkir kampus. Dibuat dengan
C++20 dan Qt 6 Widgets, tanpa server dan tanpa jaringan. Data disimpan pada satu
berkas CSV yang ikut berpindah bersama program.

Proyek ini tugas akhir mata kuliah Struktur Data. Semua struktur data ditulis
sendiri di dalam kode, bukan memakai container STL sebagai pengganti.

## Struktur data yang dipakai

| Kebutuhan | Struktur data | Fungsi |
|---|---|---|
| Penyimpanan data kendaraan | Array + Linked List | `add`, `remove`, `insertionOrder` |
| Simpan dan muat berkas | CSV | `save`, `load` |
| Pengurutan plat | Merge Sort | `mergeSort` |
| Pencarian plat | Binary Search + BST | `binarySearch`, `bstSearch` |
| Rute antargedung | Graph (Adjacency List) + Dijkstra + binary heap | `shortestPath` |
| Peringkat durasi parkir | Heap maksimum | `durationRanking` |
| Pembatalan perubahan | Stack | `pushUndo`, `undo` |
| Antrean kendaraan | Queue | `enqueueVehicle`, `dequeueVehicle` |

## Halaman aplikasi

1. **Papan Live** — delapan baris terakhir, dengan efek baris bergeser saat data berubah.
2. **Data Kendaraan** — tabel lengkap, form dengan validasi, sortir, pencarian, simpan, dan muat.
3. **Antrean & Undo** — queue kendaraan dan tumpukan undo.
4. **Rute Gedung** — daftar ketetanggaan enam gedung dan hasil Dijkstra.
5. **Peringkat Durasi** — hasil heap maksimum dan statistik BST.

## Data kendaraan

Setiap baris memiliki sebelas field: `id`, `plat`, `nama`, `warna`, `merek`,
`jenis`, `gedung`, `slot`, `masuk`, `durasi` (menit), dan `status`.

Kategori warna: Hitam, Putih, Silver, Abu-abu, Merah, Biru, Hijau, Kuning,
Oranye, Coklat, Ungu, Pink.

Merek kendaraan (ejaan baku KBBI, bukan "merk"): Toyota, Honda, Mitsubishi,
Daihatsu, Suzuki, Nissan, Hyundai, Kia, Wuling, Yamaha, Kawasaki, Vespa.

Data awal berisi 30 kendaraan pada `data/parkir.csv`.

## Kebutuhan build

- CMake 3.21 atau lebih baru
- Ninja (opsional, tetapi disarankan)
- Qt 6 dengan modul Widgets
- Kompilator C++20 (diuji dengan MinGW-w64 UCRT64 g++ 16.2.0)

## Cara build

```bash
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=/path/ke/Qt/6.x/gcc_64 -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Di Windows dengan MSYS2 UCRT64:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
cmake -S . -B build -G Ninja "-DCMAKE_PREFIX_PATH=C:/msys64/ucrt64" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Jalankan `build/parkir.exe` (Windows) atau `build/parkir` (Linux).

## Berkas penting

```
CMakeLists.txt          definisi build
resources.qrc           berkas sumber daya Qt
resources/style.qss     stylesheet antarmuka
src/core.h/.cpp         struktur data dan penyimpanan
src/flaptable.h/.cpp    tabel dengan efek baris bergeser
src/mainwindow.h/.cpp   jendela utama dan lima halaman
src/main.cpp            titik masuk program
data/parkir.csv         30 data kendaraan
docs/flowchart.png      flowchart untuk laporan
docs/buatlaporan.py     pembuat laporan .docx
docs/convert_csv.py     konversi data uji ke format terbaru
screenshot/             tangkapan layar untuk lampiran
Laporan_Projek_Akhir_Struktur_Data.docx
```

## Pembagian tugas

| No | Anggota | Bagian program | Bagian laporan |
|---|---|---|---|
| 1 | Ketua & Data | Array, Linked List, simpan/muat berkas, penggabungan modul | Latar belakang, rumusan masalah, tujuan |
| 2 | Alan Fata | Merge Sort, Binary Search, BST | Teori sorting dan searching |
| 3 | Graph | Adjacency List, Dijkstra, heap, rute, peringkat | Teori graph dan heap |
| 4 | GUI Qt | Seluruh halaman, tabel, form, tombol, validasi | Flowchart dan screenshot |
| 5 | Stack, Queue & Dokumentasi | Undo, antrean, pengujian, penggabungan laporan | Teori stack dan queue, analisis, kesimpulan |

Nama anggota selain Alan Fata belum diisi.

## Lisensi

Dibuat untuk keperluan akademik. Lihat `LICENSE`.
