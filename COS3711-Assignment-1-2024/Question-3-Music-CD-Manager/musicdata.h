//Interface file musicdata.h
#ifndef MUSICDATA_H
#define MUSICDATA_H
#include "delegate.h"
#include <QModelIndexList>
#include <QDoubleSpinBox>
#include <QStandardItem>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMainWindow>
#include <QHeaderView>
#include <QTableView>
#include <QTextEdit>
#include <QSpinBox>
#include <QString>
#include <QDialog>
#include <QtCore>
#include <QLabel>
#include <QtGui>

QT_BEGIN_NAMESPACE
namespace Ui { class MusicData; }
QT_END_NAMESPACE

class MusicData : public QMainWindow
{
    Q_OBJECT

public:
    MusicData(QWidget *parent = nullptr);
    void setGUI();
    void processInput();
    void addData(const QString& t_comp, const QString& t_alb, const double& t_cost, const int& t_rating);
    void deleteData();
    ~MusicData();

private:
    Ui::MusicData *ui;
    QStandardItemModel *model;
    QTableView *tableView;
    QTextEdit *composerInput, *albumInput;
    QPushButton *addButton, *deleteButton;
    QDoubleSpinBox *costInput;
    QSpinBox *ratingInput;
    Delegate *tableDelegate;
};
#endif // MUSICDATA_H
