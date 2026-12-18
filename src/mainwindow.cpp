#include "mainwindow.h"
#include "flaptable.h"

#include <QApplication>
#include <QFile>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGridLayout>
#include <QFrame>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QListWidget>
#include <QStackedWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QRegularExpression>
#include <QDateTime>
#include <QHash>
#include <QTimer>
#include <QMessageBox>
#include <QDir>
#include <QFileInfo>
#include <QCoreApplication>
#include <algorithm>

#ifndef DATA_PATH
#define DATA_PATH "data/parkir.csv"
#endif

namespace {

// Versi portabel: pakai CSV di sebelah exe kalau ada, supaya folder
// program bisa dipindah ke komputer lain tanpa mengubah path.
QString dataFilePath()
{
    const QString beside = QCoreApplication::applicationDirPath() + "/data/parkir.csv";
    if (QFileInfo::exists(beside)) return beside;
    return QStringLiteral(DATA_PATH);
}

QLabel *makeLabel(const QString &text, const QString &objectName = QString())
{
    QLabel *l = new QLabel(text);
    if (!objectName.isEmpty()) l->setObjectName(objectName);
    return l;
}

QPushButton *makeButton(const QString &text, const QString &objectName, const QString &tip = QString())
{
    QPushButton *b = new QPushButton(text);
    b->setObjectName(objectName);
    b->setCursor(Qt::PointingHandCursor);
    if (!tip.isEmpty()) b->setToolTip(tip);
    return b;
}

QLineEdit *makeField(const QString &placeholder)
{
    QLineEdit *e = new QLineEdit;
    e->setPlaceholderText(placeholder);
    e->setClearButtonEnabled(true);
    return e;
}

QComboBox *makeCombo(const QStringList &items)
{
    QComboBox *c = new QComboBox;
    c->addItems(items);
    c->setMinimumWidth(140);
    return c;
}

QStringList compactHeaders()
{
    return {"PLAT", "NAMA", "MEREK", "GEDUNG", "SLOT", "MASUK", "STATUS"};
}

QStringList fullHeaders()
{
    return {"ID", "PLAT", "NAMA", "WARNA", "MEREK", "JENIS", "GEDUNG", "SLOT", "MASUK", "DURASI", "STATUS"};
}

QString colorHex(const QString &name)
{
    static const QHash<QString, QString> swatch = {
        {"Hitam", "#2B2F34"}, {"Putih", "#EDEDE7"}, {"Silver", "#B9BEC2"},
        {"Abu-abu", "#7D868D"}, {"Merah", "#C8443A"}, {"Biru", "#3E74B8"},
        {"Hijau", "#3E8E5B"}, {"Kuning", "#E4C13C"}, {"Oranye", "#DD8329"},
        {"Coklat", "#7A5133"}, {"Ungu", "#8A5AA8"}, {"Pink", "#D97FA5"}
    };
    return swatch.value(name, "#6B7480");
}

QString cell(const Vehicle &v, const QString &header)
{
    if (header == "ID") return v.id;
    if (header == "PLAT") return v.plate;
    if (header == "NAMA") return v.owner;
    if (header == "WARNA") return v.color;
    if (header == "MEREK") return v.brand;
    if (header == "JENIS") return v.kind;
    if (header == "GEDUNG") return v.building;
    if (header == "SLOT") return QString::number(v.slot);
    if (header == "MASUK") return v.entry;
    if (header == "DURASI") return QString::number(v.minutes) + " mnt";
    if (header == "STATUS") return v.status;
    return QString();
}

void setCell(QTableWidget *table, int row, int col, const Vehicle &v, const QString &header)
{
    QTableWidgetItem *item = new QTableWidgetItem(cell(v, header));
    if (header == "WARNA") item->setData(Qt::UserRole, colorHex(v.color));
    item->setData(Qt::UserRole + 1, v.status);
    table->setItem(row, col, item);
}

void applyWidths(QTableWidget *table, const QStringList &headers)
{
    table->resizeColumnsToContents();
    for (int c = 0; c < headers.size(); ++c)
    {
        int minimum = 64;
        if (headers[c] == "PLAT") minimum = 108;
        else if (headers[c] == "NAMA") minimum = 132;
        else if (headers[c] == "WARNA") minimum = 78;
        else if (headers[c] == "MEREK") minimum = 88;
        else if (headers[c] == "ID") minimum = 82;
        else if (headers[c] == "NO") minimum = 44;
        else if (headers[c] == "JENIS") minimum = 62;
        else if (headers[c] == "GEDUNG") minimum = 68;
        else if (headers[c] == "STATUS") minimum = 74;
        else if (headers[c] == "MASUK") minimum = 64;
        else if (headers[c] == "SLOT") minimum = 50;
        else if (headers[c] == "DURASI") minimum = 72;
        if (table->columnWidth(c) < minimum) table->setColumnWidth(c, minimum);
        if (table->columnWidth(c) > minimum + 36) table->setColumnWidth(c, minimum + 36);
    }
    table->horizontalHeader()->setStretchLastSection(true);
}

} // namespace

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("PARKIR KAMPUS — Panel Operasional"));
    resize(1440, 900);
    buildUi();

    QString error;
    if (!m_store.load(dataFilePath(), &error))
        logLine("Data awal tidak dimuat: " + error);
    else
        logLine("Data awal dimuat: " + QString::number(m_store.size()) + " kendaraan.");

    m_clockTimer = new QTimer(this);
    connect(m_clockTimer, &QTimer::timeout, this, &MainWindow::tickClock);
    m_clockTimer->start(1000);
    tickClock();
    navigate(0);
}

