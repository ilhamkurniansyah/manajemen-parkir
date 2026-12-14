#pragma once

#include <QTableWidget>
#include <QStyledItemDelegate>
#include <QTimer>

class QPainter;

class FlapDelegate : public QStyledItemDelegate
{
public:
    void setFlash(int row, qreal progress, int column);
    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override;

private:
    int m_row = -1;
    int m_column = -1;
    qreal m_progress = 1.0;
};

class FlapTable : public QTableWidget
{
    Q_OBJECT

public:
    explicit FlapTable(QWidget *parent = nullptr);

public slots:
    void flash(int row);

private slots:
    void onTick();

private:
    FlapDelegate *m_delegate = nullptr;
    QTimer m_timer;
    int m_row = -1;
    qreal m_progress = 1.0;
};
