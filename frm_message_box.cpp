#include "frm_message_box.h"
#include "ui_frm_message_box.h"

Frm_Message_Box::Frm_Message_Box(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Message_Box)
{
    ui->setupUi(this);
}

Frm_Message_Box::~Frm_Message_Box()
{
    delete ui;
}
