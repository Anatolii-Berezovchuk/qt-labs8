#include "bookfilterproxy.h"

BookFilterProxy::BookFilterProxy(QObject *parent) : QSortFilterProxyModel(parent) {}

void BookFilterProxy::setFilter(BookFilter filter) {
    m_filter = filter;
    invalidateFilter(); // пересчитать видимые строки
}

bool BookFilterProxy::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const {
    if (m_filter == BookFilter::All) return true;
    QModelIndex idx = sourceModel()->index(sourceRow, 5, sourceParent);
    QString status  = sourceModel()->data(idx).toString();
    if (m_filter == BookFilter::Available) return status == "В наличии";
    if (m_filter == BookFilter::Issued)    return status == "Выдана";
    return true;
}
