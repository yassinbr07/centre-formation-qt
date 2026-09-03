#include "connection.h"

Connection::Connection()
    : db()
{
}

Connection &Connection::getInstance()
{
    static Connection instance;
    return instance;
}

bool Connection::createConnection()
{
    if (db.isOpen()) {
        return true;
    }

    if (!db.isValid()) {
        if (QSqlDatabase::contains()) {
            db = QSqlDatabase::database();
        } else {
            db = QSqlDatabase::addDatabase("QODBC");
        }
    }

    db.setDatabaseName("Source_Projet2A");
    db.setUserName("CENTRE_FORMATION");
    db.setPassword("ProjetCPP2026");

    return db.open();
}

void Connection::closeConnection()
{
    if (db.isOpen()) {
        db.close();
    }
}