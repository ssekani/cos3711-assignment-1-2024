//Implementation file information.cpp
#include "information.h"
#include "./ui_information.h"

Information::Information(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::Information),
    loadButton(new QPushButton("Load")),
    processButton(new QPushButton("Process")),
    textEdit(new QTextEdit()),
    fileData(new QTextDocument)
{
    ui->setupUi(this);
    setGUI();
    connect(loadButton, &QPushButton::clicked, this, &Information::loadFile);
    connect(processButton, &QPushButton::clicked, this, &Information::processFile);
}

void Information::setGUI()
{
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(textEdit);
    buttonLayout->addWidget(loadButton);
    buttonLayout->addWidget(processButton);

    loadButton->setFixedSize(80, 26);
    processButton->setFixedSize(80, 26);
    textEdit->setFixedSize(580, 300);
    setCentralWidget(centralWidget);
    setFixedSize(600, 370);
}

void Information::processFile()
{
    QRegularExpression regexPattern("\\b(?:\\d{3}-\\d{3}-\\d{4}"
                                    "|\\d{3}-\\d{7}"
                                    "|\\d{10}"
                                    "|\\d{7}"
                                    "|\\(\\d{3}\\)\\d{3}-\\d{4}"
                                    "|\\(\\d{3}\\)\\d{7}"
                                    "|\\d{3}\\d{7})\\b"
                                    "|[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}\\b");
    QTextCursor cursor(&fileData);

    cursor.movePosition(QTextCursor::Start);

    while (!cursor.atEnd()) {
        cursor = fileData.find(regexPattern, cursor);
        if (cursor.isNull()) {
            break;
        }

        QTextCharFormat format;
        format.setFontWeight(QFont::Bold);
        cursor.mergeCharFormat(format);
    }

    textEdit->setDocument(&fileData);
}

void Information::loadFile()
{
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open File"), "", tr("Text Files (*.txt);;All Files (*)"));
    QFile file(filePath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&file);
        QString fileContent = in.readAll();
        textEdit->setPlainText(fileContent);
        fileData.setPlainText(fileContent);
        file.close();
    }
}

Information::~Information()
{
    delete ui;
}


