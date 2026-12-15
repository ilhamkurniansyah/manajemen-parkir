import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Polygon

plt.rcParams["font.family"] = "DejaVu Sans"
plt.rcParams["font.size"] = 9

fig, ax = plt.subplots(figsize=(9, 13))
ax.set_xlim(0, 10)
ax.set_ylim(0, 16)
ax.axis("off")

INK = "#111418"
LINE = "#3A4149"
ACCENT = "#B98227"
LIGHT = "#F4F2EC"


def box(x, y, w, h, text, fill=LIGHT, edge=LINE, fontsize=9, weight="normal"):
    patch = FancyBboxPatch((x - w / 2, y - h / 2), w, h,
                           boxstyle="square,pad=0.02",
                           linewidth=1.4, edgecolor=edge, facecolor=fill)
    ax.add_patch(patch)
    ax.text(x, y, text, ha="center", va="center", fontsize=fontsize,
            color=INK, fontweight=weight, linespacing=1.35)
    return patch


def diamond(x, y, w, h, text):
    pts = [(x, y + h / 2), (x + w / 2, y), (x, y - h / 2), (x - w / 2, y)]
    ax.add_patch(Polygon(pts, closed=True, facecolor="#FBF6E9",
                         edgecolor=ACCENT, linewidth=1.4))
    ax.text(x, y, text, ha="center", va="center", fontsize=8.5, color=INK)


def arrow(x1, y1, x2, y2, label=None, dx=0):
    ax.annotate("", xy=(x2, y2), xytext=(x1, y1),
                arrowprops=dict(arrowstyle="-|>", color=LINE, lw=1.3,
                                shrinkA=0, shrinkB=0))
    if label:
        ax.text((x1 + x2) / 2 + dx, (y1 + y2) / 2, label,
                fontsize=8, color=INK, ha="center", va="center",
                bbox=dict(facecolor="white", edgecolor="none", pad=1.5))


box(5, 15.2, 3.0, 0.7, "MULAI", fontsize=10, weight="bold")
arrow(5, 14.85, 5, 14.4)
box(5, 14.0, 5.2, 0.7, "Muat data dari parkir.csv (30 kendaraan)")
arrow(5, 13.65, 5, 13.2)
box(5, 12.8, 4.4, 0.7, "Tampilkan papan dan tabel", fill="#EDEAE1")
arrow(5, 12.45, 5, 12.0)
diamond(5, 11.55, 5.6, 1.0, "Operasi yang dipilih pengguna")

items = [
    (8.2, 10.2, "Tambah / ubah / hapus\nValidasi form", 2.6),
    (5.0, 10.2, "Sortir Merge Sort\nBinary Search / BST", 2.9),
    (1.8, 10.2, "Antrean Queue\nUndo Stack", 2.5),
]
for x, y, text, w in items:
    arrow(5, 11.05, x, y + 0.55)
    box(x, y, w, 0.85, text, fontsize=8.2)

arrow(8.2, 9.78, 8.2, 9.15)
box(8.2, 8.75, 2.9, 0.7, "Simpan keadaan ke Stack")
arrow(8.2, 8.4, 8.2, 7.9)
box(8.2, 7.5, 3.0, 0.75, "Perbarui Array, Linked List, BST", fontsize=8.2)

arrow(5, 9.78, 5, 9.15)
box(5, 8.75, 3.5, 0.7, "Urutkan / cari plat", fontsize=8.5)
arrow(5, 8.4, 5, 7.9)
box(5, 7.5, 3.4, 0.75, "Tampilkan hasil di tabel", fontsize=8.2)

arrow(1.8, 9.78, 1.8, 9.15)
box(1.8, 8.75, 2.6, 0.7, "Enqueue / dequeue", fontsize=8.5)
arrow(1.8, 8.4, 1.8, 7.9)
box(1.8, 7.5, 2.8, 0.75, "Perbarui antrean", fontsize=8.2)

arrow(5, 7.12, 5, 6.6)
diamond(5, 6.1, 5.4, 1.0, "Hitung rute / peringkat?")
arrow(7.7, 6.1, 8.4, 6.1, "Ya")
arrow(2.3, 6.1, 1.6, 6.1, "Tidak")
box(8.5, 5.0, 2.7, 0.9, "Dijkstra + Heap\nGraph ketetanggaan", fontsize=8.2)
box(1.5, 5.0, 2.6, 0.9, "Heap maks durasi\nPeringkat", fontsize=8.2)
arrow(8.4, 5.65, 8.5, 5.45)
arrow(1.6, 5.65, 1.5, 5.45)

arrow(8.5, 4.55, 5, 3.9)
arrow(1.5, 4.55, 5, 3.9)
arrow(5, 6.6, 5, 3.9)
box(5, 3.5, 4.6, 0.75, "Simpan ke parkir.csv", fontsize=8.5)
arrow(5, 3.12, 5, 2.6)
diamond(5, 2.1, 4.0, 0.95, "Lanjut mengoperasikan?")
arrow(7.0, 2.1, 8.4, 2.1, "Ya", 0.35)
arrow(5, 1.62, 5, 1.15, "Tidak")
box(8.6, 2.1, 1.9, 0.6, "Kembali ke papan", fontsize=8)
arrow(8.4, 2.1, 7.65, 2.1)
box(5, 0.8, 2.4, 0.6, "SELESAI", weight="bold", fontsize=9)

ax.set_title("Alur kerja aplikasi pengelolaan parkir", fontsize=13,
             fontweight="bold", color=INK, pad=12)
fig.subplots_adjust(left=0.02, right=0.98, top=0.96, bottom=0.02)
fig.savefig("D:/pemda/parkir-qt/docs/flowchart.png", dpi=170,
            facecolor="white", bbox_inches="tight")
print("flowchart.png dibuat")
