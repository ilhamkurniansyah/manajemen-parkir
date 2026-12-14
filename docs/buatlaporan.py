from docx import Document
from docx.shared import Cm, Pt, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_BREAK
from docx.enum.table import WD_TABLE_ALIGNMENT
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.enum.style import WD_STYLE_TYPE

OUT = r"D:\pemda\parkir-qt\Laporan_Projek_Akhir_Struktur_Data.docx"
ROOT = r"D:\pemda\parkir-qt"

doc = Document()

# --- dasar halaman ---
for section in doc.sections:
    section.top_margin = Cm(2.5)
    section.bottom_margin = Cm(2.5)
    section.left_margin = Cm(3)
    section.right_margin = Cm(2.5)

normal = doc.styles["Normal"]
normal.font.name = "Times New Roman"
normal.font.size = Pt(12)
normal._element.rPr.rFonts.set(qn("w:eastAsia"), "Times New Roman")
normal.paragraph_format.line_spacing = 1.5
normal.paragraph_format.space_after = Pt(6)

for name, size, before, after in [
    ("Heading 1", 14, 18, 10),
    ("Heading 2", 12, 12, 6),
]:
    st = doc.styles[name]
    st.font.name = "Times New Roman"
    st.font.size = Pt(size)
    st.font.bold = True
    st.font.color.rgb = RGBColor(0, 0, 0)
    st.paragraph_format.space_before = Pt(before)
    st.paragraph_format.space_after = Pt(after)
    st.paragraph_format.keep_with_next = True

# --- pembaruan field saat dibuka Word ---
settings = doc.settings.element
update = OxmlElement("w:updateFields")
update.set(qn("w:val"), "true")
settings.append(update)


def field(paragraph, code):
    run = paragraph.add_run()
    begin = OxmlElement("w:fldChar")
    begin.set(qn("w:fldCharType"), "begin")
    instr = OxmlElement("w:instrText")
    instr.set(qn("xml:space"), "preserve")
    instr.text = code
    separate = OxmlElement("w:fldChar")
    separate.set(qn("w:fldCharType"), "separate")
    text = OxmlElement("w:t")
    text.text = "1"
    end = OxmlElement("w:fldChar")
    end.set(qn("w:fldCharType"), "end")
    for el in (begin, instr, separate, text, end):
        run._r.append(el)


# --- nomor halaman di footer ---
footer = doc.sections[0].footer
fp = footer.paragraphs[0]
fp.alignment = WD_ALIGN_PARAGRAPH.CENTER
field(fp, " PAGE ")


def p(text="", align=None, italic=False, size=None, space_after=None):
    par = doc.add_paragraph()
    if align is not None:
        par.alignment = align
    run = par.add_run(text)
    run.italic = italic
    if size:
        run.font.size = Pt(size)
    if space_after is not None:
        par.paragraph_format.space_after = Pt(space_after)
    return par


def h1(text):
    par = doc.add_paragraph(style="Heading 1")
    par.add_run(text)
    par.paragraph_format.page_break_before = True
    return par


def h2(text):
    par = doc.add_paragraph(style="Heading 2")
    par.add_run(text)
    return par


def bullet(text):
    par = doc.add_paragraph(style="List Bullet")
    par.add_run(text)
    return par


def caption(text, above=False):
    par = p(text, WD_ALIGN_PARAGRAPH.CENTER, italic=True, size=10, space_after=4)
    if not above:
        par.paragraph_format.space_before = Pt(4)
    return par


def shade(cell, hexcolor):
    tcPr = cell._tc.get_or_add_tcPr()
    shd = OxmlElement("w:shd")
    shd.set(qn("w:val"), "clear")
    shd.set(qn("w:fill"), hexcolor)
    tcPr.append(shd)


