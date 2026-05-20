#pragma once
#include <QAbstractTableModel>
#include "observer.h"
#include "repository.h"

class BookModel : public QAbstractTableModel, public IObserver {
    Q_OBJECT
public:
    explicit BookModel(QObject *parent = nullptr);

    int     rowCount   (const QModelIndex &parent = {}) const override;
    int     columnCount(const QModelIndex &parent = {}) const override;
    QVariant data      (const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // IObserver — вызывается репозиторием при любом изменении
    void onDataChanged() override;
};
