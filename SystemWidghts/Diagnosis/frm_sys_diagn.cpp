#include "frm_sys_diagn.h"
#include "ui_frm_sys_diagn.h"

Frm_Sys_Diagn::Frm_Sys_Diagn(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Diagn)
{
    ui->setupUi(this);
}

Frm_Sys_Diagn::~Frm_Sys_Diagn()
{
    delete ui;
}
