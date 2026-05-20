#include "readermodel.h"

ReaderModel::ReaderModel(QObject *parent) : QAbstractTableModel(parent) {
    Repository::instance().addObserver(this);
}

int ReaderModel::rowCount(const QModelIndex &) const {
    return Repository::instance().readers().size();
}
int ReaderModel::columnCount(const QModelIndex &) const { return 6; }

QVariant ReaderModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole) return {};
    const auto &r = Repository::instance().readers().at(index.row());
    switch (index.column()) {
    case 0: return r.id;
    case 1: return r.surname;
    case 2: return r.name;
    case 3: return r.patronymic;
    case 4: return r.address;
    case 5: return r.phone;
    }
    return {};
}

QVariant ReaderModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) return {};
    switch (section) {
    case 0: return "№ билета";
    case 1: return "Фамилия";
    case 2: return "Имя";
    case 3: return "Отчество";
    case 4: return "Адрес";
    case 5: return "Телефон";
    }
    return {};
}

void ReaderModel::onDataChanged() {
    beginResetModel();
    endResetModel();
}
