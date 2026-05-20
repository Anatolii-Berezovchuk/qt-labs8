#pragma once
#include <QList>
#include <QVector>
#include "book.h"
#include "reader.h"
#include "issue.h"
#include "observer.h"

// Репозиторий хранит все данные и является Subject в паттерне Observer
class Repository : public ISubject {
public:
    static Repository &instance();

    // --- Книги ---
    void               addBook(const Book &book);
    void               updateBook(int index, const Book &book);
    void               updateBookStatus(int bookId, const QString &status);
    const QVector<Book> &books() const;
    int                nextBookId();

    // --- Читатели ---
    void                 addReader(const Reader &reader);
    const QVector<Reader> &readers() const;
    int                  nextReaderId();

    // --- Выдача (многозначная зависимость Читатель <-> Книги) ---
    void               addIssue(const Issue &issue);
    bool               returnBookByIds(int readerId, int bookId, const QString &returnDate);
    const QVector<Issue> &issues() const;
    int                nextIssueId();

    // ISubject
    void addObserver(IObserver *obs) override;
    void removeObserver(IObserver *obs) override;
    void notifyObservers() override;

private:
    Repository();
    QVector<Book>    m_books;
    QVector<Reader>  m_readers;
    QVector<Issue>   m_issues;
    QList<IObserver*> m_observers;
    int m_nextBookId   = 1;
    int m_nextReaderId = 1;
    int m_nextIssueId  = 1;
};
