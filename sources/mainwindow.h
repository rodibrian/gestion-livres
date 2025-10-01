#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QDebug>
#include <QFileInfo>

#include <QSqlDatabase>
#include <QSqlQuery>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

    void init();
    
    void loadList();

private slots:
    void on_btnReserver_clicked();

    void on_listeReservations_currentTextChanged(const QString &currentText);

    int firstId();

    void setCourant(int id);

    void on_btnCancel_clicked();

    void on_actionA_propos_de_l_application_triggered();

    void on_actionSortir_de_l_application_triggered();

    void on_btnEdit_clicked();

private:
    Ui::MainWindow *ui;

    QSqlDatabase db;

    QSqlQuery *sql;
};

#endif // MAINWINDOW_H
