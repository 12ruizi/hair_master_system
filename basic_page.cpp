#include "basic_page.h"
#include "ui_basic_page.h"

basic_page::basic_page(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::basic_page)
{
    ui->setupUi(this);
}

basic_page::~basic_page()
{
    delete ui;
}
void basic_page:: onPageShow(){
}
// 虚函数：当页面被隐藏时调用
void basic_page::onPageHide(){}