#include "mainwindow.h"
#include "connection.h"

#include <QApplication>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Connection &connection = Connection::getInstance();
    if (!connection.createConnection()) {
        QMessageBox::critical(nullptr, "Connexion Oracle", QSqlDatabase::database().lastError().text());
        return 1;
    }

    QMessageBox::information(nullptr, "Connexion Oracle", "Connexion a la base Oracle reussie.");

    MainWindow w;
    w.show();
    return a.exec();
}
