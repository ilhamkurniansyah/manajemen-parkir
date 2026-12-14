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
    const QColor background = selected ? QColor("#2B2416")
                            : (index.row() % 2 == 0 ? QColor("#15191E") : QColor("#101317"));
    painter->fillRect(rect, background);

    if (m_row == index.row() && m_progress < 1.0)
    {
        const int span = static_cast<int>(m_progress * rect.width());
        painter->fillRect(QRect(rect.left(), rect.top(), span, rect.height()),
                          QColor(233, 169, 59, 46));
    }

    QFont font = option.font;
    font.setFamily(QStringLiteral("Bahnschrift Condensed"));
    font.setPointSizeF(10.5);
    font.setBold(selected);
    painter->setFont(font);
    painter->setPen(selected ? QColor("#F6C568") : QColor("#E8E6DE"));
    int inset = 6;
    const QString swatch = index.data(Qt::UserRole).toString();
    if (!swatch.isEmpty())
    {
        const int size = 12;
        const int cy = rect.center().y();
        painter->fillRect(QRect(rect.left() + inset, cy - size / 2, size, size), QColor(swatch));
        painter->setPen(QColor("#454D55"));
        painter->drawRect(QRect(rect.left() + inset, cy - size / 2, size, size));
        inset += size + 8;
    }
    const QString text = index.data(Qt::DisplayRole).toString();
    const QString shown = painter->fontMetrics().elidedText(text, Qt::ElideRight, rect.width() - inset - 6);
    painter->drawText(rect.adjusted(inset, 0, -6, 0), Qt::AlignVCenter | Qt::AlignLeft, shown);

    QRect lower = rect;
    lower.setTop(rect.center().y());
    painter->fillRect(lower, QColor(0, 0, 0, 20));
    painter->setPen(selected ? QColor("#5A4723") : QColor("#262C33"));
    painter->drawLine(rect.left() + 4, rect.center().y(), rect.right() - 4, rect.center().y());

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