void MainWindow::buildUi()
{
    QWidget *central = new QWidget(this);
    central->setObjectName("central");
    setCentralWidget(central);

    QVBoxLayout *root = new QVBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    QFrame *header = new QFrame;
    header->setObjectName("header");
    header->setFixedHeight(88);
    QHBoxLayout *h = new QHBoxLayout(header);
    h->setContentsMargins(28, 10, 28, 10);

    QVBoxLayout *titleBox = new QVBoxLayout;
    QLabel *title = makeLabel(QStringLiteral("PARKIR KAMPUS"), "appTitle");
    QLabel *sub = makeLabel(QStringLiteral("PANEL OPERASIONAL  /  DATA LOKAL CSV"), "appSub");
    titleBox->addWidget(title);
    titleBox->addWidget(sub);
    h->addLayout(titleBox);
    h->addStretch(1);

    QHBoxLayout *counters = new QHBoxLayout;
    counters->setSpacing(34);
    m_countOccupied = makeLabel("0", "counter");
    m_countQueue = makeLabel("0", "counterAmber");
    m_countData = makeLabel("0", "counter");
    counters->addWidget(makeLabel(QStringLiteral("TERISI"), "counterLabel"));
    counters->addWidget(m_countOccupied);
    counters->addWidget(makeLabel(QStringLiteral("ANTREAN"), "counterLabel"));
    counters->addWidget(m_countQueue);
    counters->addWidget(makeLabel(QStringLiteral("DATA"), "counterLabel"));
    counters->addWidget(m_countData);
    h->addLayout(counters);
    h->addSpacing(28);
    m_clock = makeLabel("--:--:--", "clock");
    h->addWidget(m_clock);

    QFrame *body = new QFrame;
    body->setObjectName("body");
    QHBoxLayout *bl = new QHBoxLayout(body);
    bl->setContentsMargins(0, 0, 0, 0);
    bl->setSpacing(0);

    QFrame *rail = new QFrame;
    rail->setObjectName("rail");
    rail->setFixedWidth(210);
    QVBoxLayout *rl = new QVBoxLayout(rail);
    rl->setContentsMargins(0, 18, 0, 18);
    rl->setSpacing(2);
    QLabel *railTitle = makeLabel(QStringLiteral("HALAMAN"), "railTitle");
    railTitle->setContentsMargins(22, 0, 0, 12);
    rl->addWidget(railTitle);

    const QStringList navNames = {
        QStringLiteral("01  PAPAN LIVE"),
        QStringLiteral("02  DATA KENDARAAN"),
        QStringLiteral("03  ANTREAN & UNDO"),
        QStringLiteral("04  RUTE GEDUNG"),
        QStringLiteral("05  PERINGKAT DURASI")
    };
    for (int i = 0; i < navNames.size(); ++i)
    {
        QPushButton *b = makeButton(navNames[i], "nav");
        b->setCheckable(true);
        connect(b, &QPushButton::clicked, this, [this, i]() { navigate(i); });
        m_nav.append(b);
        rl->addWidget(b);
    }
    rl->addStretch(1);

    m_stack = new QStackedWidget;
    m_stack->addWidget(buildBoardPage());
    m_stack->addWidget(buildDataPage());
    m_stack->addWidget(buildQueuePage());
    m_stack->addWidget(buildRoutePage());
    m_stack->addWidget(buildRankPage());

    bl->addWidget(rail);
    bl->addWidget(m_stack, 1);

    QFrame *footer = new QFrame;
    footer->setObjectName("footer");
    footer->setFixedHeight(34);
    QHBoxLayout *fl = new QHBoxLayout(footer);
    fl->setContentsMargins(28, 0, 28, 0);
    m_statusLabel = makeLabel(QStringLiteral("Siap."), "status");
    fl->addWidget(m_statusLabel);

    root->addWidget(header);
    root->addWidget(body, 1);
    root->addWidget(footer);

    QFile style(QStringLiteral(":/resources/style.qss"));
    if (style.open(QIODevice::ReadOnly | QIODevice::Text))
        qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
}

