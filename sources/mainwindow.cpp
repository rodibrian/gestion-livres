#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    init();

    loadList();

    ui->iDateReserve->setDisabled(1);

    ui->toolBox->setCurrentIndex(0);
}

void MainWindow::init() {
    db = QSqlDatabase::addDatabase("QSQLITE");

    db.setDatabaseName("livres.db");

    db.open();

    sql = new QSqlQuery(db);
}

void MainWindow::loadList(){

    ui->listeReservations->clear();

    sql->exec("SELECT * FROM livre");

    while (sql->next()) {
        QString str = "[" + sql->value(0).toString() + "] " + sql->value(1).toString() + " (" + sql->value(3).toString() + ") écrit par "+ sql->value(2).toString() +" le date du " + sql->value(4).toString();

        ui->listeReservations->addItem(new QListWidgetItem(str));
    }

    setCourant(firstId());

    ui->listeReservations->setCurrentRow(0);

}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnReserver_clicked()
{
    if (ui->iNom->text() != "" && ui->iDate->text() != "" && ui->iAuteur->text() != "" && ui->cCategorie->currentText() != "Categories") {
        QString nom = ui->iNom->text(),
                auteur = ui->iAuteur->text(),
                date = ui->iDate->date().toString(),
                categorie = ui->cCategorie->currentText();


        QString query = "INSERT INTO livre (id,nom,auteur,categorie,dateAjout) VALUES (NULL,'"+nom+"','"+auteur+"','"+categorie+"','"+date+"')";

        sql->exec(query);

        QMessageBox::information(this,"Ajout Fait","Votre livre a été ajouté avec succès!!");

        ui->iNom->setText("");
        ui->cCategorie->setCurrentIndex(0);
        ui->iDate->setDate(QDate(2021,07,17));
        ui->iAuteur->setText("");

        loadList();
    }

    else
        QMessageBox::critical(this,"Remplir les champs","Veuillez remplir les champs s'il vous plaît!");
}

void MainWindow::on_listeReservations_currentTextChanged(const QString &currentText)
{
    QString str = currentText;

    str = str.replace("[","");
    str = str.replace("]"," ");

    QStringList tmp = str.split(" ");

    int id = tmp[0].toInt();

    setCourant(id);
}

void MainWindow::setCourant(int id) {
    QString query = "SELECT * FROM livre WHERE id = '"+QString::number(id)+"' LIMIT 1";

    if (sql->exec(query)) {
        while (sql->next()) {

        ui->iNom_reserve->setText(sql->value(1).toString());
        ui->iAuteur_reserve->setText(sql->value(2).toString());
        ui->cCategorie_reserve->setCurrentText(sql->value(3).toString());
        ui->iDateReserve->setText(sql->value(4).toString());
        }
    }
}

int MainWindow::firstId(){
    int id = 0;
    if (sql->exec("SELECT id FROM livres LIMIT 1"))
        while (sql->next()) id = sql->value(0).toInt();
    return id;
}

void MainWindow::on_btnCancel_clicked()
{
    if (ui->listeReservations->currentItem() != NULL) {

        ui->listeReservations->currentItem()->setBackgroundColor(QColor("red"));

    QString str = ui->listeReservations->currentItem()->text();

    str = str.replace("[","");
    str = str.replace("]"," ");

    QStringList tmp = str.split(" ");

    int id = tmp[0].toInt();

    QString query = "DELETE FROM livre WHERE id='"+QString::number(id)+"'";
    sql->exec(query);

    QMessageBox::information(this,"Livre Supprimé","Le livre à été supprimé!");

    ui->iNom_reserve->setText("");
    ui->iAuteur_reserve->setText("");
    ui->cCategorie_reserve->setCurrentText("Categories");
    ui->iDateReserve->setText("");

    loadList();

    }

}

void MainWindow::on_actionA_propos_de_l_application_triggered()
{
    QMessageBox::about(this,"A propos de l'application","Une application de gestion de livres dans un bibliothèque\n -Developpé par L3_MIA (v1.0)");
}

void MainWindow::on_actionSortir_de_l_application_triggered()
{
    close();
}

void MainWindow::on_btnEdit_clicked()
{
    if (ui->listeReservations->currentItem() != NULL) {
    if (ui->iAuteur_reserve->text() != "" && ui->iNom_reserve->text()!="" && ui->cCategorie_reserve->currentText() != "Categories") {
           QString nom = ui->iNom_reserve->text(),
                   auteur = ui->iAuteur_reserve->text(),
                   categorie = ui->cCategorie_reserve->currentText();

           QString str = ui->listeReservations->currentItem()->text();

           str = str.replace("[","");
           str = str.replace("]"," ");

           QStringList tmp = str.split(" ");

           int id = tmp[0].toInt();

           QString query = "UPDATE livre set nom='"+nom+"', auteur='"+auteur+"', categorie='"+categorie+"' WHERE id='"+QString::number(id)+"'";

           sql->exec(query);

           QMessageBox::information(this,"Modification fait","Modification efféctué avec succès!");

           loadList();


    }
    else {
        QMessageBox::critical(this,"Erreur de champ","Veuillez completer les champs de saisis!");
    }
    }
}
