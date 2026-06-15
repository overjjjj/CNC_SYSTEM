#include "guideform_pitch.h"
#include "ui_guideform_pitch.h"

GuideForm_Pitch::GuideForm_Pitch(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::GuideForm_Pitch)
{
    ui->setupUi(this);
}

GuideForm_Pitch::~GuideForm_Pitch()
{
    delete ui;
}
