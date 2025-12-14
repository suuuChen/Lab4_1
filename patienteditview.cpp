#include "patienteditview.h"
#include "ui_patienteditview.h"
#include<QSqlTableModel>
#include"idatabase.h"


PatientEditView::PatientEditView(QWidget *parent,int index)
    : QWidget(parent)
    , ui(new Ui::PatientEditView)
{
    ui->setupUi(this);

    dataMapper=new QDataWidgetMapper();
    QSqlTableModel *tabModel=IDatabase::getInstance().patienttableModel;
    dataMapper->setModel(IDatabase::getInstance().patienttableModel);
    dataMapper->setSubmitPolicy(QDataWidgetMapper::AutoSubmit);

    dataMapper->addMapping(ui->dbEditID,tabModel->fieldIndex("ID"));
    dataMapper->addMapping(ui->dbEditName,tabModel->fieldIndex("NAME"));
    dataMapper->addMapping(ui->dbEditIDCard,tabModel->fieldIndex("ID_CARD"));
    dataMapper->addMapping(ui->dbComboSex,tabModel->fieldIndex("SEX"));
    dataMapper->addMapping(ui->dbSpinBirth,tabModel->fieldIndex("DOB"));
    dataMapper->addMapping(ui->dbSpinHeight,tabModel->fieldIndex("HEIGHT"));
    dataMapper->addMapping(ui->dbSpinWeight,tabModel->fieldIndex("WEIGHT"));
    dataMapper->addMapping(ui->dbCreatTime,tabModel->fieldIndex("CREATEDTIMESTAMP"));
    dataMapper->addMapping(ui->dbEditPno,tabModel->fieldIndex("MOBILEPHONE"));

    dataMapper->setCurrentIndex(index);

    ui->dbEditID->setEnabled(false);
}

PatientEditView::~PatientEditView()
{
    delete ui;
}

void PatientEditView::on_btnSave_clicked()
{
    IDatabase::getInstance().submitPatientEdit();
    emit goPreviousView();
}


void PatientEditView::on_btnCancel_clicked()
{
    IDatabase::getInstance().revertPatientEdit();
    emit goPreviousView();
}

