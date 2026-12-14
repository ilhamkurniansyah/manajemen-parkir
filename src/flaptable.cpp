#include "flaptable.h"

#include <QPainter>
#include <QColor>
#include <QStyle>
#include <QHeaderView>

void FlapDelegate::setFlash(int row, qreal progress, int column)
{
    m_row = row;
    m_progress = progress;
    m_column = column;
}

void FlapDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                         const QModelIndex &index) const
{
    QRect rect = option.rect.adjusted(0, 0, -1, -1);
    const bool selected = option.state & QStyle::State_Selected;
    const QString status = index.data(Qt::UserRole + 1).toString();
    const bool departed = status.compare(QStringLiteral("Keluar"), Qt::CaseInsensitive) == 0;

    QColor background = index.row() % 2 == 0 ? QColor("#15191E") : QColor("#101317");
    if (departed) background = QColor("#0C0F12");
    if (selected) background = QColor("#2B2416");
    painter->fillRect(rect, background);

    if (m_row == index.row() && m_progress < 1.0)
    {
        const int span = static_cast<int>(m_progress * rect.width());
        painter->fillRect(QRect(rect.left(), rect.top(), span, rect.height()),
                          QColor(233, 169, 59, 46));
    }

    QFont font = option.font;
    font.setFamily(QStringLiteral("Bahnschrift"));
    font.setPointSizeF(10.0);
    font.setBold(selected);
    painter->setFont(font);

    QColor textColor = QColor("#E8E6DE");
    if (departed) textColor = QColor("#78838A");
    if (selected) textColor = QColor("#F6C568");
    painter->setPen(textColor);

    int inset = 6;
    const QString swatch = index.data(Qt::UserRole).toString();
    if (!swatch.isEmpty())
    {
        const int size = 12;
        const int cy = rect.center().y();
        QColor chip(swatch);
        if (departed) chip.setAlpha(110);
        painter->fillRect(QRect(rect.left() + inset, cy - size / 2, size, size), chip);
        painter->setPen(QColor("#454D55"));
        painter->drawRect(QRect(rect.left() + inset, cy - size / 2, size, size));
        painter->setPen(textColor);
        inset += size + 8;
    }

    const QString text = index.data(Qt::DisplayRole).toString();
    const QString shown = painter->fontMetrics().elidedText(text, Qt::ElideRight, rect.width() - inset - 6);
    painter->drawText(rect.adjusted(inset, 0, -6, 0), Qt::AlignVCenter | Qt::AlignLeft, shown);

    // Kendaraan yang sudah keluar memakai tampilan papan lama: teks diredupkan
    // dan diberi garis lipatan di tengah baris. Baris lain dibiarkan bersih.
    if (departed)
    {
        QRect lower = rect;
        lower.setTop(rect.center().y());
        painter->fillRect(lower, QColor(0, 0, 0, 34));
        painter->setPen(QColor("#2E353D"));
        painter->drawLine(rect.left() + 4, rect.center().y(), rect.right() - 4, rect.center().y());
    }

    if (option.state & QStyle::State_HasFocus)
    {
        painter->setPen(QColor("#E9A93B"));
        painter->drawRect(rect.adjusted(0, 0, -1, -1));
    }
}

FlapTable::FlapTable(QWidget *parent) : QTableWidget(parent)
{
    m_delegate = new FlapDelegate;
    setItemDelegate(m_delegate);
    setSelectionBehavior(QAbstractItemView::SelectRows);
    setSelectionMode(QAbstractItemView::SingleSelection);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setAlternatingRowColors(false);
    setShowGrid(false);
    verticalHeader()->hide();
    horizontalHeader()->setHighlightSections(false);
    setMouseTracking(true);
    connect(&m_timer, &QTimer::timeout, this, &FlapTable::onTick);
}

void FlapTable::flash(int row)
{
    m_row = row;
    m_progress = 0.0;
    m_timer.start(16);
}

void FlapTable::onTick()
{
    m_progress += 0.08;
    if (m_progress >= 1.0)
    {
        m_progress = 1.0;
        m_timer.stop();
    }
    m_delegate->setFlash(m_row, m_progress, 0);
    viewport()->update();
}
