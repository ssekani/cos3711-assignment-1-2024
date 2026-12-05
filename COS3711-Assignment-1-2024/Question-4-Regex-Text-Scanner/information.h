//Interface file information.h
#ifndef INFORMATION_H
#define INFORMATION_H

#include <QRegularExpressionMatchIterator>
#include <QTextDocument>
#include <QTextStream>
#include <QMessageBox>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QFileDialog>
#include <QTextEdit>
#include <QWidget>
#include <regex>
#include <QFile>


QT_BEGIN_NAMESPACE
namespace Ui { class Information; }
QT_END_NAMESPACE

class Information : public QMainWindow
{
    Q_OBJECT

public:
    Information(QWidget *parent = nullptr);
    void setGUI();
    void processFile();
    void loadFile();
    ~Information();

private:
    Ui::Information *ui;
    QPushButton *loadButton, *processButton;
    QVBoxLayout *mainLayout;
    QHBoxLayout *buttonLayout;
    QTextEdit *textEdit;
    QTextDocument fileData;
};
#endif // INFORMATION_H
