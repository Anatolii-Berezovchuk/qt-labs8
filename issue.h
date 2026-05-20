#pragma once
#include <QString>

struct Issue {
    int     id;
    int     readerId;
    int     bookId;
    QString issueDate;
    QString expectedReturn;
    QString actualReturn;
    bool    returned;

    Issue() : id(0), readerId(0), bookId(0), returned(false) {}
    Issue(int id, int readerId, int bookId,
          const QString &issueDate, const QString &expectedReturn)
        : id(id), readerId(readerId), bookId(bookId),
        issueDate(issueDate), expectedReturn(expectedReturn), returned(false) {}
};
