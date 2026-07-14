#ifndef CUR_CARD_H
#define CUR_CARD_H
#include "basic_page.h"
#include <QWidget>
#include <QSqlTableModel>
//剪发会员卡 table和数据分离，mysql加速查询

namespace Ui {
class cur_card;
}

class cur_card :public basic_page
{
    Q_OBJECT

public:
    explicit cur_card(QWidget *parent = nullptr);
    ~cur_card();
void onPageShow ()override;

private slots:
    void on_add_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
void initModel();//初始化数据库信息
    void init_table();//初始化表格


private:
    Ui::cur_card *ui;
    QSqlTableModel *_model;


};

#endif // CUR_CARD_H
