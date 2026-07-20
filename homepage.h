#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>
#include "basic_page.h"
namespace Ui {
class homePage;
}

class homePage : public basic_page
{
    Q_OBJECT

public:
    explicit homePage(QWidget *parent = nullptr);
    ~homePage();

private:
    Ui::homePage *ui;
};

#endif // HOMEPAGE_H
