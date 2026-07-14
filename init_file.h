#ifndef INIT_FILE_H
#define INIT_FILE_H
#include <QMainWindow>
#include "mysql.h"
#include "mysqlinit.h"
//把用户输入的内容变成json
namespace Ui {
class Init_file;
}

class Init_file : public QMainWindow
{
    Q_OBJECT

public:
    explicit Init_file(QWidget *parent = nullptr);
    ~Init_file();
    struct InitMySqlFileList
    {
        QString IP;
        int PORT;
        QString database;
        QString account;
        QString password;
        QString park_name;

    };
    bool  File_MySQLInit();
    void save_json(InitMySqlFileList*list);
private slots:
    void on_pushButton_clicked();

private:
    Ui::Init_file *ui;
    InitMySqlFileList* _list;
    mysql *_mysql;
    mysqlInit * _Init;





};

#endif // INIT_FILE_H