def table(headers, rows, widths=None, font_size=10):
    t = doc.add_table(rows=1, cols=len(headers))
    t.style = "Table Grid"
    t.alignment = WD_TABLE_ALIGNMENT.CENTER
    hdr = t.rows[0].cells
    for i, head in enumerate(headers):
        hdr[i].text = ""
        par = hdr[i].paragraphs[0]
        run = par.add_run(str(head))
        run.bold = True
        run.font.size = Pt(font_size)
        shade(hdr[i], "E8E6DE")
    for row in rows:
        cells = t.add_row().cells
        for i, val in enumerate(row):
            cells[i].text = ""
            par = cells[i].paragraphs[0]
            par.paragraph_format.line_spacing = 1.0
            run = par.add_run(str(val))
            run.font.size = Pt(font_size)
    if widths:
        for r in t.rows:
            for i, w in enumerate(widths):
                r.cells[i].width = Cm(w)
    doc.add_paragraph().paragraph_format.space_after = Pt(2)
    return t


def image(path, width_cm=15.5):
    par = doc.add_paragraph()
    par.alignment = WD_ALIGN_PARAGRAPH.CENTER
    par.add_run().add_picture(path, width=Cm(width_cm))
    return par


# ======================= SAMPUL =======================
p("LAPORAN PROJEK AKHIR STRUKTUR DATA", WD_ALIGN_PARAGRAPH.CENTER, size=14, space_after=18)
p("APLIKASI PENGELOLAAN DATA PARKIR KAMPUS", WD_ALIGN_PARAGRAPH.CENTER, size=20, space_after=6)
p("MENGGUNAKAN STRUKTUR DATA DAN ANTARMUKA QT", WD_ALIGN_PARAGRAPH.CENTER, size=20, space_after=30)
p("Disusun sebagai pemenuhan tugas akhir mata kuliah Struktur Data", WD_ALIGN_PARAGRAPH.CENTER, size=11)
p("Tahun Akademik 2025/2026", WD_ALIGN_PARAGRAPH.CENTER, size=11, space_after=30)

table(
    ["Keterangan", "Isi"],
    [
        ["Nama kelompok", "[diisi sesuai kelompok]"],
        ["NIM anggota", "[diisi sesuai kelompok]"],
        ["Program studi", "[diisi sesuai program studi]"],
        ["Fakultas", "[diisi sesuai fakultas]"],
        ["Universitas", "[diisi sesuai universitas]"],
        ["Dosen pengampu", "[diisi sesuai dosen pengampu]"],
        ["Batas pengumpulan", "18 Desember 2026"],
    ],
    widths=[5, 11],
    font_size=11,
)

p("\n\n", WD_ALIGN_PARAGRAPH.CENTER)
p("2026", WD_ALIGN_PARAGRAPH.CENTER, size=14)

# ======================= KATA PENGANTAR =======================
doc.add_paragraph().add_run().add_break(WD_BREAK.PAGE)
h1("KATA PENGANTAR")
p("Laporan ini menyertakan program yang dibangun untuk tugas akhir Struktur Data. Isinya menjelaskan alur kerja aplikasi, pilihan struktur data, dan hasil uji coba yang dijalankan pada mesin lokal. Laporan dan program dibuat bersama supaya setiap tombol di antarmuka dapat ditelusur kembali ke kode yang menjalankannya.")
p("Kami mengucapkan terima kasih kepada dosen pengampu yang memberikan ketentuan tugas, kepada rekan satu kelompok yang menyelesaikan bagian masing-masing, dan kepada siapa pun yang mencoba aplikasi ini dan memberi masukan. Catatan mengenai perubahan pada data kendaraan sengaja dipertahankan di laporan supaya pembaca dapat mengikuti alasan di balik pilihan field tersebut.")
p("Laporan ini masih memiliki bagian yang perlu dilengkapi sebelum dikumpulkan, terutama nama, NIM, identitas kelompok, dan identitas dosen. Bagian tersebut ditandai dengan tanda kurung siku pada sampul dan pada daftar pembagian tugas.")

