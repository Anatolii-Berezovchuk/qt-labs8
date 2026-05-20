#include "repository.h"

Repository &Repository::instance() {
    static Repository inst;
    return inst;
}

Repository::Repository() {
    // Тестовые данные — книги
    m_books << Book(m_nextBookId++, "Шилдт Г.",      "Самоучитель C++",             2010, "Программирование", "В наличии")
            << Book(m_nextBookId++, "Шилдт Г.",      "Самоучитель C++",             2010, "Программирование", "Выдана")
            << Book(m_nextBookId++, "Страуструп Б.", "Язык программирования C++",   2015, "Программирование", "В наличии")
            << Book(m_nextBookId++, "Толстой Л.Н.",  "Война и мир",                 1869, "Классика",         "В наличии")
            << Book(m_nextBookId++, "Достоевский Ф.","Преступление и наказание",    1866, "Классика",         "Выдана");

    // Тестовые данные — читатели
    m_readers << Reader(m_nextReaderId++, "Иванов",  "Иван",  "Иванович",  "ул. Гастелло, 15",    "+7 921-100-01-01")
              << Reader(m_nextReaderId++, "Петров",  "Пётр",  "Петрович",  "ул. Московская, 202", "+7 911-105-23-35")
              << Reader(m_nextReaderId++, "Сидоров", "Сидор", "Сидорович", "ул. Гастелло, 17",    "+7 911-107-07-07");

    // Тестовые данные — выдача
    m_issues << Issue(m_nextIssueId++, 1, 2, "10.03.2024", "10.04.2024")
             << Issue(m_nextIssueId++, 1, 5, "10.03.2024", "10.04.2024");
}

// --- Книги ---
void Repository::addBook(const Book &book) {
    m_books.append(book);
    notifyObservers();
}

void Repository::updateBook(int index, const Book &book) {
    if (index >= 0 && index < m_books.size()) {
        m_books[index] = book;
        notifyObservers();
    }
}

void Repository::updateBookStatus(int bookId, const QString &status) {
    for (auto &b : m_books)
        if (b.id == bookId) { b.status = status; return; }
}

const QVector<Book> &Repository::books() const { return m_books; }
int Repository::nextBookId()   { return m_nextBookId++; }

// --- Читатели ---
void Repository::addReader(const Reader &reader) {
    m_readers.append(reader);
    notifyObservers();
}

const QVector<Reader> &Repository::readers() const { return m_readers; }
int Repository::nextReaderId() { return m_nextReaderId++; }

// --- Выдача ---
void Repository::addIssue(const Issue &issue) {
    m_issues.append(issue);
    updateBookStatus(issue.bookId, "Выдана");
    notifyObservers();
}

bool Repository::returnBookByIds(int readerId, int bookId, const QString &returnDate) {
    for (auto &iss : m_issues) {
        if (iss.readerId == readerId && iss.bookId == bookId && !iss.returned) {
            iss.returned    = true;
            iss.actualReturn = returnDate;
            updateBookStatus(bookId, "В наличии");
            notifyObservers();
            return true;
        }
    }
    return false;
}

const QVector<Issue> &Repository::issues() const { return m_issues; }
int Repository::nextIssueId()  { return m_nextIssueId++; }

// --- Observer ---
void Repository::addObserver(IObserver *obs) {
    if (!m_observers.contains(obs)) m_observers.append(obs);
}
void Repository::removeObserver(IObserver *obs) { m_observers.removeOne(obs); }
void Repository::notifyObservers() {
    for (auto *obs : m_observers) obs->onDataChanged();
}
