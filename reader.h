#pragma once
#include <QString>

struct Reader {
    int     id;
    QString surname;
    QString name;
    QString patronymic;
    QString address;
    QString phone;

    Reader() : id(0) {}
    Reader(int id, const QString &surname, const QString &name,
           const QString &patronymic, const QString &address, const QString &phone)
        : id(id), surname(surname), name(name),
        patronymic(patronymic), address(address), phone(phone) {}

    QString fullName() const { return surname + " " + name + " " + patronymic; }
};