# ======================= DAFTAR ISI =======================
doc.add_paragraph().add_run().add_break(WD_BREAK.PAGE)
h1("DAFTAR ISI")
toc = doc.add_paragraph()
field(toc, 'TOC \\o "1-3" \\h \\z \\u')
p("(Klik kanan pada daftar ini dan pilih Update Field jika nomor halaman belum tampil.)", italic=True, size=10)

# ======================= BAB I =======================
h1("BAB I  PENDAHULUAN")

h2("1.1  Latar Belakang")
p("Area parkir kampus mencatat kendaraan yang masuk dan keluar setiap hari. Di pos jaga, catatan masih berupa kertas dan sebagian dipindahkan ke spreadsheet. Petugas mengalami kesulitan ketika harus mencari satu kendaraan, merapikan urutan plat, atau menjelaskan rute ke gedung lain.")
p("Proyek ini menguji apakah struktur data yang dipelajari di kelas dapat dipakai untuk pekerjaan di pos parkir. Aplikasi desktop dibangun dengan C++ dan Qt Widgets. Data minimal tiga puluh kendaraan disimpan dalam Array dan Linked List buatan sendiri, lalu ditulis ke berkas CSV. Tombol di antarmuka menjalankan operasi struktur data yang sama dengan yang dijelaskan di laporan ini.")

h2("1.2  Rumusan Masalah")
for t in [
    "Bagaimana menyimpan minimal tiga puluh data kendaraan dengan Array dan Linked List serta menuliskannya ke berkas?",
    "Bagaimana mengurutkan dan mencari plat kendaraan dengan Merge Sort, Binary Search, dan Binary Search Tree?",
    "Bagaimana memodelkan jarak antargedung dengan Graph dan mencari rute terpendek memakai Dijkstra serta binary heap?",
    "Bagaimana menyediakan pembatalan perubahan dan antrean kendaraan dengan Stack dan Queue?",
    "Bagaimana menyajikan seluruh operasi tersebut di Qt Widgets sehingga petugas dapat memakainya tanpa melihat kode?",
]:
    bullet(t)

h2("1.3  Tujuan")
for t in [
    "Menyusun penyimpanan data kendaraan dengan Array dan Linked List serta operasi simpan dan muat berkas CSV.",
    "Menerapkan Merge Sort, Binary Search, dan Binary Search Tree untuk pengurutan dan pencarian plat.",
    "Menerapkan Graph berbentuk Adjacency List, Dijkstra, dan heap untuk rute antargedung dan peringkat durasi parkir.",
    "Menerapkan Stack untuk undo dan Queue untuk antrean kendaraan.",
    "Menghubungkan setiap operasi ke halaman, tabel, form, dan tombol Qt Widgets yang dapat diuji.",
]:
    bullet(t)

h2("1.4  Manfaat")
p("Bagi mahasiswa, proyek ini menghubungkan teori struktur data dengan program yang dapat dijalankan. Bagi petugas, aplikasi menyediakan pencarian dan pengurutan data tanpa perlu membuka kode. Bagi penguji, setiap operasi dapat dicek langsung lewat tombol dan hasil yang tampil di tabel.")

h2("1.5  Pembagian Tugas")
caption("Tabel 1.1  Pembagian tugas kelompok", above=True)
table(
    ["No", "Anggota", "Bagian program", "Bagian laporan"],
    [
        ["1", "Ketua & Data\n[nama belum diisi]", "Array, Linked List, simpan/muat berkas, tiga puluh data, penggabungan modul", "Latar belakang, rumusan masalah, tujuan"],
        ["2", "Alan Fata", "Merge Sort, Binary Search, BST", "Teori sorting dan searching"],
        ["3", "Graph\n[nama belum diisi]", "Adjacency List, Dijkstra, heap, rute, peringkat durasi", "Teori graph dan heap"],
        ["4", "GUI Qt\n[nama belum diisi]", "Seluruh halaman, tabel, form, tombol, validasi input", "Flowchart dan screenshot"],
        ["5", "Stack, Queue & Dokumentasi\n[nama belum diisi]", "Undo, antrean, pengujian, penggabungan laporan, koordinasi video", "Teori stack dan queue, analisis, kesimpulan"],
    ],
    widths=[1, 3.6, 6.2, 5.2],
    font_size=9,
)
p("Nama dan NIM empat anggota belum diberikan saat laporan ini disusun. Kolom tersebut perlu diisi sebelum berkas dikumpulkan.", italic=True, size=10)

