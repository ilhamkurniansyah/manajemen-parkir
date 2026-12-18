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

1. **Papan Live** - delapan baris terakhir, dengan efek baris bergeser saat data berubah.
2. **Data Kendaraan** - tabel lengkap, form dengan validasi, sortir, pencarian, simpan, dan muat.
3. **Antrean & Undo** - queue kendaraan dan tumpukan undo.
4. **Rute Gedung** - daftar ketetanggaan enam gedung dan hasil Dijkstra.
5. **Peringkat Durasi** - hasil heap maksimum dan statistik BST.

## Cara memakai aplikasi

Jalankan `parkir.exe`. Di bagian atas jendela ada tiga penghitung: **TERISI**
(kendaraan berstatus Parkir), **ANTREAN** (isi queue), dan **DATA** (seluruh baris,
termasuk yang sudah Keluar). Status setiap tombol tampil di bilah bawah jendela.

### 1. Papan Live

- Menampilkan delapan data terakhir yang masuk, baris terbaru di paling atas.
- **MUAT ULANG PAPAN** menyegarkan tampilan dari data yang sedang dimuat. Tombol ini
  tidak membaca ulang berkas CSV, jadi perubahan yang belum disimpan tidak hilang.
- **BATALKAN (UNDO)** mengembalikan keadaan papan sebelum perubahan terakhir.
- **CATATAN PERUBAHAN** mencatat setiap tambah, ubah, hapus, sortir, muat, dan undo.

### 2. Data Kendaraan

- **Menambah data:** isi form di kanan (PLAT, NAMA, WARNA, MEREK, DURASI, JENIS,
  GEDUNG, SLOT, MASUK, STATUS), lalu tekan **TAMBAH KENDARAAN**. ID dibuat otomatis
  dengan format `K-001`. Plat harus berpola seperti `B 1234 ABC`, durasi 1-1440 menit,
  slot 1-30, dan jam masuk berformat `HH:MM`. Kesalahan validasi muncul di bawah form.
- **Memilih data:** klik satu baris pada tabel. Form terisi, lalu **PERBARUI DATA**
  menyimpan perubahan atau **HAPUS DATA** membuang baris itu. Kedua tombol menolak
  bekerja bila belum ada baris yang dipilih.
- **Mencari:** ketik nomor plat di kotak pencarian. **BST SEARCH** bisa dipakai kapan
  saja. **BINARY SEARCH** hanya bekerja setelah data terurut; bila belum, aplikasi
  meminta Anda menekan **SORTIR PLAT (MERGE SORT)** lebih dulu. Setelah pencarian,
  tabel hanya menampilkan satu baris; tekan **TAMPILKAN SEMUA** untuk kembali.
- **SORTIR PLAT (MERGE SORT)** mengurutkan tabel menurut plat. Setelah terurut, data
  baru tetap disisipkan pada posisi yang benar dan hasil sortir bisa di-undo.
- **SIMPAN CSV** menulis seluruh data ke `data/parkir.csv`. **MUAT CSV** membaca ulang
  berkas itu dan membuang perubahan yang belum disimpan; langkah ini bisa di-undo.

### 3. Antrean & Undo

- Ketik nomor plat di kotak input, lalu **AMBIL NOMOR ANTREAN** untuk menambah ke
  belakang queue. **LAYANI ANTREAN** mengeluarkan nomor terdepan (masuk pertama,
  keluar pertama). Daftar antrean tampil di bawah tombol.
- **UNDO PERUBAHAN** sama dengan tombol undo di Papan Live. Tumpukan undo menyimpan
  paling banyak 30 keadaan, mencakup tambah, ubah, hapus, sortir, dan muat CSV.

### 4. Rute Gedung

- Pilih gedung asal pada **DARI** dan tujuan pada **KE** (A sampai F), lalu tekan
  **HITUNG RUTE**. Hasilnya berupa jalur terpendek beserta total jarak dalam meter;
  memilih ulang kombo juga langsung menghitung ulang.
- Daftar ketetanggaan menampilkan tetangga langsung dari gedung asal beserta jaraknya.
  Tabel jarak lengkap ada di sisi kanan.

### 5. Peringkat Durasi

- Tabel mengurutkan semua kendaraan dari durasi parkir terlama ke tersingkat memakai
  heap maksimum. Peringkat diperbarui otomatis setiap data berubah.
- **HITUNG PERINGKAT DURASI** menyusun ulang tabel. **CEK STATISTIK BST** menampilkan
  jumlah simpul dan tinggi pohon pencarian yang dibangun dari plat kendaraan.

### Berkas data

Data dibaca dan ditulis dari `data/parkir.csv` di samping `parkir.exe`, dengan
pemisah titik koma dan sebelas kolom. Perubahan hanya tersimpan permanen setelah
**SIMPAN CSV** ditekan.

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
| 1 | Daffa | Linked List, Array, simpan/muat berkas, penggabungan modul | Latar belakang, rumusan masalah, tujuan |
| 2 | Alan Fata | Merge Sort, Binary Search, BST | Teori sorting dan searching |
| 3 | Natan | Adjacency List, Dijkstra, heap, rute, peringkat | Teori graph dan heap |
| 4 | [nama belum diisi] | Seluruh halaman, tabel, form, tombol, validasi | Flowchart dan screenshot |
| 5 | Ilham Kurniansyah | Undo, antrean, pengujian, penggabungan laporan | Teori stack dan queue, analisis, kesimpulan |

Nama anggota bagian GUI Qt belum diisi.

## Lisensi

Dibuat untuk keperluan akademik. Lihat `LICENSE`.