QWidget *MainWindow::buildBoardPage()
{
    QWidget *page = new QWidget;
    page->setObjectName("page");
    QVBoxLayout *v = new QVBoxLayout(page);
    v->setContentsMargins(28, 24, 28, 24);
    v->setSpacing(16);

    QLabel *head = makeLabel(QStringLiteral("PAPAN LIVE"), "pageTitle");
    QLabel *desc = makeLabel(QStringLiteral("Baris terkini dari papan parkir. Perubahan data menggeser baris seperti papan keberangkatan."), "pageDesc");
    v->addWidget(head);
    v->addWidget(desc);

    QHBoxLayout *actions = new QHBoxLayout;
    QPushButton *refresh = makeButton(QStringLiteral("MUAT ULANG PAPAN"), "ghost", "Menyegarkan tampilan papan dari data yang sedang dimuat");
    QPushButton *undo = makeButton(QStringLiteral("BATALKAN (UNDO)"), "ghost", "Mengembalikan keadaan sebelum perubahan terakhir");
    connect(refresh, &QPushButton::clicked, this, [this]() {
        refreshAll();
        setStatus("Papan dimuat ulang.");
        if (m_boardTable) m_boardTable->flash(0);
    });
    connect(undo, &QPushButton::clicked, this, &MainWindow::undo);
    actions->addWidget(refresh);
    actions->addWidget(undo);
    actions->addStretch(1);
    v->addLayout(actions);

    m_boardTable = new FlapTable;
    m_boardTable->setObjectName("boardTable");
    v->addWidget(m_boardTable, 1);

    QLabel *logHead = makeLabel(QStringLiteral("CATATAN PERUBAHAN"), "sectionTitle");
    m_logList = new QListWidget;
    m_logList->setObjectName("logList");
    m_logList->setFixedHeight(112);
    v->addWidget(logHead);
    v->addWidget(m_logList);
    return page;
}

QWidget *MainWindow::buildDataPage()
{
    QWidget *page = new QWidget;
    page->setObjectName("page");
    QHBoxLayout *h = new QHBoxLayout(page);
    h->setContentsMargins(28, 24, 28, 24);
    h->setSpacing(20);

    QVBoxLayout *left = new QVBoxLayout;
    QLabel *head = makeLabel(QStringLiteral("DATA KENDARAAN"), "pageTitle");
    QLabel *desc = makeLabel(QStringLiteral("Tabel urutan sisipan. Sortir memakai Merge Sort, pencarian memakai Binary Search dan BST."), "pageDesc");
    left->addWidget(head);
    left->addWidget(desc);

    QHBoxLayout *searchRow = new QHBoxLayout;
    m_search = makeField(QStringLiteral("Nomor plat, mis. B 1234 ABC"));
    QPushButton *bin = makeButton(QStringLiteral("BINARY SEARCH"), "ghost");
    QPushButton *bst = makeButton(QStringLiteral("BST SEARCH"), "ghost");
    QPushButton *reset = makeButton(QStringLiteral("TAMPILKAN SEMUA"), "ghost");
    connect(bin, &QPushButton::clicked, this, &MainWindow::searchBinary);
    connect(bst, &QPushButton::clicked, this, &MainWindow::searchBst);
    connect(reset, &QPushButton::clicked, this, [this]() {
        refreshAll();
        m_validation->setText("Menampilkan seluruh data.");
        setStatus("Tabel dikembalikan ke daftar penuh.");
    });
    searchRow->addWidget(m_search, 1);
    searchRow->addWidget(bin);
    searchRow->addWidget(bst);
    searchRow->addWidget(reset);
    left->addLayout(searchRow);

    m_dataTable = new FlapTable;
    m_dataTable->setObjectName("dataTable");
    connect(m_dataTable, &QTableWidget::cellClicked, this, [this](int row, int) { selectRow(m_dataTable, row); });
    left->addWidget(m_dataTable, 1);

    QHBoxLayout *tableActions = new QHBoxLayout;
    QPushButton *sort = makeButton(QStringLiteral("SORTIR PLAT (MERGE SORT)"), "ghost");
    QPushButton *save = makeButton(QStringLiteral("SIMPAN CSV"), "ghost");
    QPushButton *load = makeButton(QStringLiteral("MUAT CSV"), "ghost");
    connect(sort, &QPushButton::clicked, this, &MainWindow::sortMerge);
    connect(save, &QPushButton::clicked, this, &MainWindow::saveFile);
    connect(load, &QPushButton::clicked, this, &MainWindow::loadFile);
    tableActions->addWidget(sort);
    tableActions->addWidget(save);
    tableActions->addWidget(load);
    tableActions->addStretch(1);
    left->addLayout(tableActions);

    QFrame *form = new QFrame;
    form->setObjectName("panel");
    form->setFixedWidth(340);
    QVBoxLayout *fv = new QVBoxLayout(form);
    fv->setContentsMargins(20, 20, 20, 20);
    fv->setSpacing(10);
    fv->addWidget(makeLabel(QStringLiteral("FORM KENDARAAN"), "sectionTitle"));

    QFormLayout *fields = new QFormLayout;
    fields->setLabelAlignment(Qt::AlignRight);
    fields->setSpacing(8);
    m_fPlate = makeField(QStringLiteral("B 1234 ABC"));
    m_fOwner = makeField(QStringLiteral("Nama pemilik"));
    m_fColor = makeCombo(ParkingStore::colorNames());
    m_fBrand = makeCombo(ParkingStore::brandNames());
    m_fMinutes = makeField(QStringLiteral("Durasi menit, mis. 95"));
    m_fSlot = makeField(QStringLiteral("1 - 30"));
    m_fEntry = makeField(QStringLiteral("07:15"));
    m_fKind = makeCombo({QStringLiteral("Mobil"), QStringLiteral("Motor")});
    m_fBuilding = makeCombo(ParkingStore::buildings());
    m_fStatus = makeCombo({QStringLiteral("Parkir"), QStringLiteral("Keluar")});
    fields->addRow(QStringLiteral("PLAT"), m_fPlate);
    fields->addRow(QStringLiteral("NAMA"), m_fOwner);
    fields->addRow(QStringLiteral("WARNA"), m_fColor);
    fields->addRow(QStringLiteral("MEREK"), m_fBrand);
    fields->addRow(QStringLiteral("DURASI"), m_fMinutes);
    fields->addRow(QStringLiteral("JENIS"), m_fKind);
    fields->addRow(QStringLiteral("GEDUNG"), m_fBuilding);
    fields->addRow(QStringLiteral("SLOT"), m_fSlot);
    fields->addRow(QStringLiteral("MASUK"), m_fEntry);
    fields->addRow(QStringLiteral("STATUS"), m_fStatus);
    fv->addLayout(fields);

    m_validation = makeLabel(QStringLiteral("Isi semua field sebelum menyimpan."), "validation");
    m_validation->setWordWrap(true);
    fv->addWidget(m_validation);

    QPushButton *add = makeButton(QStringLiteral("TAMBAH KENDARAAN"), "primary");
    QPushButton *upd = makeButton(QStringLiteral("PERBARUI DATA"), "ghost");
    QPushButton *del = makeButton(QStringLiteral("HAPUS DATA"), "danger");
    connect(add, &QPushButton::clicked, this, &MainWindow::addVehicle);
    connect(upd, &QPushButton::clicked, this, &MainWindow::updateVehicle);
    connect(del, &QPushButton::clicked, this, &MainWindow::removeVehicle);
    fv->addWidget(add);
    fv->addWidget(upd);
    fv->addWidget(del);
    fv->addStretch(1);

    h->addLayout(left, 1);
    h->addWidget(form);
    return page;
}

