#include "frm_offset_parameter.h"
#include "ui_frm_offset_parameter.h"

Frm_Offset_Parameter::Frm_Offset_Parameter(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Offset_Parameter)
{
    ui->setupUi(this);
}

Frm_Offset_Parameter::~Frm_Offset_Parameter()
{
    delete ui;
}
