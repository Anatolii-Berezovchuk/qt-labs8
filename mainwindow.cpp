#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "factory.h"
#include "repository.h"
#include <QDate>
#include <QHeaderView>
#include <QMessageBox>
#include <QColor>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Библиотека — система учёта книг");
    setupModels();
    setupIssueTab();
}

MainWindow::~MainWindow() { delete ui; }

// ----------------------------------------------------------------
// Инициализация моделей и QTableView
// ----------------------------------------------------------------
void MainWindow::setupModels() {
    // --- Книги: модель + прокси-фильтр (паттерн Proxy) ---
    m_bookModel = new BookModel(this);
    m_bookProxy = new BookFilterProxy(this);
    m_bookProxy->setSourceModel(m_bookModel);

    ui->tableView->setModel(m_bookProxy);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableView->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    ui->tableView->verticalHeader()->setVisible(false);

    // --- Читатели ---
    m_readerModel = new ReaderModel(this);
    ui->tableView_2->setModel(m_readerModel);
    ui->tableView_2->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView_2->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView_2->horizontalHeader()->setStretchLastSection(true);
    ui->tableView_2->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableView_2->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    ui->tableView_2->verticalHeader()->setVisible(false);

    // Поле ID — только для чтения
    ui->ID_2->setEnabled(false);
    ui->ID_2->setText("авто");
    ui->ID_4->setEnabled(false);
    ui->ID_4->setText("авто");
}

// ----------------------------------------------------------------
// Вкладка «Выдача»
// ----------------------------------------------------------------
void MainWindow::setupIssueTab() {
    // Дата выдачи — сегодня + 30 дней вперёд
    for (int i = 0; i <= 30; i++)
        ui->Date_out_CB->addItem(QDate::currentDate().addDays(i).toString("dd.MM.yyyy"));

    // Ожидаемый возврат — через 7, 14, 21 ... 60 дней
    for (int i = 7; i <= 60; i += 7)
        ui->expect_return_CB->addItem(QDate::currentDate().addDays(i).toString("dd.MM.yyyy"));

    refreshReaderCombo();
    refreshIssueTable();
}

void MainWindow::refreshReaderCombo() {
    ui->Readers_2_CB->clear();
    for (const auto &r : Repository::instance().readers())
        ui->Readers_2_CB->addItem(
            QString("%1 — %2").arg(r.id).arg(r.fullName()), r.id);
}

// Заполняет tableWidget всеми книгами с чекбоксами
void MainWindow::refreshIssueTable() {
    const auto &books = Repository::instance().books();

    ui->tableWidget->clear();
    ui->tableWidget->setColumnCount(6);
    ui->tableWidget->setHorizontalHeaderLabels({"✓", "ID", "Автор", "Название", "Год", "Статус"});
    ui->tableWidget->setRowCount(books.size());

    for (int i = 0; i < books.size(); i++) {
        // Чекбокс
        auto *chk = new QTableWidgetItem();
        chk->setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
        chk->setCheckState(Qt::Unchecked);
        ui->tableWidget->setItem(i, 0, chk);

        // Данные (только для чтения)
        auto makeItem = [](const QString &text) {
            auto *it = new QTableWidgetItem(text);
            it->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
            return it;
        };
        ui->tableWidget->setItem(i, 1, makeItem(QString::number(books[i].id)));
        ui->tableWidget->setItem(i, 2, makeItem(books[i].author));
        ui->tableWidget->setItem(i, 3, makeItem(books[i].title));
        ui->tableWidget->setItem(i, 4, makeItem(QString::number(books[i].year)));

        auto *statusItem = makeItem(books[i].status);
        statusItem->setForeground(books[i].status == "В наличии"
                                      ? QColor(Qt::darkGreen)
                                      : QColor(Qt::red));
        ui->tableWidget->setItem(i, 5, statusItem);
    }

    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    ui->tableWidget->verticalHeader()->setVisible(false);
}

void MainWindow::clearBookForm() {
    ui->ID_2->setText("авто");
    ui->Year_izd_2->setText("2024");
    ui->FIO_author_2->clear();
    ui->Book_name_2->clear();
    ui->Janre_CB->setCurrentIndex(0);
    ui->Status_CB->setCurrentIndex(0);
}

void MainWindow::clearReaderForm() {
    ui->ID_4->setText("авто");
    ui->Surname->clear();
    ui->Name->clear();
    ui->patronymic->clear();
    ui->Adres->clear();
    ui->Adres_2->clear();
}

// ================================================================
// ВКЛАДКА «КНИГИ»
// ================================================================