QWidget *MainWindow::buildQueuePage()
{
    QWidget *page = new QWidget;
    page->setObjectName("page");
    QHBoxLayout *h = new QHBoxLayout(page);
    h->setContentsMargins(28, 24, 28, 24);
    h->setSpacing(20);

    QVBoxLayout *left = new QVBoxLayout;
    left->addWidget(makeLabel(QStringLiteral("ANTREAN KENDARAAN"), "pageTitle"));
    left->addWidget(makeLabel(QStringLiteral("Queue menyimpan nomor plat yang menunggu. Stack menyimpan keadaan papan untuk dibatalkan."), "pageDesc"));

    QHBoxLayout *actions = new QHBoxLayout;
    m_queueInput = makeField(QStringLiteral("Nomor plat, mis. B 1234 ABC"));
    QPushButton *enq = makeButton(QStringLiteral("AMBIL NOMOR ANTREAN"), "primary");
    QPushButton *deq = makeButton(QStringLiteral("LAYANI ANTREAN"), "ghost");
    QPushButton *undo = makeButton(QStringLiteral("UNDO PERUBAHAN"), "ghost");
    connect(enq, &QPushButton::clicked, this, &MainWindow::enqueueVehicle);
    connect(deq, &QPushButton::clicked, this, &MainWindow::dequeueVehicle);
    connect(undo, &QPushButton::clicked, this, &MainWindow::undo);
    actions->addWidget(m_queueInput, 1);
    actions->addWidget(enq);
    actions->addWidget(deq);
    actions->addWidget(undo);
    actions->addStretch(1);
    left->addLayout(actions);

    m_queueList = new QListWidget;
    m_queueList->setObjectName("queueList");
    left->addWidget(m_queueList, 1);

    QVBoxLayout *right = new QVBoxLayout;
    right->addWidget(makeLabel(QStringLiteral("STATUS STACK UNDO"), "sectionTitle"));
    QLabel *stackInfo = makeLabel(QStringLiteral("Setiap tambah, ubah, hapus, sortir, dan muat data menyimpan satu keadaan."), "pageDesc");
    stackInfo->setWordWrap(true);
    right->addWidget(stackInfo);
    m_stackInfo = makeLabel(QStringLiteral("Tumpukan undo: 0 keadaan"), "resultLabel");
    right->addWidget(m_stackInfo);
    right->addStretch(1);

    h->addLayout(left, 1);
    h->addLayout(right);
    return page;
}

