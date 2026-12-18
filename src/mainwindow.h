#pragma once

#include <QMainWindow>
#include <QVector>
#include <QStringList>
#include "core.h"

class FlapTable;
class QPushButton;
class QLabel;
class QLineEdit;
class QComboBox;
class QListWidget;
class QStackedWidget;
class QTimer;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void navigate(int index);
    void addVehicle();
    void updateVehicle();
    void removeVehicle();
    void sortMerge();
    void searchBinary();
    void searchBst();
    void computeRoute();
    void computeRanking();
    void saveFile();
    void loadFile();
    void enqueueVehicle();
    void dequeueVehicle();
    void undo();
    void refreshAll();
    void tickClock();

private:
    void buildUi();
    QWidget *buildBoardPage();
    QWidget *buildDataPage();
    QWidget *buildQueuePage();
    QWidget *buildRoutePage();
    QWidget *buildRankPage();

    QString validateForm(Vehicle *out) const;
    void fillTable(FlapTable *table, const QVector<Vehicle> &rows,
                   const QStringList &headers, bool flash);
    void setStatus(const QString &text);
    void logLine(const QString &text);
    void pushUndo();
    void dropUndo();
    void selectRow(FlapTable *table, int row);

    ParkingStore m_store;
    struct UndoState
    {
        QVector<Vehicle> rows;
        bool sorted = false;
    };
    QVector<UndoState> m_undo;
    QStringList m_queue;
    QStringList m_log;

    QStackedWidget *m_stack = nullptr;
    QVector<QPushButton *> m_nav;
    QLabel *m_clock = nullptr;
    QLabel *m_countOccupied = nullptr;
    QLabel *m_countQueue = nullptr;
    QLabel *m_countData = nullptr;
    QLabel *m_statusLabel = nullptr;

    FlapTable *m_boardTable = nullptr;
    FlapTable *m_dataTable = nullptr;
    FlapTable *m_rankTable = nullptr;

    QLineEdit *m_search = nullptr;
    QLineEdit *m_fPlate = nullptr;
    QLineEdit *m_fOwner = nullptr;
    QComboBox *m_fColor = nullptr;
    QComboBox *m_fBrand = nullptr;
    QLineEdit *m_fMinutes = nullptr;
    QLineEdit *m_fSlot = nullptr;
    QLineEdit *m_fEntry = nullptr;
    QComboBox *m_fKind = nullptr;
    QComboBox *m_fBuilding = nullptr;
    QComboBox *m_fStatus = nullptr;
    QComboBox *m_from = nullptr;
    QComboBox *m_to = nullptr;

    QListWidget *m_queueList = nullptr;
    QLineEdit *m_queueInput = nullptr;
    QLabel *m_stackInfo = nullptr;
    QListWidget *m_logList = nullptr;
    QListWidget *m_adjList = nullptr;
    QLabel *m_validation = nullptr;
    QLabel *m_routeResult = nullptr;
    QLabel *m_bstInfo = nullptr;

    QTimer *m_clockTimer = nullptr;
    QString m_selectedId;
};
