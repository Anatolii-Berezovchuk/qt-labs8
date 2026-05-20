#include <QColor>
#include "bookmodel.h"

BookModel::BookModel(QObject *parent) : QAbstractTableModel(parent) {
    Repository::instance().addObserver(this);
}

int BookModel::rowCount(const QModelIndex &) const {
    return Repository::instance().books().size();
}
int BookModel::columnCount(const QModelIndex &) const { return 6; }

QVariant BookModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid()) return {};
    if (role == Qt::DisplayRole) {
        const auto &b = Repository::instance().books().at(index.row());
        switch (index.column()) {
        case 0: return b.id;
        case 1: return b.author;
        case 2: return b.title;
        case 3: return b.year;
        case 4: return b.genre;
        case 5: return b.status;
        }
    }
    // Цвет строки по статусу
    if (role == Qt::ForegroundRole && index.column() == 5) {
        const auto &b = Repository::instance().books().at(index.row());
        return b.status == "В наличии" ? QColor(Qt::darkGreen) : QColor(Qt::red);
    }
    return {};
}

QVariant BookModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) return {};
    switch (section) {
    case 0: return "ID";
    case 1: return "Автор";
    case 2: return "Название";
    case 3: return "Год";
    case 4: return "Жанр";
    case 5: return "Статус";
    }
    return {};
}

void BookModel::onDataChanged() {
    beginResetModel();
    endResetModel();
}
