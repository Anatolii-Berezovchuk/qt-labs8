#pragma once
#include <QSortFilterProxyModel>

// ======================================================
// Паттерн: Заместитель (Proxy) — структурный
// Оборачивает BookModel и фильтрует строки по статусу
// без изменения самой модели
// ======================================================

enum class BookFilter { All, Available, Issued };

class BookFilterProxy : public QSortFilterProxyModel {
    Q_OBJECT
public:
    explicit BookFilterProxy(QObject *parent = nullptr);
    void setFilter(BookFilter filter);

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;

private:
    BookFilter m_filter = BookFilter::All;
};