# ======================= BAB II =======================
h1("BAB II  LANDASAN TEORI")

h2("2.1  Array")
p("Array menyimpan elemen pada indeks yang berurutan. Program memakai array penunjuk berkapasitas 120 untuk mengakses data berdasarkan posisi. Indeks ini dipakai oleh Merge Sort dan Binary Search, sehingga kedua operasi bekerja langsung pada susunan yang sama.")

h2("2.2  Linked List")
p("Linked List menyusun data sebagai simpul yang saling menunjuk. Program menambah simpul di akhir senarai, sehingga urutan sisipan tetap terjaga. Urutan inilah yang tampil di tabel DATA KENDARAAN dan dipakai saat menyimpan berkas.")

h2("2.3  Berkas CSV")
p("Berkas CSV menyimpan satu baris untuk setiap kendaraan dan memisahkan field dengan titik koma. Baris pertama berisi nama field. Saat aplikasi dibuka, data dibaca dari berkas; saat tombol SIMPAN CSV ditekan, seluruh keadaan tabel ditulis kembali.")

h2("2.4  Merge Sort")
p("Merge Sort membagi array menjadi dua bagian sampai tiap bagian berisi satu elemen, lalu menggabungkannya kembali berdasarkan plat kendaraan. Waktu yang dibutuhkan O(n log n) untuk semua kasus. Metode ini dipilih karena tugas melarang Bubble Sort.")

h2("2.5  Binary Search")
p("Binary Search membandingkan kunci dengan elemen tengah dan membuang setengah rentang yang tidak mungkin berisi kunci. Waktinya O(log n), tetapi hanya berlaku pada data yang sudah terurut. Tombol BINARY SEARCH karena itu mengharuskan tombol SORTIR PLAT ditekan lebih dulu.")

h2("2.6  Binary Search Tree")
p("Binary Search Tree dibangun dari plat yang sudah diurutkan dengan mengambil elemen tengah sebagai akar. Cara ini menghasilkan pohon yang seimbang, dengan tinggi sekitar log2 n. Pencarian di BST berbanding lurus dengan tinggi pohon tersebut.")

h2("2.7  Graph dan Adjacency List")
p("Graph memodelkan gedung sebagai simpul dan jalan antargedung sebagai sisi berbobot jarak dalam meter. Adjacency List menyimpan daftar tetangga untuk setiap gedung. Enam gedung A sampai F dihubungkan oleh sembilan sisi tak berarah.")

h2("2.8  Dijkstra dan Heap")
p("Dijkstra mencari rute terpendek dengan menyimpan jarak sementara ke setiap simpul dan memperbaruinya melalui tetangga yang belum dikunjungi. Simpul dengan jarak terkecil diambil dari binary heap. Program menulis heap ini sendiri, dengan operasi sisip dan ambil minimum berbanding lurus dengan log jumlah simpul.")
p("Heap maksimum dipakai untuk menyusun peringkat durasi parkir. Proses heapify memakan O(n), dan pengambilan seluruh elemen memakan O(n log n).")

h2("2.9  Stack dan Queue")
p("Stack menyimpan salinan keadaan tabel sebelum perubahan dilakukan. Tombol UNDO mengambil keadaan terakhir dari stack dan mengembalikannya ke Array dan Linked List. Queue menyimpan plat kendaraan yang menunggu dilayani dengan prinsip masuk pertama, keluar pertama.")

h2("2.10  Qt Widgets")
p("Qt Widgets menyediakan kelas untuk jendela utama, tabel, kolom isian, kombo, dan tombol. Sinyal dari widget disambung ke slot di kode C++, sehingga perubahan pada struktur data langsung terlihat di layar. Antarmuka memakai stylesheet Qt untuk mengatur warna, jarak, dan tipografi secara terpusat.")

