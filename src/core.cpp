#include "core.h"

#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <algorithm>

ParkingStore::ParkingStore() = default;

ParkingStore::~ParkingStore()
{
    clear();
}

void ParkingStore::clearBst(BstNode *node)
{
    if (!node) return;
    clearBst(node->left);
    clearBst(node->right);
    delete node;
}

void ParkingStore::clear()
{
    clearBst(m_root);
    m_root = nullptr;

    ListNode *node = m_head;
    while (node)
    {
        ListNode *next = node->next;
        delete node->value;
        delete node;
        node = next;
    }
    m_head = nullptr;

    for (int i = 0; i < m_count; ++i) m_slots[i] = nullptr;
    m_count = 0;
    m_sorted = false;
}

bool ParkingStore::add(const Vehicle &v, QString *error)
{
    if (m_count >= CAPACITY)
    {
        if (error) *error = "Kapasitas papan penuh.";
        return false;
    }
    if (findById(v.id))
    {
        if (error) *error = "ID sudah terpakai.";
        return false;
    }
    for (int i = 0; i < m_count; ++i)
    {
        if (m_slots[i]->plate.compare(v.plate, Qt::CaseInsensitive) == 0)
        {
            if (error) *error = "Plat kendaraan sudah terdaftar.";
            return false;
        }
    }

    Vehicle *copy = new Vehicle(v);
    ListNode *node = new ListNode{copy, nullptr};
    if (!m_head)
    {
        m_head = node;
    }
    else
    {
        ListNode *tail = m_head;
        while (tail->next) tail = tail->next;
        tail->next = node;
    }

    m_slots[m_count++] = copy;
    if (m_sorted && m_count > 1)
    {
        // Array sedang terurut: susipkan data baru pada posisi yang benar
        // agar urutan tetap terpelihara setelah penambahan.
        Vehicle *tmp[CAPACITY]{};
        mergeSort(m_slots, 0, m_count - 1, tmp);
    }
    else
    {
        m_sorted = false;
    }
    rebuildBst();
    return true;
}

bool ParkingStore::remove(const QString &id, QString *error)
{
    ListNode *prev = nullptr;
    ListNode *cur = m_head;
    while (cur && cur->value->id != id)
    {
        prev = cur;
        cur = cur->next;
    }
    if (!cur)
    {
        if (error) *error = "Data tidak ditemukan.";
        return false;
    }

    Vehicle *victim = cur->value;
    if (prev) prev->next = cur->next;
    else m_head = cur->next;
    delete cur;

    for (int i = 0; i < m_count; ++i)
    {
        if (m_slots[i] == victim)
        {
            for (int j = i; j < m_count - 1; ++j) m_slots[j] = m_slots[j + 1];
            m_slots[m_count - 1] = nullptr;
            --m_count;
            break;
        }
    }
    delete victim;
    if (m_sorted && m_count > 1)
    {
        Vehicle *tmp[CAPACITY]{};
        mergeSort(m_slots, 0, m_count - 1, tmp);
    }
    else
    {
        m_sorted = false;
    }
    rebuildBst();
    return true;
}

Vehicle *ParkingStore::findById(const QString &id) const
{
    for (int i = 0; i < m_count; ++i)
        if (m_slots[i]->id == id) return m_slots[i];
    return nullptr;
}

QVector<Vehicle> ParkingStore::insertionOrder() const
{
    QVector<Vehicle> out;
    out.reserve(m_count);
    for (ListNode *n = m_head; n; n = n->next) out.append(*n->value);
    return out;
}

QVector<Vehicle> ParkingStore::snapshot() const
{
    return insertionOrder();
}

QVector<Vehicle> ParkingStore::arrayOrder() const
{
    QVector<Vehicle> out;
    out.reserve(m_count);
    for (int i = 0; i < m_count; ++i) out.append(*m_slots[i]);
    return out;
}

QVector<Vehicle> ParkingStore::displayRows() const
{
    return m_sorted ? arrayOrder() : insertionOrder();
}

void ParkingStore::restore(const QVector<Vehicle> &rows, bool sorted)
{
    clear();
    for (const Vehicle &v : rows) add(v);
    if (sorted) mergeSort();
}

void ParkingStore::merge(Vehicle **a, int left, int mid, int right, Vehicle **tmp)
{
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right)
    {
        if (a[i]->plate.compare(a[j]->plate, Qt::CaseInsensitive) <= 0)
            tmp[k++] = a[i++];
        else
            tmp[k++] = a[j++];
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= right) tmp[k++] = a[j++];
    for (int p = left; p <= right; ++p) a[p] = tmp[p];
}

void ParkingStore::mergeSort(Vehicle **a, int left, int right, Vehicle **tmp)
{
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(a, left, mid, tmp);
    mergeSort(a, mid + 1, right, tmp);
    merge(a, left, mid, right, tmp);
}

