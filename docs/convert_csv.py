import csv

src = r"C:\Users\ilham\AppData\Local\Temp\opencode\parkir-warna.csv"
dst = r"D:\pemda\parkir-qt\data\parkir.csv"
colors = ["Hitam", "Putih", "Silver", "Abu-abu", "Merah", "Biru",
          "Hijau", "Kuning", "Oranye", "Coklat", "Ungu", "Pink"]
car_brands = ["Toyota", "Honda", "Mitsubishi", "Daihatsu", "Suzuki",
              "Nissan", "Hyundai", "Kia", "Wuling"]
bike_brands = ["Honda", "Yamaha", "Suzuki", "Kawasaki", "Vespa"]

with open(src, encoding="utf-8") as f:
    rows = list(csv.DictReader(f, delimiter=";"))

with open(dst, "w", encoding="utf-8", newline="") as f:
    f.write("id;plat;nama;warna;merek;jenis;gedung;slot;masuk;durasi;status\n")
    for i, r in enumerate(rows):
        brands = bike_brands if r["jenis"] == "Motor" else car_brands
        f.write(";".join([
            r["id"], r["plat"], r["nama"], colors[i % len(colors)],
            brands[i % len(brands)], r["jenis"], r["gedung"], r["slot"],
            r["masuk"], r["durasi"], r["status"],
        ]) + "\n")

print("rows:", len(rows))
