#ifndef CUR_CARD_H
#define CUR_CARD_H
#include "basic_page.h"
#include <QStandardItemModel>
#include "mysql.h"
class Ui_cur_card;
class cur_card : public basic_page
{
    Q_OBJECT
public:
    explicit cur_card(QWidget *parent = nullptr);
    ~cur_card() override;
    void onPageShow() override;
private:
    Ui_cur_card* ui;
    QStandardItemModel  *_model;
    mysql * _mysql;
private:

    void initModel();
    void init_table();
private slots:
   void on_tableView_doubleClicked(const QModelIndex &index);
    void showConsumeLogs(int customerId, const QString &customerName);
    void on_btnAdd_clicked();
    void on_btnConsume_clicked();
    void on_btnRefresh_clicked();
    void on_btnDelete_clicked();
};
#endif