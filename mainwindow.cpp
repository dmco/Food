#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "database.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->addButton, &QPushButton::clicked, this, &MainWindow::on_addButton_clicked);
    connect(ui->loadButton, &QPushButton::clicked, this, &MainWindow::on_loadButton_clicked);

    Database::init(); // ensure DB exists
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_addButton_clicked()
{
    QString name = ui->nameEdit->text();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Input error", "Name cannot be empty.");
        return;
    }
    if (Database::addName(name)) {
        QMessageBox::information(this, "Success", "Name added to database.");
        ui->nameEdit->clear();
    } else {
        QMessageBox::critical(this, "DB Error", "Failed to add name.");
    }
}

void MainWindow::on_loadButton_clicked()
{
    QString name = Database::getFirstName();
    updateNameLabel(name);
}

void MainWindow::updateNameLabel(const QString& name)
{
    if (name.isEmpty()) {
        ui->nameLabel->setText("No names in database.");
    } else {
        ui->nameLabel->setText("First name: " + name);
    }
}