void ParkingStore::mergeSort()
{
    if (m_sorted || m_count < 2)
    {
        m_sorted = true;
        return;
    }
    Vehicle *tmp[CAPACITY]{};
    mergeSort(m_slots, 0, m_count - 1, tmp);
    m_sorted = true;
}

Vehicle *ParkingStore::binarySearch(const QString &plate) const
{
    int lo = 0, hi = m_count - 1;
    while (lo <= hi)
    {
        int mid = lo + (hi - lo) / 2;
        int c = m_slots[mid]->plate.compare(plate, Qt::CaseInsensitive);
        if (c == 0) return m_slots[mid];
        if (c < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    return nullptr;
}

ParkingStore::BstNode *ParkingStore::buildBst(Vehicle **sorted, int left, int right)
{
    if (left > right) return nullptr;
    int mid = left + (right - left) / 2;
    BstNode *node = new BstNode;
    node->value = sorted[mid];
    node->left = buildBst(sorted, left, mid - 1);
    node->right = buildBst(sorted, mid + 1, right);
    return node;
}

void ParkingStore::rebuildBst()
{
    clearBst(m_root);
    m_root = nullptr;
    if (m_count == 0) return;

    // BST selalu dibangun dari salinan yang sudah terurut menurut plat.
    // Array m_slots tidak diubah di sini supaya urutan sisipan tetap utuh
    // sampai pengguna menekan tombol SORTIR.
    Vehicle *sorted[CAPACITY]{};
    for (int i = 0; i < m_count; ++i) sorted[i] = m_slots[i];
    if (m_count > 1)
    {
        Vehicle *tmp[CAPACITY]{};
        mergeSort(sorted, 0, m_count - 1, tmp);
    }
    m_root = buildBst(sorted, 0, m_count - 1);
}

Vehicle *ParkingStore::bstSearch(BstNode *node, const QString &plate) const
{
    if (!node) return nullptr;
    int c = node->value->plate.compare(plate, Qt::CaseInsensitive);
    if (c == 0) return node->value;
    return c < 0 ? bstSearch(node->right, plate) : bstSearch(node->left, plate);
}

Vehicle *ParkingStore::bstSearch(const QString &plate) const
{
    return bstSearch(m_root, plate);
}

int ParkingStore::height(BstNode *node) const
{
    if (!node) return 0;
    return 1 + std::max(height(node->left), height(node->right));
}

int ParkingStore::nodes(BstNode *node) const
{
    if (!node) return 0;
    return 1 + nodes(node->left) + nodes(node->right);
}

int ParkingStore::bstHeight() const { return height(m_root); }
int ParkingStore::bstNodeCount() const { return nodes(m_root); }

bool ParkingStore::save(const QString &path, QString *error) const
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        if (error) *error = "Gagal menulis file: " + file.errorString();
        return false;
    }
    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << "id;plat;nama;warna;merek;jenis;gedung;slot;masuk;durasi;status\n";
    for (const Vehicle &v : insertionOrder())
    {
        out << v.id << ';' << v.plate << ';' << v.owner << ';' << v.color << ';'
            << v.brand << ';' << v.kind << ';' << v.building << ';'
            << QString::number(v.slot) << ';' << v.entry << ';'
            << QString::number(v.minutes) << ';' << v.status << '\n';
    }
    file.close();
    return true;
}

bool ParkingStore::load(const QString &path, QString *error)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        if (error) *error = "Gagal membaca file: " + file.errorString();
        return false;
    }
    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    QString line;
    int row = 0, ok = 0;
    QVector<Vehicle> rows;
    while (in.readLineInto(&line))
    {
        ++row;
        if (line.trimmed().isEmpty()) continue;
        if (row == 1 && line.startsWith("id;")) continue;
        const QStringList f = line.split(';');
        if (f.size() < 11) continue;
        Vehicle v;
        v.id = f[0].trimmed();
        v.plate = f[1].trimmed();
        v.owner = f[2].trimmed();
        v.color = f[3].trimmed();
        v.brand = f[4].trimmed();
        v.kind = f[5].trimmed();
        v.building = f[6].trimmed();
        v.slot = f[7].toInt();
        v.entry = f[8].trimmed();
        v.minutes = f[9].toInt();
        v.status = f[10].trimmed();
        if (v.id.isEmpty() || v.plate.isEmpty()) continue;
        rows.append(v);
        ++ok;
    }
    file.close();
    if (ok == 0)
    {
        if (error) *error = "File tidak berisi data yang valid.";
        return false;
    }
    restore(rows);
    return true;
}

