#pragma once
#include <QMainWindow>
#include "bookmodel.h"
#include "readermodel.h"
#include "bookfilterproxy.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Вкладка Книги
    void on_Save_clicked();
    void on_Back_clicked();
    void on_pushButton_4_clicked();   // Все книги
    void on_pushButton_5_clicked();   // В наличии
    void on_pushButton_6_clicked();   // Выданные

    // Вкладка Читатели
    void on_Save_2_clicked();
    void on_Back_2_clicked();

    // Вкладка Выдача
    void on_pushButton_7_clicked();   // Отмена
    void on_pushButton_8_clicked();   // Выдать книгу
    void on_pushButton_9_clicked();   // Вернуть книгу

private:
    Ui::MainWindow   *ui;
    BookModel        *m_bookModel;
    ReaderModel      *m_readerModel;
    BookFilterProxy  *m_bookProxy;

    void setupModels();
    void setupIssueTab();
    void refreshReaderCombo();
    void refreshIssueTable();
    void clearBookForm();
    void clearReaderForm();
};