QWidget *MainWindow::buildRoutePage()
{
    QWidget *page = new QWidget;
    page->setObjectName("page");
    QVBoxLayout *v = new QVBoxLayout(page);
    v->setContentsMargins(28, 24, 28, 24);
    v->setSpacing(14);
    v->addWidget(makeLabel(QStringLiteral("RUTE ANTAR GEDUNG"), "pageTitle"));
    v->addWidget(makeLabel(QStringLiteral("Graf ketetanggaan dengan jarak dalam meter. Rute terpendek dihitung dengan Dijkstra memakai binary heap."), "pageDesc"));

    QHBoxLayout *row = new QHBoxLayout;
    row->addWidget(makeLabel(QStringLiteral("DARI"), "fieldLabel"));
    m_from = makeCombo(ParkingStore::buildings());
    row->addWidget(m_from);
    row->addWidget(makeLabel(QStringLiteral("KE"), "fieldLabel"));
    m_to = makeCombo(ParkingStore::buildings());
    m_to->setCurrentIndex(3);
    row->addWidget(m_to);
    QPushButton *go = makeButton(QStringLiteral("HITUNG RUTE"), "primary");
    connect(go, &QPushButton::clicked, this, &MainWindow::computeRoute);
    connect(m_from, &QComboBox::currentTextChanged, this, [this](const QString &) { computeRoute(); });
    connect(m_to, &QComboBox::currentTextChanged, this, [this](const QString &) { computeRoute(); });
    row->addWidget(go);
    row->addStretch(1);
    v->addLayout(row);

    m_routeResult = makeLabel(QStringLiteral("Pilih gedung asal dan tujuan, lalu tekan Hitung Rute."), "resultLabel");
    m_routeResult->setWordWrap(true);
    v->addWidget(m_routeResult);

    QHBoxLayout *cols = new QHBoxLayout;
    QVBoxLayout *adjCol = new QVBoxLayout;
    adjCol->addWidget(makeLabel(QStringLiteral("DAFTAR KETETANGGAAN (ASAL)"), "sectionTitle"));
    m_adjList = new QListWidget;
    m_adjList->setObjectName("adjList");
    adjCol->addWidget(m_adjList, 1);

    QVBoxLayout *legendCol = new QVBoxLayout;
    legendCol->addWidget(makeLabel(QStringLiteral("JARAK ANTAR GEDUNG"), "sectionTitle"));
    QLabel *legend = makeLabel(QStringLiteral("A - B  350 m\nA - C  600 m\nB - C  250 m\nB - D  700 m\nC - D  400 m\nC - E  900 m\nD - E  300 m\nD - F  800 m\nE - F  450 m"), "legend");
    legend->setWordWrap(true);
    legendCol->addWidget(legend);
    legendCol->addStretch(1);

    cols->addLayout(adjCol, 1);
    cols->addLayout(legendCol);
    v->addLayout(cols, 1);
    return page;
}

QWidget *MainWindow::buildRankPage()
{
    QWidget *page = new QWidget;
    page->setObjectName("page");
    QVBoxLayout *v = new QVBoxLayout(page);
    v->setContentsMargins(28, 24, 28, 24);
    v->setSpacing(14);
    v->addWidget(makeLabel(QStringLiteral("PERINGKAT DURASI & STRUKTUR TAMBAHAN"), "pageTitle"));
    v->addWidget(makeLabel(QStringLiteral("Heap maksimum mengurutkan durasi parkir. BST dibangun seimbang dari plat yang sudah diurutkan."), "pageDesc"));

    QHBoxLayout *row = new QHBoxLayout;
    QPushButton *rank = makeButton(QStringLiteral("HITUNG PERINGKAT DURASI"), "primary");
    QPushButton *bst = makeButton(QStringLiteral("CEK STATISTIK BST"), "ghost");
    connect(rank, &QPushButton::clicked, this, &MainWindow::computeRanking);
    connect(bst, &QPushButton::clicked, this, [this]() {
        m_bstInfo->setText("Simpul BST: " + QString::number(m_store.bstNodeCount()) +
                           "   |   Tinggi: " + QString::number(m_store.bstHeight()));
        setStatus("Statistik BST dihitung dari " + QString::number(m_store.size()) + " data.");
    });
    row->addWidget(rank);
    row->addWidget(bst);
    row->addStretch(1);
    v->addLayout(row);

    m_bstInfo = makeLabel(QStringLiteral("Simpul BST: 0   |   Tinggi: 0"), "resultLabel");
    v->addWidget(m_bstInfo);

    m_rankTable = new FlapTable;
    m_rankTable->setObjectName("rankTable");
    v->addWidget(m_rankTable, 1);
    return page;
}

void MainWindow::navigate(int index)
{
    if (index < 0 || index >= m_stack->count()) return;
    m_stack->setCurrentIndex(index);
    for (int i = 0; i < m_nav.size(); ++i)
        m_nav[i]->setChecked(i == index);
    if (index == 0) refreshAll();
    if (index == 3) computeRoute();
    if (index == 4)
    {
        computeRanking();
        setStatus("Peringkat durasi disusun dengan heap maksimum.");
    }
}

