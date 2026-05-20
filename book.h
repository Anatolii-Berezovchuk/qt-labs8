#pragma once
#include <QString>

struct Book {
    int     id;
    QString author;
    QString title;
    int     year;
    QString genre;
    QString status; // "В наличии" / "Выдана"

    Book() : id(0), year(2024) {}
    Book(int id, const QString &author, const QString &title,
         int year, const QString &genre, const QString &status)
        : id(id), author(author), title(title),
        year(year), genre(genre), status(status) {}
};
