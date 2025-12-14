#include "idatabase.h"

void IDatabase::ininDatabase()
{
    database = QSqlDatabase::addDatabase("QSQLITE");
    QString aFile="E:/navicat_download/Lab4.db";
    database.setDatabaseName(aFile);

    if(!database.open()){
        qDebug()<<"failed to open database";
    }else
        qDebug()<<"open database is ok";

}

bool IDatabase::initPatientModel()
{
    patienttableModel=new QSqlTableModel(this,database);
    patienttableModel->setTable("patient");
    patienttableModel->setEditStrategy(
        QSqlTableModel::OnManualSubmit);
    patienttableModel->setSort(patienttableModel->fieldIndex("name"),Qt::AscendingOrder);
    if(!(patienttableModel->select()))
        return false;
    thePatientSelecttion=new QItemSelectionModel(patienttableModel);
    return true;
}

int IDatabase::addNewPatient()
{
    patienttableModel->insertRow(patienttableModel->rowCount(),QModelIndex());
    QModelIndex curIndex=patienttableModel->index(patienttableModel->rowCount()-1,1);

    int curRecNo=curIndex.row();
    QSqlRecord curRec=patienttableModel->record(curRecNo);
    curRec.setValue("CREATEDTIMESTAMP",QDateTime::currentDateTime().toString("yyyy-mm-dd"));
    curRec.setValue("ID",QUuid::createUuid().toString(QUuid::WithoutBraces));
    patienttableModel->setRecord(curRecNo,curRec);

    return curIndex.row();
}

bool IDatabase::searchPatient(QString filter)
{
    patienttableModel->setFilter(filter);
    return patienttableModel->select();

}

bool IDatabase::deleteCurrentPatient()
{
    QModelIndex curIndex=thePatientSelecttion->currentIndex();
    patienttableModel->removeRow(curIndex.row());
    patienttableModel->submitAll();
    patienttableModel->select();
}

bool IDatabase::submitPatientEdit()
{
    return patienttableModel->submitAll();

}

void IDatabase::revertPatientEdit()
{
     patienttableModel->revertAll();
}

QString IDatabase::userLogin(QString userName, QString password)
{

    QSqlQuery query;
    query.prepare("select username,password from User where username = :USER");
    query.bindValue(":USER",userName);
    query.exec();
    if(query.first()&&query.value("username").isValid()){
        QString passwd =query.value("password").toString();
        if(passwd==password){
            return"loginok";

        }else{
            return"wrongPassword";
        }
    }
    else{
        qDebug()<<"no such user";
        return "loginfailed";
    }
    query.first();

}

IDatabase::IDatabase(QObject *parent)
    : QObject{parent}
{
    ininDatabase();
}
