#include "idatabase.h"
#include <QUuid>
#include <QDateTime>
#include <QSqlQuery>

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

bool IDatabase::initPatientModel()
{
    patientTabModel = new QSqlTableModel(this, database);
    patientTabModel->setTable("patient");
    patientTabModel->setEditStrategy(
                QSqlTableModel::OnManualSubmit); //数据保存方式，OnManualSubmit , OnRowChange
    patientTabModel->setSort(patientTabModel->fieldIndex("name"), Qt::AscendingOrder); //排序
    if (!(patientTabModel->select())) //查询数据
        return false;

    thePatientSelection = new QItemSelectionModel(patientTabModel);
    return true;
}

int IDatabase::addNewPatient()
{
    //    patientTabModel->insertRow(patientTabModel->rowCount(),
    //                               QModelIndex()); //在末尾添加一个记录
    //    QModelIndex curIndex = patientTabModel->index(patientTabModel->rowCount() - 1,
    //                                                  1); //创建最后一行的ModelIndex

    //    int curRecNo = curIndex.row();
    //    QSqlRecord curRec = patientTabModel->record(curRecNo);
    //    curRec.setValue("CREATEDTIMESTAMP", QDateTime::currentDateTime().toString("yyyy-MM-dd"));
    //    curRec.setValue("ID", QUuid::createUuid().toString(QUuid::WithoutBraces));

    //    patientTabModel->setRecord(curRecNo,curRec);

    //    return curIndex.row();
    QString uuid = QUuid::createUuid().toString(QUuid::WithoutBraces);
    QString now = QDateTime::currentDateTime().toString("yyyy-MM-dd");

    QSqlQuery query;
    query.prepare("INSERT INTO Patient (ID, CREATEDTIMESTAMP) VALUES (:ID, :TIME)");
    query.bindValue(":ID", uuid);
    query.bindValue(":TIME", now);
    bool ok = query.exec();
    qDebug() << "插入新患者:" << ok;
    if (!ok) {
        qDebug() << query.lastError().text();
    }

    patientTabModel->select();

    // select 后行号会变，按 UUID 反查新行号返回给编辑页
    int idCol = patientTabModel->fieldIndex("ID");
    QModelIndexList matches = patientTabModel->match(
                patientTabModel->index(0, idCol), Qt::DisplayRole, uuid, 1, Qt::MatchExactly);

    if (matches.isEmpty()) return -1;
    return matches.first().row();
}

bool IDatabase::searchPatient(QString filter)
{
    patientTabModel->setFilter(filter);
    return patientTabModel->select();
}

bool IDatabase::deleteCurrentPatient()
{
    QModelIndex curIndex = thePatientSelection->currentIndex();
    patientTabModel->removeRow(curIndex.row());
    patientTabModel->submitAll();
    patientTabModel->select();

}

bool IDatabase::submitPatientEdit()
{
    return patientTabModel->submitAll();

}

void IDatabase::reverPatientEdit()
{
    patientTabModel->revertAll();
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