# ======================= BAB III =======================
h1("BAB III  METODOLOGI")

h2("3.1  Metode Pengembangan")
p("Pengembangan mengikuti siklus kecil: menetapkan kebutuhan dari berkas tugas, menulis struktur data, menyambungkan operasi ke widget, membangun program dengan CMake, lalu menguji lewat otomasi antarmuka. Setiap siklus menghasilkan versi yang dapat dijalankan, sehingga kesalahan dapat ditemukan lebih awal.")

h2("3.2  Alat dan Bahan")
caption("Tabel 3.1  Alat dan bahan", above=True)
table(
    ["Keperluan", "Alat yang dipakai"],
    [
        ["Bahasa", "C++20"],
        ["Antarmuka", "Qt 6.11.2 Widgets"],
        ["Kompilator", "MinGW-w64 UCRT64 g++ 16.2.0"],
        ["Pembangun proyek", "CMake 3.30.5 dan Ninja 1.12.1"],
        ["Editor", "Visual Studio Code"],
        ["Pengujian antarmuka", "PowerShell UIAutomation dan tangkapan layar"],
        ["Pembuatan flowchart", "Python dan Matplotlib"],
        ["Sistem operasi", "Windows 11"],
    ],
    widths=[4.5, 11.5],
    font_size=10,
)

h2("3.3  Desain Data")
p("Setiap kendaraan memiliki sebelas field: ID, plat, nama, kategori warna, merek, jenis, gedung, slot, jam masuk, durasi parkir dalam menit, dan status. Kategori warna dipilih dari dua belas pilihan dan ditampilkan sebagai kotak warna kecil di tabel. Merek kendaraan memakai ejaan baku merek dan memuat pilihan seperti Toyota, Honda, dan Mitsubishi. Durasi parkir menggantikan IPK sebagai dasar peringkat setelah field tersebut dihapus dari kebutuhan.")

h2("3.4  Desain Antarmuka")
p("Aplikasi terdiri dari lima halaman: PAPAN LIVE, DATA KENDARAAN, ANTREAN & UNDO, RUTE GEDUNG, dan PERINGKAT DURASI. Papan live menampilkan delapan baris terakhir dengan efek FlapDelegate. Halaman data memuat tabel lengkap, form validasi, tombol sortir, pencarian, simpan, dan muat. Halaman rute menampilkan daftar ketetanggaan dan hasil Dijkstra. Halaman peringkat menampilkan hasil heap dan statistik BST.")

h2("3.5  Tahapan Pengujian")
p("Pengujian dilakukan dengan menjalankan executable, mengisi form lewat otomasi antarmuka, menekan tombol, lalu membaca status dan tangkapan layar. Data uji berasal dari tiga puluh baris bawaan. Setelah pengujian, berkas data dikembalikan ke keadaan awal supaya jumlah data tetap tiga puluh.")

h2("3.6  Alur Program")
caption("Gambar 3.1  Alur kerja aplikasi pengelolaan parkir", above=True)
image(ROOT + r"\docs\flowchart.png", 13.5)
caption("Gambar 3.1  Alur kerja aplikasi pengelolaan parkir (lanjutan)")

# ======================= BAB IV =======================
h1("BAB IV  HASIL DAN PEMBAHASAN")

h2("4.1  Implementasi Struktur Data")
caption("Tabel 4.1  Pemetaan kebutuhan ke struktur data", above=True)
table(
    ["Kebutuhan", "Struktur data", "Fungsi dalam kode"],
    [
        ["Penyimpanan tiga puluh data", "Array dan Linked List", "add, remove, insertionOrder"],
        ["Simpan dan muat berkas", "CSV", "save, load"],
        ["Pengurutan plat", "Merge Sort", "mergeSort"],
        ["Pencarian plat", "Binary Search dan BST", "binarySearch, bstSearch"],
        ["Rute antargedung", "Graph, Adjacency List", "adjacency, shortestPath"],
        ["Peringkat durasi", "Heap maksimum", "durationRanking"],
        ["Pembatalan perubahan", "Stack", "pushUndo, undo"],
        ["Antrean kendaraan", "Queue", "enqueueVehicle, dequeueVehicle"],
    ],
    widths=[4.6, 4.4, 7],
    font_size=9,
)

