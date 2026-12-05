//Implementation file musicdata.cpp
#include "musicdata.h"
#include "./ui_musicdata.h"

MusicData::MusicData(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MusicData)
    , addButton(new QPushButton("Add"))
    , deleteButton(new QPushButton("Delete"))
    , composerInput(new QTextEdit(this))
    , albumInput(new QTextEdit(this))
    , costInput(new QDoubleSpinBox(this))
    , ratingInput(new QSpinBox(this))
    , tableView(new QTableView(this))
{
    ui->setupUi(this);
    model = new QStandardItemModel(0, 4, this);
    tableDelegate = new Delegate(this);
    model->setHorizontalHeaderLabels(QStringList() << "Composer" << "Album Name" << "Replacement Value" << "Rating");
    tableView->setItemDelegateForColumn(0, tableDelegate);
    tableView->setItemDelegateForColumn(1, tableDelegate);
    tableView->setItemDelegateForColumn(2, tableDelegate);
    tableView->setItemDelegateForColumn(3, tableDelegate);
    setGUI();
    connect(addButton, &QPushButton::clicked, this, &MusicData::processInput);
    connect(deleteButton, &QPushButton::clicked, this, &MusicData::deleteData);
}

void MusicData::setGUI()
{
    tableView->setModel(model);
    tableView->setColumnWidth(0, 150);
    tableView->setColumnWidth(1, 150);
    tableView->setColumnWidth(2, 145);
    tableView->setColumnWidth(3, 170);
    tableView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    tableView->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    tableView->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    QWidget *centralWidget(new QWidget(this));
    QVBoxLayout *mainLayout(new QVBoxLayout(centralWidget));
    QHBoxLayout *topLayout(new QHBoxLayout());
    QVBoxLayout *composerLayout(new QVBoxLayout())
              , *albumLayout(new QVBoxLayout())
              , *costLayout(new QVBoxLayout())
              , *ratingLayout(new QVBoxLayout());
    QLabel *composerLabel(new QLabel("Composer"));
    QLabel *albumLabel(new QLabel("Album Title"));
    QLabel *costLabel(new QLabel("Replacement Cost (R)"));
    QLabel *ratingLabel(new QLabel("Rating"));
    composerLayout->addWidget(composerLabel);
    composerLayout->addWidget(composerInput);
    composerInput->setFixedSize(150, 26);
    albumLayout->addWidget(albumLabel);
    albumLayout->addWidget(albumInput);
    albumInput->setFixedSize(150, 26);
    costLayout->addWidget(costLabel);
    costLayout->addWidget(costInput);
    costInput->setFixedSize(130, 26);
    costInput->setMaximum(9999999);
    ratingLayout->addWidget(ratingLabel);
    ratingLayout->addWidget(ratingInput);
    ratingInput->setMaximum(100);
    ratingInput->setFixedSize(100, 26);
    topLayout->addLayout(composerLayout);
    topLayout->addLayout(albumLayout);
    topLayout->addLayout(costLayout);
    topLayout->addLayout(ratingLayout);
    topLayout->addWidget(addButton);
    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(tableView);
    mainLayout->addWidget(deleteButton);
    deleteButton->setFixedSize(80, 26);
    setCentralWidget(centralWidget);
    setFixedSize(650, 300);
}

void MusicData::processInput()
{
    QString comp = composerInput->toPlainText();
    QString alb = albumInput->toPlainText();
    double cost = costInput->value();
    int rating = ratingInput->value();
    addData(comp, alb, cost, rating);
}

void MusicData::addData(const QString &t_comp, const QString &t_alb, const double &t_cost, const int& t_rating)
{
    int row = model->rowCount();
    model->insertRow(row);
    QModelIndex index = model->index(row, 0);
    model->setData(index, t_comp);
    index = model->index(row, 1);
    model->setData(index, t_alb);
    index = model->index(row, 2);
    model->setData(index, QString::number(t_cost, 'f', 2));
    index = model->index(row, 3);
    model->setData(index, t_rating);
}

void MusicData::deleteData()
{
    QModelIndexList selectedIndexes = tableView->selectionModel()->selectedIndexes();
    if (!selectedIndexes.isEmpty())
    {
        int row = selectedIndexes.first().row();
        model->removeRow(row);
    }
}

MusicData::~MusicData()
{
    delete ui;
}