void MainWindow::tickClock()
{
    m_clock->setText(QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss")));
}

void MainWindow::setStatus(const QString &text)
{
    m_statusLabel->setText(text);
}

void MainWindow::logLine(const QString &text)
{
    m_log.prepend(QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss")) + "  " + text);
    if (m_logList)
    {
        m_logList->clear();
        m_logList->addItems(m_log.mid(0, 40));
    }
}

void MainWindow::pushUndo()
{
    m_undo.append(UndoState{m_store.displayRows(), m_store.isSorted()});
    if (m_undo.size() > 30) m_undo.removeFirst();
    if (m_stackInfo)
        m_stackInfo->setText("Tumpukan undo: " + QString::number(m_undo.size()) + " keadaan");
}

void MainWindow::dropUndo()
{
    if (!m_undo.isEmpty()) m_undo.removeLast();
    if (m_stackInfo)
        m_stackInfo->setText("Tumpukan undo: " + QString::number(m_undo.size()) + " keadaan");
}

void MainWindow::undo()
{
    if (m_undo.isEmpty())
    {
        setStatus("Tidak ada perubahan untuk dibatalkan.");
        m_validation->setText("Stack undo kosong.");
        return;
    }
    const UndoState state = m_undo.takeLast();
    m_store.restore(state.rows, state.sorted);
    m_selectedId.clear();
    logLine("Undo: keadaan papan dikembalikan.");
    setStatus("Perubahan terakhir dibatalkan.");
    refreshAll();
    if (m_boardTable) m_boardTable->flash(0);
}

QString MainWindow::validateForm(Vehicle *out) const
{
    out->plate = m_fPlate->text().trimmed().toUpper();
    out->owner = m_fOwner->text().trimmed();
    out->color = m_fColor->currentText();
    out->brand = m_fBrand->currentText();
    bool minutesOk = false;
    out->minutes = m_fMinutes->text().trimmed().toInt(&minutesOk);
    bool slotOk = false;
    out->slot = m_fSlot->text().trimmed().toInt(&slotOk);
    out->entry = m_fEntry->text().trimmed();
    out->kind = m_fKind->currentText();
    out->building = m_fBuilding->currentText();
    out->status = m_fStatus->currentText();

    static const QRegularExpression plateRe(QStringLiteral("^[A-Z]{1,2}\\s?\\d{1,4}\\s?[A-Z]{1,3}$"));
    static const QRegularExpression timeRe(QStringLiteral("^([01]\\d|2[0-3]):[0-5]\\d$"));

    if (!plateRe.match(out->plate).hasMatch()) return "Plat tidak valid. Contoh: B 1234 ABC.";
    if (out->owner.isEmpty()) return "Nama pemilik wajib diisi.";
    if (!ParkingStore::colorNames().contains(out->color)) return "Kategori warna tidak dikenal.";
    if (!ParkingStore::brandNames().contains(out->brand)) return "Merek kendaraan tidak dikenal.";
    if (!minutesOk || out->minutes < 1 || out->minutes > 1440)
        return "Durasi harus angka antara 1 dan 1440 menit.";
    if (!slotOk || out->slot < 1 || out->slot > 30) return "Slot harus angka antara 1 dan 30.";
    if (!timeRe.match(out->entry).hasMatch()) return "Jam masuk memakai format HH:MM.";
    if (!ParkingStore::buildings().contains(out->building)) return "Gedung tidak dikenal.";
    if (out->kind != QStringLiteral("Mobil") && out->kind != QStringLiteral("Motor"))
        return "Jenis harus Mobil atau Motor.";
    return QString();
}

void MainWindow::addVehicle()
{
    Vehicle v;
    const QString problem = validateForm(&v);
    if (!problem.isEmpty())
    {
        m_validation->setText("Validasi: " + problem);
        setStatus("Data ditolak: " + problem);
        return;
    }

    int maxId = 0;
    for (const Vehicle &row : m_store.insertionOrder())
    {
        const int n = row.id.mid(2).toInt();
        if (n > maxId) maxId = n;
    }
    v.id = QStringLiteral("K-%1").arg(maxId + 1, 3, 10, QChar('0'));

    pushUndo();
    QString error;
    if (!m_store.add(v, &error))
    {
        dropUndo();
        m_validation->setText("Validasi: " + error);
        setStatus("Data ditolak: " + error);
        return;
    }
    m_validation->setText("Data tersimpan dengan ID " + v.id + ".");
    logLine("Tambah " + v.plate + " ke slot " + QString::number(v.slot) + ".");
    setStatus("Kendaraan " + v.plate + " ditambahkan.");
    refreshAll();
    if (m_dataTable) m_dataTable->flash(qMax(0, m_store.size() - 1));
}

void MainWindow::updateVehicle()
{
    if (m_selectedId.isEmpty())
    {
        setStatus("Pilih baris pada tabel terlebih dahulu.");
        m_validation->setText("Pilih baris yang akan diperbarui.");
        return;
    }
    Vehicle v;
    const QString problem = validateForm(&v);
    if (!problem.isEmpty())
    {
        m_validation->setText("Validasi: " + problem);
        setStatus("Data ditolak: " + problem);
        return;
    }
    v.id = m_selectedId;
    pushUndo();
    const QVector<Vehicle> before = m_store.displayRows();
    const bool wasSorted = m_store.isSorted();
    QString error;
    if (!m_store.remove(m_selectedId, &error) || !m_store.add(v, &error))
    {
        m_store.restore(before, wasSorted);
        dropUndo();
        m_validation->setText("Gagal memperbarui: " + error);
        setStatus("Pembaruan gagal.");
        return;
    }
    m_selectedId = v.id;
    m_validation->setText("Data " + v.id + " diperbarui.");
    logLine("Ubah " + v.id + " menjadi " + v.plate + ".");
    setStatus("Data diperbarui.");
    refreshAll();
}

void MainWindow::removeVehicle()
{
    if (m_selectedId.isEmpty())
    {
        setStatus("Pilih baris pada tabel terlebih dahulu.");
        return;
    }
    pushUndo();
    QString error;
    if (!m_store.remove(m_selectedId, &error))
    {
        dropUndo();
        setStatus(error);
        return;
    }
    logLine("Hapus data " + m_selectedId + ".");
    setStatus("Data " + m_selectedId + " dihapus.");
    m_selectedId.clear();
    refreshAll();
}

void MainWindow::sortMerge()
{
    pushUndo();
    m_store.mergeSort();
    logLine("Merge Sort dijalankan pada " + QString::number(m_store.size()) + " data.");
    setStatus("Data terurut berdasarkan plat.");
    refreshAll();
    if (m_dataTable) m_dataTable->flash(0);
}

void MainWindow::searchBinary()
{
    const QString key = m_search->text().trimmed().toUpper();
    if (key.isEmpty())
    {
        setStatus("Masukkan plat yang dicari.");
        return;
    }
    if (!m_store.isSorted())
    {
        m_validation->setText("Data belum terurut. Tekan SORTIR PLAT lebih dulu.");
        setStatus("Binary Search membutuhkan data terurut.");
        return;
    }
    Vehicle *found = m_store.binarySearch(key);
    if (!found)
    {
        m_validation->setText("Binary Search: plat tidak ditemukan pada data terurut.");
        setStatus("Plat tidak ditemukan.");
        return;
    }
    QVector<Vehicle> one{*found};
    fillTable(m_dataTable, one, fullHeaders(), true);
    m_validation->setText("Binary Search menemukan " + found->id + ".");
    setStatus("Ditemukan: " + found->plate);
}

void MainWindow::searchBst()
{
    const QString key = m_search->text().trimmed().toUpper();
    if (key.isEmpty())
    {
        setStatus("Masukkan plat yang dicari.");
        return;
    }
    Vehicle *found = m_store.bstSearch(key);
    if (!found)
    {
        m_validation->setText("BST Search: plat tidak ditemukan.");
        setStatus("Plat tidak ditemukan di BST.");
        return;
    }
    QVector<Vehicle> one{*found};
    fillTable(m_dataTable, one, fullHeaders(), true);
    m_validation->setText("BST (" + QString::number(m_store.bstNodeCount()) + " simpul) menemukan " + found->id + ".");
    setStatus("Ditemukan lewat BST: " + found->plate);
}

void MainWindow::saveFile()
{
    QString error;
    if (m_store.save(dataFilePath(), &error))
    {
        logLine("Data disimpan ke " + dataFilePath() + ".");
        setStatus("Data tersimpan (" + QString::number(m_store.size()) + " baris).");
    }
    else
    {
        setStatus(error);
    }
}

void MainWindow::loadFile()
{
    pushUndo();
    QString error;
    if (!m_store.load(dataFilePath(), &error))
    {
        dropUndo();
        setStatus(error);
        return;
    }
    logLine("Data dimuat dari file (" + QString::number(m_store.size()) + " baris).");
    setStatus("Data dimuat dari CSV.");
    refreshAll();
}

void MainWindow::enqueueVehicle()
{
    const QString key = m_queueInput ? m_queueInput->text().trimmed().toUpper()
                                     : m_fPlate->text().trimmed().toUpper();
    if (key.isEmpty())
    {
        setStatus("Isi nomor plat pada kotak antrean.");
        return;
    }
    m_queue.append(key);
    if (m_queueInput) m_queueInput->clear();
    logLine("Antrean bertambah: " + key + ".");
    setStatus(key + " masuk antrean.");
    refreshAll();
}

void MainWindow::dequeueVehicle()
{
    if (m_queue.isEmpty())
    {
        setStatus("Antrean kosong.");
        return;
    }
    const QString key = m_queue.takeFirst();
    logLine("Antrean dilayani: " + key + ".");
    setStatus(key + " dilayani.");
    refreshAll();
}

void MainWindow::computeRoute()
{
    if (!m_adjList || !m_from || !m_to) return;
    m_adjList->clear();
    const QString from = m_from->currentText();
    for (const Edge &e : ParkingStore::adjacency(from))
        m_adjList->addItem(from + "  ->  " + e.to + "     " + QString::number(e.meters) + " m");

    int meters = 0;
    const QVector<QString> path = ParkingStore::shortestPath(from, m_to->currentText(), &meters);
    if (path.isEmpty())
    {
        m_routeResult->setText("Tidak ada rute dari " + from + " ke " + m_to->currentText() + ".");
        return;
    }
    m_routeResult->setText("Rute terpendek: " + path.join(QStringLiteral("  ->  ")) +
                           "     |     " + QString::number(meters) + " meter");
    setStatus("Rute dari " + from + " ke " + m_to->currentText() + " dihitung dengan Dijkstra.");
}

void MainWindow::computeRanking()
{
    const QVector<Vehicle> ranked = m_store.durationRanking();
    QStringList headers = fullHeaders();
    headers.prepend(QStringLiteral("NO"));
    m_rankTable->setColumnCount(headers.size());
    m_rankTable->setHorizontalHeaderLabels(headers);
    m_rankTable->setRowCount(ranked.size());
    for (int i = 0; i < ranked.size(); ++i)
    {
        m_rankTable->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        const Vehicle &v = ranked[i];
        for (int c = 1; c < headers.size(); ++c)
            setCell(m_rankTable, i, c, v, headers[c]);
    }
    applyWidths(m_rankTable, headers);
    m_bstInfo->setText("Simpul BST: " + QString::number(m_store.bstNodeCount()) +
                       "   |   Tinggi: " + QString::number(m_store.bstHeight()) +
                       "   |   Data: " + QString::number(m_store.size()));
}

void MainWindow::fillTable(FlapTable *table, const QVector<Vehicle> &rows,
                           const QStringList &headers, bool flash)
{
    if (!table) return;
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->setRowCount(rows.size());
    for (int i = 0; i < rows.size(); ++i)
    {
        const Vehicle &v = rows[i];
        for (int c = 0; c < headers.size(); ++c)
            setCell(table, i, c, v, headers[c]);
    }
    applyWidths(table, headers);
    if (flash && !rows.isEmpty()) table->flash(0);
}

void MainWindow::selectRow(FlapTable *table, int row)
{
    if (!table || row < 0 || row >= table->rowCount()) return;
    QTableWidgetItem *item = table->item(row, 0);
    if (!item) return;
    const QString first = item->text();
    for (const Vehicle &v : m_store.displayRows())
    {
        if (v.id == first || v.plate == first)
        {
            m_selectedId = v.id;
            m_fPlate->setText(v.plate);
            m_fOwner->setText(v.owner);
            m_fColor->setCurrentText(v.color);
            m_fBrand->setCurrentText(v.brand);
            m_fMinutes->setText(QString::number(v.minutes));
            m_fKind->setCurrentText(v.kind);
            m_fBuilding->setCurrentText(v.building);
            m_fSlot->setText(QString::number(v.slot));
            m_fEntry->setText(v.entry);
            m_fStatus->setCurrentText(v.status);
            m_validation->setText("Baris " + v.id + " dipilih.");
            setStatus("Pilih: " + v.plate);
            return;
        }
    }
}

void MainWindow::refreshAll()
{
    const QVector<Vehicle> rows = m_store.displayRows();
    int occupied = 0;
    for (const Vehicle &v : rows)
        if (v.status.compare(QStringLiteral("Keluar"), Qt::CaseInsensitive) != 0) ++occupied;
    m_countOccupied->setText(QString::number(occupied));
    m_countData->setText(QString::number(rows.size()));
    m_countQueue->setText(QString::number(m_queue.size()));

    QVector<Vehicle> boardRows = m_store.insertionOrder();
    if (boardRows.size() > 8) boardRows = boardRows.mid(boardRows.size() - 8);
    std::reverse(boardRows.begin(), boardRows.end());
    fillTable(m_boardTable, boardRows, compactHeaders(), false);
    fillTable(m_dataTable, rows, fullHeaders(), false);

    if (m_queueList)
    {
        m_queueList->clear();
        if (m_queue.isEmpty())
        {
            QListWidgetItem *hint = new QListWidgetItem(QStringLiteral("Antrean kosong. Ketik nomor plat lalu tekan AMBIL NOMOR ANTREAN."));
            hint->setFlags(Qt::NoItemFlags);
            m_queueList->addItem(hint);
        }
        else
        {
            for (int i = 0; i < m_queue.size(); ++i)
                m_queueList->addItem(QString::number(i + 1) + ".  " + m_queue[i]);
        }
    }
    if (m_logList)
    {
        m_logList->clear();
        m_logList->addItems(m_log.mid(0, 40));
    }
    if (m_stackInfo)
        m_stackInfo->setText("Tumpukan undo: " + QString::number(m_undo.size()) + " keadaan");
    computeRanking();
}