h2("4.2  Tampilan Aplikasi")
caption("Gambar 4.1  Halaman papan live", above=True)
image(ROOT + r"\screenshot\01-papan.png")
caption("Gambar 4.1  Halaman papan live menampilkan delapan baris terakhir")

caption("Gambar 4.2  Halaman data kendaraan", above=True)
image(ROOT + r"\screenshot\02-data.png")
caption("Gambar 4.2  Halaman data kendaraan dengan kolom warna, merek, dan durasi")

caption("Gambar 4.3  Halaman antrean dan undo", above=True)
image(ROOT + r"\screenshot\03-antrean.png")
caption("Gambar 4.3  Halaman antrean dan undo")

caption("Gambar 4.4  Halaman rute gedung", above=True)
image(ROOT + r"\screenshot\04-rute.png")
caption("Gambar 4.4  Halaman rute gedung dengan daftar ketetanggaan")

caption("Gambar 4.5  Halaman peringkat durasi", above=True)
image(ROOT + r"\screenshot\05-peringkat.png")
caption("Gambar 4.5  Halaman peringkat durasi dengan swatch warna kendaraan")

h2("4.3  Hasil Uji Coba")
caption("Tabel 4.2  Hasil uji coba fungsi", above=True)
table(
    ["No", "Uji coba", "Hasil"],
    [
        ["1", "Muat tiga puluh data dari CSV", "Berhasil; penanda TERISI dan DATA menampilkan 30"],
        ["2", "Tambah kendaraan B 9999 ZZZ, warna Ungu, merek Mitsubishi", "Berhasil; ID K-031 muncul di tabel"],
        ["3", "Validasi plat salah", "Ditolak; pesan menyebut contoh plat"],
        ["4", "Plat duplikat", "Ditolak; pesan Plat kendaraan sudah terdaftar"],
        ["5", "Sortir plat dengan Merge Sort", "Berhasil; tabel terurut menurut plat"],
        ["6", "Binary Search dan BST Search", "Berhasil; baris yang cocok ditampilkan"],
        ["7", "Rute A ke D dengan Dijkstra", "Berhasil; A - B - C - D, 1000 meter"],
        ["8", "Peringkat durasi dengan heap", "Berhasil; durasi 999 menit menjadi peringkat 1"],
        ["9", "Undo setelah penambahan", "Berhasil; jumlah data kembali ke 30"],
        ["10", "Simpan dan muat CSV", "Berhasil; sepuluh field terbaca kembali"],
    ],
    widths=[1, 7.6, 7.4],
    font_size=9,
)

h2("4.4  Analisis Kompleksitas")
caption("Tabel 4.3  Kompleksitas operasi utama", above=True)
table(
    ["Operasi", "Kompleksitas", "Keterangan"],
    [
        ["Tambah data", "O(n)", "Mencari duplikat dan menyisip di akhir senarai"],
        ["Hapus data", "O(n)", "Menelusuri senarai dan merapikan array"],
        ["Merge Sort", "O(n log n)", "Semua kasus"],
        ["Binary Search", "O(log n)", "Data harus terurut"],
        ["Pencarian BST", "O(log n)", "Pohon dibangun seimbang"],
        ["Dijkstra", "O((V + E) log V)", "Enam simpul, sembilan sisi"],
        ["Heapify peringkat", "O(n)", "Dibangun dari seluruh data"],
        ["Undo", "O(n)", "Menyalin keadaan ke stack"],
    ],
    widths=[4, 4.2, 7.8],
    font_size=9,
)

