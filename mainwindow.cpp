#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QGraphicsDropShadowEffect>
#include <QJSEngine>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    ,isResultReady(false)
{
    ui->setupUi(this);

    ui->lineEdit_2->setReadOnly(true);
    ui->lineEdit_2->setStyleSheet("background-color: #f0fff0; border: 3px solid black; border-radius: 4px");
    ui->lineEdit->setStyleSheet("background-color: #fff8dc; border: 3px solid black; border-radius: 4px");

    ui->lineEdit->setText(ui->lineEdit->text() + ' ');

    QString whiteBtnStyle =
        "QPushButton {"
        "    background-color: #ffffff;"
        "    color: black;"
        "    border-radius: 8px;"
        "    margin: 4px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #e6f0fa;"
        "}";

    QString clearBtnStyle =
        "QPushButton {"
        "    background-color: #ff6b6b;"
        "    color: white;"
        "    border-radius: 8px;"
        "    margin: 4px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #ff4a4a;"
        "}";

    QString equalBtnStyle =
        "QPushButton {"
        "    background-color: #4CAF50;"
        "    color: white;"
        "    border-radius: 8px;"
        "    margin: 4px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #45a049;"
        "}";

    QList<QPushButton*> whiteButtons = {
        ui->btn0, ui->btn1, ui->btn2, ui->btn3, ui->btn4,
        ui->btn5, ui->btn6, ui->btn7, ui->btn8, ui->btn9,
        ui->btnPlus, ui->btnMinus, ui->btnMultiply, ui->btnDivide,
        ui->btnPow, ui->btnDot, ui->btnL_Par, ui->btnR_Par
    };
    for (QPushButton* btn : whiteButtons) {
        btn->setStyleSheet(whiteBtnStyle);
    }

    ui->btnClear->setStyleSheet(clearBtnStyle);
    ui->btnEqual->setStyleSheet(equalBtnStyle);

    auto addShadow = [](QWidget* w) {
        QGraphicsDropShadowEffect* effect = new QGraphicsDropShadowEffect;
        effect->setBlurRadius(15);
        effect->setColor(QColor(0, 0, 0, 80));
        effect->setOffset(3, 4);
        w->setGraphicsEffect(effect);
    };

    for (QPushButton* btn : whiteButtons) {
        addShadow(btn);
    }
    addShadow(ui->btnClear);
    addShadow(ui->btnEqual);
}


MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_btn1_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + "1");
}

void MainWindow::on_btn2_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + "2");
}

void MainWindow::on_btn3_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + "3");
}

void MainWindow::on_btn4_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + "4");
}

void MainWindow::on_btn5_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + "5");
}

void MainWindow::on_btn6_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + "6");
}

void MainWindow::on_btn7_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + "7");
}

void MainWindow::on_btn8_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + "8");
}

void MainWindow::on_btn9_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + "9");
}

void MainWindow::on_btn0_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + "0");
}

void MainWindow::on_btnPlus_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + '+');
}

void MainWindow::on_btnMinus_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + '-');
}

void MainWindow::on_btnMultiply_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + '*');
}

void MainWindow::on_btnDivide_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + '/');
}

void MainWindow::on_btnClear_clicked()
{
    ui->lineEdit->clear();
    ui->lineEdit->setText(ui->lineEdit->text() + ' ');
    ui->lineEdit_2->clear();
    isResultReady = false;
}

void MainWindow::on_btnEqual_clicked()
{
    QString expression = ui->lineEdit->text().trimmed();
/*
    int pos = -1;
    QChar op;

    if (expression.contains('+'))
    {
        pos = expression.indexOf('+');
        op = '+';
    }
    else if (expression.contains('-'))
    {
        pos = expression.indexOf('-');
        op = '-';
    }
    else if (expression.contains('*'))
    {
        pos = expression.indexOf('*');
        op = '*';
    }
    else if (expression.contains('/'))
    {
        pos = expression.indexOf('/');
        op = '/';
    }

    if (pos == -1)
    {
        return ;
    }

    QString leftStr = expression.left(pos);
    QString rightStr = expression.mid(pos+1);

    double left = leftStr.toDouble();
    double right = rightStr.toDouble();
    double result = 0;

    if (op == '+')
    {
        result = left + right;

    }
    else if (op == '-')
    {
        result = left - right;
    }
    else if (op == '*')
    {
        result = left * right;
    }
    else if (op == '/')
    {
        if (right == 0)
        {
            ui->lineEdit->setText("Error!The dividend is zero!");
            return;
        }
        result = left / right;
    }

    ui->lineEdit->setText(QString::number(result));
*/
    if (expression.isEmpty())
    {
        return ;
    }

    expression.replace("^","**");

    QJSEngine engine;
    QJSValue result = engine.evaluate(expression);

    if (result.isError())
    {
        ui->lineEdit_2->setText("ERROR ");
        return ;
    }

    double value = result.toNumber();
    if (!std::isfinite(value))
    {
        ui->lineEdit_2->setText("ERROR ");
        return;
    }

    if (std::floor(value) ==value)
    {
        ui->lineEdit_2->setText(QString::number(static_cast<int>(value)) + " ");
    }
    else
    {
        ui->lineEdit_2->setText(QString::number(value,'g',10) + " ");
    }
    isResultReady = true;
}

void MainWindow::on_btnDot_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + '.');
}

void MainWindow::on_btnL_Par_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + '(');
}

void MainWindow::on_btnR_Par_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + ')');
}

void MainWindow::on_btnPow_clicked()
{
    checkAndClear();
    ui->lineEdit->setText(ui->lineEdit->text() + '^');
}

void MainWindow::checkAndClear()
{
    if (isResultReady)
    {
        ui->lineEdit->clear();
        ui->lineEdit->setText(ui->lineEdit->text() + ' ');
        ui->lineEdit_2->clear();
        isResultReady = false;
    }
}
