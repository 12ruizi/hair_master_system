#include "add_user_dialog.h"
#include "ui_add_user_dialog.h"

add_user_Dialog::add_user_Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::add_user_Dialog)
{
    ui->setupUi(this);
}

add_user_Dialog::~add_user_Dialog()
{
    delete ui;
}
