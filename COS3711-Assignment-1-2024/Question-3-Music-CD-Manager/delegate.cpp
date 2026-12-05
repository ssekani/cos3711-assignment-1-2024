//Interface file delegate.cpp
#include "delegate.h"
#include <QPainter>

Delegate::Delegate(QObject *parent)
    : QItemDelegate{parent}
{

}

void Delegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const {
    double rating = index.data(Qt::DisplayRole).toDouble();
    double maxRating = 100;
    QRect rect = option.rect;
    int barWidth = rect.width() * (rating / maxRating);
    painter->save();
    double cost = index.sibling(index.row(), 2).data(Qt::DisplayRole).toDouble();
    if (cost > 199)
    {
        QRect redBackground(rect.adjusted(0, 0, 345, 0));
        painter->fillRect(redBackground, Qt::red);
    }
    if (index.column() == 3)
    {
        painter->setBrush(Qt::blue);
        painter->drawRect(rect.adjusted(0, 2, barWidth, -2));
        painter->setBrush(Qt::lightGray);
        painter->drawRect(rect.adjusted(barWidth, 2, 0, -2));
    }
    else
    {
        QString text = index.data(Qt::DisplayRole).toString();
        QRect textRect = QRect(rect.left() + 5, rect.top(), rect.width() - 10, rect.height());
        painter->drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text);
    }
    painter->restore();
}

QSize Delegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const {
    return QSize(option.rect.width(), 20);
}