h2("4.5  Pembahasan")
p("Program berhasil dibangun dengan CMake dan dijalankan pada Windows. Tangkapan layar menunjukkan kelima halaman berfungsi. Tombol pada antarmuka memanggil fungsi struktur data yang bersesuaian, dan hasilnya langsung terlihat di tabel.")
p("Field NIM dan IPK dihapus menyusul permintaan tambahan. Keduanya tidak dipakai dalam logika parkir, sehingga penyimpanan menjadi lebih ringkas. Kategori warna kendaraan ditambahkan sebagai field baru dan ditampilkan dengan kotak warna. Merek kendaraan juga ditambahkan agar petugas dapat membedakan kendaraan yang platnya mirip. Peringkat yang sebelumnya berbasis IPK kini memakai durasi parkir, sehingga heap tetap memiliki peran yang jelas.")
p("Salah satu kendala yang ditemukan adalah urutan hasil heap yang mulanya menaik. Setelah hasil diurutkan ulang sebelum ditampilkan, durasi terbesar muncul di peringkat pertama. Kendala lain adalah ID yang terpotong pada tabel peringkat; hal itu diatasi dengan lebar kolom minimum yang sama untuk semua tabel.")

# ======================= BAB V =======================
h1("BAB V  PENUTUP")

h2("5.1  Kesimpulan")
p("Aplikasi pengelolaan data parkir kampus berhasil dibangun dengan C++20 dan Qt Widgets. Tiga puluh data kendaraan dapat disimpan, dibaca, diurutkan, dicari, dan dibatalkan perubahannya melalui tombol yang tersedia. Graph memodelkan jarak enam gedung dan Dijkstra menghasilkan rute terpendek. Heap menyusun peringkat durasi parkir, sementara Stack dan Queue menangani undo serta antrean.")
p("Kategori warna dan merek kendaraan menjadi field tambahan yang tampil di form dan tabel. Penghapusan NIM dan IPK tidak mengganggu alur kerja aplikasi karena kedua field tersebut tidak dipakai dalam perhitungan.")

h2("5.2  Saran")
p("Validasi plat masih memakai pola sederhana dan belum mengenali semua format plat di wilayah setempat. Penyimpanan masih bergantung pada satu berkas CSV, sehingga belum ada perlindungan jika berkas terhapus. Video presentasi masih berupa naskah di Lampiran D dan perlu direkam sebelum dikumpulkan.")

# ======================= DAFTAR PUSTAKA =======================
h1("DAFTAR PUSTAKA")
p("Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022). Introduction to algorithms (4th ed.). MIT Press.", space_after=8)
p("ISO/IEC 14882:2020. (2020). Programming languages — C++ (Standard No. ISO/IEC 14882:2020). International Organization for Standardization.", space_after=8)
p("Qt Company. (2026). Qt 6 Widgets documentation. https://doc.qt.io/qt-6/widgets.html", space_after=8)
p("Sedgewick, R., & Wayne, K. (2011). Algorithms (4th ed.). Addison-Wesley.", space_after=8)

# ======================= LAMPIRAN =======================
h1("LAMPIRAN A  CUPLIKAN KODE SUMBER")
p("Berikut cuplikan struktur data kendaraan dan dua operasi utama.", italic=True, size=10)
code = """struct Vehicle
{
    QString id;
    QString plate;
    QString owner;
    QString color;
    QString brand;
    QString kind;
    QString building;
    int slot = 0;
    QString entry;
    int minutes = 0;
    QString status;
};

void ParkingStore::mergeSort()
{
    if (m_sorted || m_count < 2) return;
    Vehicle *tmp[CAPACITY]{};
    mergeSort(m_slots, 0, m_count - 1, tmp);
    m_sorted = true;
}

QVector<QString> ParkingStore::shortestPath(const QString &from,
                                            const QString &to,
                                            int *totalMeters)
{
    QHash<QString, int> dist;
    QHash<QString, QString> prev;
    QHash<QString, bool> visited;
    for (const QString &b : buildings()) dist[b] = 1000000000;
    dist[from] = 0;
    QVector<Item> heap;
    heap.append({0, from});
    while (!heap.isEmpty())
    {
        Item cur = pop();
        if (visited.value(cur.node, false)) continue;
        visited[cur.node] = true;
        if (cur.node == to) break;
        for (const Edge &e : adjacency(cur.node))
        {
            int nd = cur.d + e.meters;
            if (nd < dist.value(e.to, 1000000000))
            {
                dist[e.to] = nd;
                prev[e.to] = cur.node;
                push({nd, e.to});
            }
        }
    }
    ...
}"""
cp = doc.add_paragraph()
run = cp.add_run(code)
run.font.name = "Consolas"
run.font.size = Pt(9)
cp.paragraph_format.line_spacing = 1.0

