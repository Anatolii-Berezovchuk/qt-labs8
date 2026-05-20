#include "factory.h"

Book BookFactory::create(int id, const QString &author, const QString &title,
                         int year, const QString &genre, const QString &status)
{
    return Book(id, author, title, year, genre, status);
}

Reader ReaderFactory::create(int id, const QString &surname, const QString &name,
                             const QString &patronymic, const QString &address,
                             const QString &phone)
{
    return Reader(id, surname, name, patronymic, address, phone);
}

Issue IssueFactory::create(int id, int readerId, int bookId,
                           const QString &issueDate, const QString &expectedReturn)
{
    return Issue(id, readerId, bookId, issueDate, expectedReturn);
}
