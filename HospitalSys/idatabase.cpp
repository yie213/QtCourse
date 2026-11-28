#include "idatabase.h"

void IDatabase::ininDatabase()
{
    database=QSqlDatabase::addDatabase("QSQLITE");
    QString aFile = "D:/code/Qt/HospitalSys.db";
    database.setDatabaseName(aFile);//设置数据库名称

    if(!database.open()){
        qDebug() << "failed to open database";
    }else
        qDebug() << "open database is ok" << database.connectionName();
}

QString IDatabase::userLogin(QString userName, QString password)
{
//    return "loginOK";
    QSqlQuery query;
    query.prepare("select username,password from user where username = :USER");
    query.bindValue(":USER",userName);
    query.exec();
    qDebug() << query.lastQuery() << query.first();

    if (query.first() && query.value("username").isValid()) {
            QString passwd = query.value("password").toString();
            if (passwd == password) {
                qDebug() << "login ok";
                return "loginOK";
            } else {
                qDebug() << "wrongPassword";
                return "wrongPassword";
            }
        } else {
            qDebug() << "no such user";
            return "wrongUsername";
        }
}

IDatabase::IDatabase(QObject *parent) : QObject(parent)
{
    ininDatabase();
}
