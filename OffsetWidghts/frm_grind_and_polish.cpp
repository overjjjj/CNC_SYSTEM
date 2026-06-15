#include "frm_grind_and_polish.h"
#include "ui_frm_grind_and_polish.h"

Frm_Grind_And_Polish::Frm_Grind_And_Polish(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Grind_And_Polish)
{
    ui->setupUi(this);
}

Frm_Grind_And_Polish::~Frm_Grind_And_Polish()
{
    delete ui;
}
