# Product

<!-- impeccable:product-schema 1 -->

## Platform

web

> Catatan: nilai ini adalah fallback skema. Target sebenarnya adalah aplikasi desktop Qt Widgets (C++), bukan web dan bukan mobile. Panduan iOS/Android tidak berlaku.

## Stack

C++20 dengan Qt 6 Widgets, CMake, dan toolchain MinGW di mesin lokal. Ini ditentukan oleh brief tugas, bukan pilihan bebas.

## Users

[INFERENSI, belum dikonfirmasi] Petugas atau admin area parkir kampus. Mereka duduk di pos, mencatat kendaraan yang masuk dan keluar, mencari data tertentu, membatalkan kesalahan input, dan sesekali menjelaskan rute antargedung. Pengguna kedua adalah dosen penguji yang melihat aplikasi sebagai bukti penerapan struktur data.

## Product Purpose

[ASSUMPTION] Mengelola data parkir kampus minimal 30 kendaraan dalam satu aplikasi desktop yang menyimpan data ke file lokal. Keberhasilan diukur dari dua hal: petugas bisa menyelesaikan tugasnya lewat GUI tanpa melihat kode, dan penguji bisa melihat setiap struktur data bekerja lewat tombol yang tersedia.

## Positioning

[ASSUMPTION] Aplikasi lokal mandiri: tidak memerlukan server, database, atau internet. Data berada dalam satu file teks yang bisa dipindahkan. Struktur data ditulis sendiri, bukan memakai container STL sebagai pengganti.

## Operating Context

Satu komputer di pos parkir, layar desktop, data disimpan di file teks bersebelasan dengan executable. Aplikasi juga dipakai sebagai artefak penilaian tugas akhir: laporan, program, dan video presentasi. Batas pengumpulan 18 Desember 2026.

## Capabilities and Constraints

- Minimal 30 item data kendaraan, dikelola dengan Array dan Linked List buatan sendiri.
- Simpan dan muat data dari file.
- Sorting memakai Merge Sort (Bubble Sort dilarang), searching memakai Binary Search dan BST.
- Graph jarak antargedung memakai Adjacency List, Dijkstra dengan binary heap.
- Stack untuk undo, Queue untuk antrean kendaraan, heap untuk peringkat.
- GUI Qt Widgets: tabel, form, tombol, validasi input, beberapa halaman.
- Laporan memuat latar belakang, rumusan masalah, tujuan, landasan teori, flowchart, screenshot, analisis, kesimpulan, dan pembagian tugas lima orang.
- Satu nama anggota diketahui: Alan Fata (Sorting & Searching). Nama dan NIM anggota lain belum diberikan.
- Keterlambatan pengumpulan berarti nilai hilang; oleh karena itu asumsi ditandai eksplisit dan tidak menunggu konfirmasi.

## Brand Commitments

[ASSUMPTION dari permintaan eksplisit] Desain antarmuka tidak boleh terlihat seperti hasil AI generik: tidak ada kartu seragam berisi ikon+judul+teks, tidak ada kicker di atas judul, tidak ada metrik besar hiasan, tidak ada gradien teks, tidak ada shadow hard-offset, tidak ada emoji sebagai ikon. Warna dan tipografi harus berasal dari dunia nyata pengguna, bukan dari katalog template.

## Evidence on Hand

- File tugas: `D:\programku\pemrograman web\Projek Akhir Struktur Data 2026.pdf` (sumber ketentuan di atas).
- Satu nama anggota: Alan Fata.
- Tidak ada logo, warna resmi, atau referensi visual dari kampus. Jangan mengarang identitas resmi.

## Product Principles

1. Setiap tombol di GUI harus mengoperasikan struktur data yang benar-benar ada di kode, bukan sekadar label.
2. Data pengguna selalu terlihat dalam tabel; operasi tidak boleh mengubah data tanpa jejak yang bisa dibatalkan.
3. Validasi terjadi sebelum data masuk struktur, dan pesan kesalahan menyebut field yang salah.
4. Aplikasi tetap berfungsi tanpa jaringan.
5. Tampilan dirancang untuk orang bekerja, bukan untuk screenshot: kontras tinggi, ukuran klik jelas, hierarki berdasarkan urgensi tugas.

## Accessibility & Inclusion

Belum ada persyaratan khusus yang dinyatakan. Default yang dipakai: kontras teks minimal 4.5:1, target klik minimal 32 px, dan status yang ditampilkan sebagai teks, bukan hanya warna.
