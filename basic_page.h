#ifndef BASIC_PAGE_H
#define BASIC_PAGE_H

#include <QWidget>

namespace Ui {
class basic_page;
}

class basic_page : public QWidget
{
    Q_OBJECT

public:
    explicit basic_page(QWidget *parent = nullptr);
    ~basic_page();

    // 虚函数：当页面被显示时调用（用于刷新数据）
    virtual void onPageShow();
    // 虚函数：当页面被隐藏时调用
    virtual void onPageHide();


private:
    Ui::basic_page *ui;
};

#endif // BASIC_PAGE_H
