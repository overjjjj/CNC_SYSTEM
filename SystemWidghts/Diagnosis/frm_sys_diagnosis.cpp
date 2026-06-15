#include "frm_sys_diagnosis.h"
#include "ui_frm_sys_diagnosis.h"

Frm_Sys_Diagnosis::Frm_Sys_Diagnosis(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Diagnosis)
{
    ui->setupUi(this);
}

Frm_Sys_Diagnosis::~Frm_Sys_Diagnosis()
{
    delete ui;
}