void MainWindow::on_Save_clicked() {
    if (ui->FIO_author_2->text().trimmed().isEmpty() ||
        ui->Book_name_2->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните поля «ФИО автора» и «Название книги».");
        return;
    }

    bool ok;
    int year = ui->Year_izd_2->text().toInt(&ok);
    if (!ok || year < 1000) year = QDate::currentDate().year();

    // Паттерн Фабричный метод — создаём объект через фабрику
    Book book = BookFactory::create(
        Repository::instance().nextBookId(),
        ui->FIO_author_2->text().trimmed(),
        ui->Book_name_2->text().trimmed(),
        year,
        ui->Janre_CB->currentText(),
        ui->Status_CB->currentText()
        );

    // Observer: addBook → notifyObservers → BookModel::onDataChanged → tableView обновится сам
    Repository::instance().addBook(book);
    refreshIssueTable();
    clearBookForm();
}

void MainWindow::on_Back_clicked()          { clearBookForm(); }
void MainWindow::on_pushButton_4_clicked()  { m_bookProxy->setFilter(BookFilter::All); }
void MainWindow::on_pushButton_5_clicked()  { m_bookProxy->setFilter(BookFilter::Available); }
void MainWindow::on_pushButton_6_clicked()  { m_bookProxy->setFilter(BookFilter::Issued); }

// ================================================================
// ВКЛАДКА «ЧИТАТЕЛИ»
// ================================================================

void MainWindow::on_Save_2_clicked() {
    if (ui->Surname->text().trimmed().isEmpty() ||
        ui->Name->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните поля «Фамилия» и «Имя».");
        return;
    }

    // Паттерн Фабричный метод
    Reader reader = ReaderFactory::create(
        Repository::instance().nextReaderId(),
        ui->Surname->text().trimmed(),
        ui->Name->text().trimmed(),
        ui->patronymic->text().trimmed(),
        ui->Adres->text().trimmed(),
        ui->Adres_2->text().trimmed()
        );

    // Observer: addReader → tableView_2 обновится автоматически
    Repository::instance().addReader(reader);
    refreshReaderCombo();
    clearReaderForm();
}

void MainWindow::on_Back_2_clicked() { clearReaderForm(); }

// ================================================================
// ВКЛАДКА «ВЫДАЧА»
// Многозначная зависимость: один читатель → несколько книг
// ================================================================

void MainWindow::on_pushButton_8_clicked() { // Выдать книгу
    if (ui->Readers_2_CB->count() == 0) {
        QMessageBox::warning(this, "Ошибка", "Сначала добавьте читателя.");
        return;
    }

    int readerId       = ui->Readers_2_CB->currentData().toInt();
    QString issueDate  = ui->Date_out_CB->currentText();
    QString returnDate = ui->expect_return_CB->currentText();

    // Собираем выбранные книги
    QVector<int> selectedIds;
    for (int i = 0; i < ui->tableWidget->rowCount(); i++) {
        if (ui->tableWidget->item(i, 0)->checkState() == Qt::Checked) {
            int bookId  = ui->tableWidget->item(i, 1)->text().toInt();
            QString status = ui->tableWidget->item(i, 5)->text();
            if (status != "В наличии") {
                QMessageBox::warning(this, "Ошибка",
                                     QString("Книга ID %1 уже выдана.").arg(bookId));
                return;
            }
            selectedIds.append(bookId);
        }
    }

    if (selectedIds.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Отметьте хотя бы одну книгу.");
        return;
    }

    // Многозначная зависимость: создаём запись выдачи для каждой книги
    for (int bookId : selectedIds) {
        Issue issue = IssueFactory::create(
            Repository::instance().nextIssueId(),
            readerId, bookId, issueDate, returnDate
            );
        // addIssue: меняет статус книги + уведомляет всех наблюдателей
        Repository::instance().addIssue(issue);
    }

    refreshIssueTable();
    QMessageBox::information(this, "Готово",
                             QString("Выдано книг: %1").arg(selectedIds.size()));
}

void MainWindow::on_pushButton_9_clicked() { // Вернуть книгу
    if (ui->Readers_2_CB->count() == 0) {
        QMessageBox::warning(this, "Ошибка", "Нет читателей.");
        return;
    }

    int readerId       = ui->Readers_2_CB->currentData().toInt();
    QString returnDate = QDate::currentDate().toString("dd.MM.yyyy");
    int count = 0;

    for (int i = 0; i < ui->tableWidget->rowCount(); i++) {
        if (ui->tableWidget->item(i, 0)->checkState() == Qt::Checked) {
            int bookId = ui->tableWidget->item(i, 1)->text().toInt();
            if (Repository::instance().returnBookByIds(readerId, bookId, returnDate))
                count++;
        }
    }

    if (count == 0) {
        QMessageBox::warning(this, "Ошибка",
                             "Отмеченные книги не числятся за этим читателем или уже возвращены.");
        return;
    }

    refreshIssueTable();
    QMessageBox::information(this, "Готово",
                             QString("Возвращено книг: %1").arg(count));
}

void MainWindow::on_pushButton_7_clicked() { // Отмена — снять все галочки
    for (int i = 0; i < ui->tableWidget->rowCount(); i++)
        ui->tableWidget->item(i, 0)->setCheckState(Qt::Unchecked);
}
