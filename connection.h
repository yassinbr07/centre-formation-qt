#ifndef CONNECTION_H
#define CONNECTION_H

#include <QSqlDatabase>

class Connection
{
public:
    static Connection &getInstance();

    Connection(const Connection &) = delete;
    Connection &operator=(const Connection &) = delete;

    bool createConnection();
    void closeConnection();

private:
    Connection();

    QSqlDatabase db;
};

#endif // CONNECTION_H