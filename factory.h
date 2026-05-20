#pragma once
#include "book.h"
#include "reader.h"
#include "issue.h"

// ======================================================
// Паттерн: Фабричный метод (Factory Method) — порождающий
// Централизованное создание объектов сущностей
// ======================================================

class BookFactory {
public:
    static Book create(int id, const QString &author, const QString &title,
                       int year, const QString &genre, const QString &status);
};

class ReaderFactory {
public:
    static Reader create(int id, const QString &surname, const QString &name,
                         const QString &patronymic, const QString &address,
                         const QString &phone);
};

class IssueFactory {
public:
    static Issue create(int id, int readerId, int bookId,
                        const QString &issueDate, const QString &expectedReturn);
};
