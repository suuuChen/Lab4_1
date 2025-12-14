#include "masterview.h"
#include "ui_masterview.h"
#include"loginview.h"
#include"idatabase.h"

MasterView::MasterView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MasterView)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);

    goLoginView();
    IDatabase::getInstance();

}

MasterView::~MasterView()
{
    delete ui;
}

void MasterView::goLoginView()
{
    loginView=new LoginView(this);
    pushWidgetToStackView(loginView);

    connect(loginView, &LoginView::loginSuccess, this, &MasterView::goWelcomeView);
}

void MasterView::goWelcomeView()
{
    welcomeView=new WelcomeView(this);
    pushWidgetToStackView(welcomeView);

    connect(welcomeView, &WelcomeView::goDoctorView, this, &MasterView::goDoctorView);
    connect(welcomeView, &WelcomeView::goDepartmentView, this, &MasterView::goDepartmentView);
    connect(welcomeView, &WelcomeView::goPatientView, this, &MasterView::goPatientView);
}

void MasterView::goDoctorView()
{
    doctorView=new DoctorView(this);
    pushWidgetToStackView(doctorView);

}

void MasterView::goDepartmentView()
{
    departmentView=new DepartmentView(this);
    pushWidgetToStackView(departmentView);

}

void MasterView::goPatientEditView(int rowNo)
{
    patientEditView= new PatientEditView(this,rowNo);
    pushWidgetToStackView(patientEditView);
    connect(patientEditView, &PatientEditView::goPreviousView, this, &MasterView::goPreviousView);
}

void MasterView::goPatientView()
{
    patientView=new PatientView(this);
    pushWidgetToStackView(patientView);

    connect(patientView, &PatientView::goPatientEditView, this, &MasterView::goPatientEditView);
}

void MasterView::goPreviousView()
{
    int count=ui->stackedWidget->count();
    if(count>1){
        ui->stackedWidget->setCurrentIndex(count-2);
        ui->lableTitle->setText(ui->stackedWidget->currentWidget()->windowTitle());
        QWidget *widget =ui->stackedWidget->widget(count-1);
        ui->stackedWidget->removeWidget(widget);
        delete widget;
    }

}

void MasterView::pushWidgetToStackView(QWidget *widget)
{

    ui->stackedWidget->addWidget(widget);
    int count =ui->stackedWidget->count();
    ui->stackedWidget->setCurrentIndex(count-1);
    ui->lableTitle->setText(widget->windowTitle());

}

void MasterView::on_btBack_clicked()
{
    goPreviousView();
}


void MasterView::on_stackedWidget_currentChanged(int arg1)
{
    int count = ui->stackedWidget->count();
    if(count>1)
        ui->btBack->setEnabled(true);
    else
        ui->btBack->setEnabled(false);

    QString title = ui->stackedWidget->currentWidget()->windowTitle();

    if(title=="欢迎"){
        ui->btLogout->setEnabled(true);
        ui->btBack->setEnabled(false);

    }else
        ui->btLogout->setEnabled(false);
}


void MasterView::on_btLogout_clicked()
{
    goPreviousView();
}