h1("LAMPIRAN B  CONTOH DATA UJI")
caption("Tabel B.1  Contoh enam baris data kendaraan", above=True)
table(
    ["ID", "Plat", "Nama", "Warna", "Merek", "Gedung", "Slot", "Durasi"],
    [
        ["K-001", "B 1234 ABC", "Rizky Pratama", "Hitam", "Toyota", "A", "3", "45"],
        ["K-002", "D 4521 KLM", "Nadia Putri", "Putih", "Honda", "B", "7", "82"],
        ["K-003", "AB 9876 XYZ", "Fajar Ramadhan", "Silver", "Suzuki", "C", "12", "119"],
        ["K-004", "F 3344 BCD", "Siti Aisyah", "Abu-abu", "Daihatsu", "D", "5", "156"],
        ["K-005", "L 7788 MNO", "Dimas Saputra", "Merah", "Vespa", "E", "18", "193"],
        ["K-006", "T 2211 PQR", "Ayu Lestari", "Biru", "Nissan", "F", "9", "230"],
    ],
    widths=[1.7, 2.8, 3, 1.9, 2.2, 1.8, 1.2, 1.9],
    font_size=9,
)
p("Berkas lengkap terdapat pada data/parkir.csv dan berisi tiga puluh baris.", italic=True, size=10)

h1("LAMPIRAN C  DAFTAR TANGKAPAN LAYAR")
for t in [
    "01-papan.png — papan live delapan baris terakhir",
    "02-data.png — tabel data dan form kendaraan",
    "03-antrean.png — antrean dan undo",
    "04-rute.png — rute antargedung",
    "05-peringkat.png — peringkat durasi",
    "13-tambah-warna.png — hasil penambahan dengan warna Ungu dan merek Mitsubishi",
    "15-peringkat-durasi.png — peringkat dengan durasi 999 menit di posisi pertama",
    "06-kode-core.png — cuplikan kode struktur data",
    "07-kode-dijkstra.png — cuplikan kode Dijkstra",
]:
    bullet(t)

h1("LAMPIRAN D  NASKAH VIDEO PRESENTASI")
p("Naskah ini dipakai sebagai bahan koordinasi pembuatan video. Durasi target tiga sampai lima menit.", italic=True, size=10)
table(
    ["Bagian", "Penyaji", "Isi"],
    [
        ["Pembukaan", "Ketua", "Menjelaskan latar belakang dan tujuan aplikasi parkir kampus"],
        ["Struktur data", "Ketua", "Mendemokan Array, Linked List, dan penyimpanan CSV"],
        ["Sorting dan searching", "Alan Fata", "Menekan sortir, Binary Search, dan BST Search"],
        ["Graph dan heap", "Anggota graf", "Menunjukkan rute A - D dan peringkat durasi"],
        ["Antarmuka", "Anggota GUI", "Menunjukkan lima halaman dan validasi form"],
        ["Stack, queue, penutup", "Anggota dokumentasi", "Mendemokan undo, antrean, dan menyampaikan kesimpulan"],
    ],
    widths=[3.4, 3.4, 9.2],
    font_size=9,
)

doc.save(OUT)
print("tersimpan:", OUT)
