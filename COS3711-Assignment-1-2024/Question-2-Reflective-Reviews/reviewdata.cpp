#include "reviewdata.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QCheckBox>
#include <QLineEdit>
#include <QDateEdit>
#include <QTextEdit>
#include <QLabel>
#include <QDebug>

ReviewData::ReviewData(QWidget *parent)
    : QWidget{parent},
    editInput(new QLineEdit),
    textInput(new QTextEdit),
    addButton(new QPushButton("Add")),
    displayButton(new QPushButton("Display")),
    checkBoxInput(new QCheckBox("I recommend this software.", this)),
    dateInput(new QDateEdit(QDate::currentDate(), this))
{
    //setupGUI
    setupGUI();
    setWindowTitle("Software Review (Reflexive)");
    setFixedSize(280,236);
    //connect button
    connect(addButton, &QPushButton::clicked, this, &ReviewData::processInput);
    connect(displayButton, &QPushButton::clicked, this, &ReviewData::processDisplay);
}

void ReviewData::addUserData(const QString& name, const QDate& date, bool isRecommended)
{
    UserData userData;
    userData.properties.insert("Software Name", name);
    userData.properties.insert("Review Date", date);
    userData.properties.insert("Recommended", isRecommended);
    userDataList.append(userData);
}

void ReviewData::processInput()
{
    QString name = textInput->toPlainText();
    QDate date = dateInput->date();
    bool isRecommended = checkBoxInput->isChecked();
    addUserData(name, date, isRecommended);
}

void ReviewData::processDisplay()
{
    int count = 1;
    qDebug() << "===================================================";
    for (const auto& userData : userDataList)
    {
        qDebug() << "Processing review #" << count;
        QVector<QString> propertyNames = getPropertyNames(userData);
        for (const auto& propertyName : propertyNames)
        {
            QVariant propertyValue = getPropertyValue(userData, propertyName);
            qDebug() << propertyName << ":" << propertyValue;
        }
        qDebug() << "---------------------------------------------------";
        count++;
    }
    qDebug() << "===================================================";
}

void ReviewData::setupGUI()
{
    QVBoxLayout *layout(new QVBoxLayout(this));
    QLabel *labelInput(new QLabel("Enter software name"));
    QLabel *labelInput2(new QLabel("Enter Date"));
    layout->addWidget(labelInput);
    layout->addWidget(textInput);
    layout->addSpacing(10);
    layout->addWidget(labelInput2);
    layout->addWidget(dateInput);
    layout->addSpacing(10);
    layout->addWidget(checkBoxInput);
    layout->addSpacing(10);
    layout->addWidget(addButton);
    layout->addWidget(displayButton);
}

QVector<QString> ReviewData::getPropertyNames(const UserData& userData)
{
    return userData.properties.keys().toVector();
}

QVariant ReviewData::getPropertyValue(const UserData& userData, const QString& propertyName)
{
    return userData.properties.value(propertyName);
}
