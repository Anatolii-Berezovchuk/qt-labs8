#pragma once
#include <QAbstractTableModel>
#include "observer.h"
#include "repository.h"

class ReaderModel : public QAbstractTableModel, public IObserver {
    Q_OBJECT
public:
    explicit ReaderModel(QObject *parent = nullptr);

    int      rowCount   (const QModelIndex &parent = {}) const override;
    int      columnCount(const QModelIndex &parent = {}) const override;
    QVariant data       (const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData (int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    void onDataChanged() override;
};
