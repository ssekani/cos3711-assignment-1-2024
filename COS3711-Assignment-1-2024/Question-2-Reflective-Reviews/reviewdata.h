//Interface file reviewdata.h
#ifndef REVIEWDATA_H
#define REVIEWDATA_H

#include <QWidget>
#include <QString>
#include <QVector>
#include <QDebug>
#include <QDate>
#include <QVariant>
#include <QMap>

class QLineEdit;
class QTextEdit;
class QPushButton;
class QDateEdit;
class QCheckBox;

struct UserData
{
    //QVariant properties
    QMap<QString, QVariant> properties;
};

class ReviewData : public QWidget {
    Q_OBJECT
public:
    explicit ReviewData(QWidget *parent = nullptr);
    void addUserData(const QString& name, const QDate& date, bool isRecommended);
private slots:
    void processInput();
    void processDisplay();
private:
    void setupGUI();
    QVector<UserData> userDataList;
    //GUI Components
    QLineEdit *editInput;
    QTextEdit *textInput;
    QDateEdit *dateInput;
    QPushButton *addButton;
    QPushButton *displayButton;
    QCheckBox *checkBoxInput;
    //Retrives data
    QVector<QString> getPropertyNames(const UserData& userData);
    QVariant getPropertyValue(const UserData& userData, const QString& propertyName);
};

#endif // REVIEWDATA_H