QVector<Vehicle> ParkingStore::durationRanking() const
{
    QVector<Vehicle> heap = insertionOrder();
    const int n = heap.size();
    auto less = [](const Vehicle &a, const Vehicle &b) {
        if (a.minutes != b.minutes) return a.minutes < b.minutes;
        return a.plate.compare(b.plate) < 0;
    };
    auto siftDown = [&](int i) {
        while (true)
        {
            int best = i;
            int l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && less(heap[best], heap[l])) best = l;
            if (r < n && less(heap[best], heap[r])) best = r;
            if (best == i) break;
            std::swap(heap[i], heap[best]);
            i = best;
        }
    };
    for (int i = n / 2 - 1; i >= 0; --i) siftDown(i);
    for (int end = n - 1; end > 0; --end)
    {
        std::swap(heap[0], heap[end]);
        auto siftRange = [&](int i, int size) {
            while (true)
            {
                int best = i;
                int l = 2 * i + 1, r = 2 * i + 2;
                if (l < size && less(heap[best], heap[l])) best = l;
                if (r < size && less(heap[best], heap[r])) best = r;
                if (best == i) break;
                std::swap(heap[i], heap[best]);
                i = best;
            }
        };
        siftRange(0, end);
    }
    std::reverse(heap.begin(), heap.end());
    return heap;
}

QStringList ParkingStore::colorNames()
{
    return {"Hitam", "Putih", "Silver", "Abu-abu", "Merah", "Biru", "Hijau",
            "Kuning", "Oranye", "Coklat", "Ungu", "Pink"};
}

QStringList ParkingStore::brandNames()
{
    return {"Toyota", "Honda", "Mitsubishi", "Daihatsu", "Suzuki", "Nissan",
            "Hyundai", "Kia", "Wuling", "Yamaha", "Kawasaki", "Vespa"};
}

QVector<QString> ParkingStore::buildings()
{
    return {"A", "B", "C", "D", "E", "F"};
}

QVector<Edge> ParkingStore::adjacency(const QString &building)
{
    static const QHash<QString, QVector<Edge>> graph = {
        {"A", {{"B", 350}, {"C", 600}}},
        {"B", {{"A", 350}, {"C", 250}, {"D", 700}}},
        {"C", {{"A", 600}, {"B", 250}, {"D", 400}, {"E", 900}}},
        {"D", {{"B", 700}, {"C", 400}, {"E", 300}, {"F", 800}}},
        {"E", {{"C", 900}, {"D", 300}, {"F", 450}}},
        {"F", {{"D", 800}, {"E", 450}}}
    };
    return graph.value(building);
}

QVector<QString> ParkingStore::shortestPath(const QString &from, const QString &to, int *totalMeters)
{
    QVector<QString> result;
    if (totalMeters) *totalMeters = 0;
    if (from == to)
    {
        result.append(from);
        return result;
    }

    QHash<QString, int> dist;
    QHash<QString, QString> prev;
    QHash<QString, bool> visited;
    for (const QString &b : buildings()) dist[b] = 1000000000;
    dist[from] = 0;

    struct Item { int d; QString node; };
    QVector<Item> heap;
    heap.append({0, from});

    auto less = [](const Item &a, const Item &b) { return a.d < b.d; };
    auto siftDown = [&](int i) {
        const int n = heap.size();
        while (true)
        {
            int best = i;
            int l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && less(heap[l], heap[best])) best = l;
            if (r < n && less(heap[r], heap[best])) best = r;
            if (best == i) break;
            std::swap(heap[i], heap[best]);
            i = best;
        }
    };
    auto siftUp = [&](int i) {
        while (i > 0)
        {
            int p = (i - 1) / 2;
            if (!less(heap[i], heap[p])) break;
            std::swap(heap[i], heap[p]);
            i = p;
        }
    };
    auto push = [&](const Item &it) { heap.append(it); siftUp(heap.size() - 1); };
    auto pop = [&]() {
        Item top = heap[0];
        heap[0] = heap.last();
        heap.removeLast();
        if (!heap.isEmpty()) siftDown(0);
        return top;
    };

    while (!heap.isEmpty())
    {
        Item cur = pop();
        if (visited.value(cur.node, false)) continue;
        visited[cur.node] = true;
        if (cur.node == to) break;
        for (const Edge &e : adjacency(cur.node))
        {
            if (visited.value(e.to, false)) continue;
            int nd = cur.d + e.meters;
            if (nd < dist.value(e.to, 1000000000))
            {
                dist[e.to] = nd;
                prev[e.to] = cur.node;
                push({nd, e.to});
            }
        }
    }

    if (dist.value(to, 1000000000) >= 1000000000) return result;
    QString at = to;
    while (true)
    {
        result.prepend(at);
        if (at == from) break;
        at = prev.value(at);
        if (at.isEmpty()) return QVector<QString>{};
    }
    if (totalMeters) *totalMeters = dist[to];
    return result;
}
