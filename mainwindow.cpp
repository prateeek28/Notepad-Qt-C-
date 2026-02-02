#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFile>
#include<QFileDialog>
#include<QTextStream>
#include<QMessageBox>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setCentralWidget(ui->textEdit);
    applyLightTheme();



}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_actionNew_triggered()
{
file_path = "";
ui->textEdit->setText("");
}


void MainWindow::on_actionOpen_triggered()
{
  QString file_name = QFileDialog::getOpenFileName(this,"open the file");
  QFile file(file_name);
  file_path = file_name;
  if(!file.open(QFile::ReadOnly | QFile::Text)){
      QMessageBox::warning(this,"..","file not open");
      return;
  }
  QTextStream in(&file);
  QString text = in.readAll();
  ui->textEdit->setText(text);
  file.close();

}


void MainWindow::on_actionSave_triggered()
{

    QFile file(file_path);
    if(!file.open(QFile::WriteOnly | QFile::Text)){
        QMessageBox::warning(this,"..","file not open");
        return;
    }
    QTextStream out(&file);
    QString text = ui->textEdit->toPlainText();
    out<<text;
    file.flush();
    file.close();
}


void MainWindow::on_actionSave_as_triggered()
{
    QString file_name = QFileDialog::getSaveFileName(this,"open the file");
    QFile file(file_name);
    file_path = file_name;
    if(!file.open(QFile::WriteOnly | QFile::Text)){
        QMessageBox::warning(this,"..","file not open");
        return;
    }
    QTextStream out(&file);
    QString text = ui->textEdit->toPlainText();
    out<<text;
    file.flush();
    file.close();
}


void MainWindow::on_actionCut_triggered()
{
    ui->textEdit->cut();

}


void MainWindow::on_actionCopy_triggered()
{
    ui->textEdit->copy();
}


void MainWindow::on_actionPaste_triggered()
{
    ui->textEdit->paste();
}


void MainWindow::on_actionRedo_triggered()
{
    ui->textEdit->redo();
}


void MainWindow::on_actionUndo_triggered()
{
    ui->textEdit->undo();
}


void MainWindow::on_actionAboutNotepad_triggered()
{
    QString about_text;
    about_text = "Author : Prateek Narkhede\n";
    about_text += "Date : 1-12-2025\n";
    about_text += "(C) Notepad (R)\n";
QMessageBox::about(this,"About Notepad", about_text);
}

void MainWindow::applyDarkTheme()
{
    setStyleSheet(R"(
        QMainWindow {
            background-color: #2b2b2b;
        }
        QTextEdit {
            background-color: #1e1e1e;
            color: #ffffff;
            font-family: Consolas;
            font-size: 14px;
            border: none;
        }
        QMenuBar, QMenu {
            background-color: #333333;
            color: white;
        }
        QMenu::item:selected {
            background-color: #555555;
        }
    )");
}

void MainWindow::applyLightTheme()
{
    setStyleSheet(R"(
        QMainWindow {
            background-color: #ffffff;
        }
        QTextEdit {
            background-color: #ffffff;
            color: #000000;
            font-family: Consolas;
            font-size: 14px;
            border: none;
        }
    )");
}


void MainWindow::on_actionDark_triggered()
{
     applyDarkTheme();
}


void MainWindow::on_actionLight_triggered()
{
    applyLightTheme();
}

