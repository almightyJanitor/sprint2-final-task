#include "mainwindow.h"
#include "calculator.h"
#include "ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {

    ui->setupUi(this);

    ui->l_result->setText("0");
    ui->l_memory->setText("");
    ui->l_formula->setText("");

    cached_number_= "";
    saved_number_ = "";
    saved_number_flag_ = false;

    active_number_ =0.0;
    new_number_input_flag_ = true;
    current_operation_ = Calculator::Operation::NO_OPERATION;

    connect(ui->tb_zero, &QPushButton::clicked, this, &MainWindow::ZeroIsClicked);
    connect(ui->tb_one, &QPushButton::clicked, this, &MainWindow::OneIsClicked);
    connect(ui->tb_two, &QPushButton::clicked, this, &MainWindow::TwoIsClicked);
    connect(ui->tb_three, &QPushButton::clicked, this, &MainWindow::ThreeIsClicked);
    connect(ui->tb_four, &QPushButton::clicked, this, &MainWindow::FourIsClicked);
    connect(ui->tb_five, &QPushButton::clicked, this, &MainWindow::FiveIsClicked);
    connect(ui->tb_six, &QPushButton::clicked, this, &MainWindow::SixIsClicked);
    connect(ui->tb_seven, &QPushButton::clicked, this, &MainWindow::SevenIsClicked);
    connect(ui->tb_eight, &QPushButton::clicked, this, &MainWindow::EightIsClicked);
    connect(ui->tb_nine, &QPushButton::clicked, this, &MainWindow::NineIsClicked);

    connect(ui->tb_comma, &QPushButton::clicked, this, &MainWindow::AddComma);
    connect(ui->tb_negate, &QPushButton::clicked, this, &MainWindow::NegateNumber);
    connect(ui->tb_backspace, &QPushButton::clicked, this, &MainWindow::ClearSymbol);

    connect(ui->tb_power, &QPushButton::clicked, this, &MainWindow::SetPowerOperator);
    connect(ui->tb_add, &QPushButton::clicked, this, &MainWindow::SetAdditionOperator);
    connect(ui->tb_substract, &QPushButton::clicked, this, &MainWindow::SetSubstractionOperator);
    connect(ui->tb_multiplicate, &QPushButton::clicked, this, &MainWindow::SetMultiplicationOperator);
    connect(ui->tb_divide, &QPushButton::clicked, this, &MainWindow::SetDivisionOperator);
    connect(ui->tb_equal, &QPushButton::clicked, this, &MainWindow::RunOperator);

    connect(ui->tb_reset, &QPushButton::clicked, this, &MainWindow::ResetCalculations);
    connect(ui->tb_mc, &QPushButton::clicked, this, &MainWindow::ClearMemory);
    connect(ui->tb_ms, &QPushButton::clicked, this, &MainWindow::SaveNumber);
    connect(ui->tb_mr, &QPushButton::clicked, this, &MainWindow::LoadNumber);
}

MainWindow::~MainWindow() {
    delete ui;
}

///     Number input        ///
void MainWindow::AddText(const QString& suffix)
{
    QString result = ui->l_result->text();
    if(new_number_input_flag_){
        result = suffix;
        new_number_input_flag_ = false;
    } else{
        if(result =='0'){
            result = suffix;
            new_number_input_flag_ = false;
        } else if(result =="-0"){
            result = '-'+suffix;
            new_number_input_flag_ = false;
        } else {
            result += suffix;
        }
    }
    ui->l_result->setText(result);
}

//void MainWindow::SetText(const QString& text){
//    return;
//}

void MainWindow::ZeroIsClicked(){
    AddText("0");
}

void MainWindow::OneIsClicked(){
    AddText("1");
}

void MainWindow::TwoIsClicked(){
    AddText("2");
}

void MainWindow::ThreeIsClicked(){
    AddText("3");
}

void MainWindow::FourIsClicked(){
    AddText("4");
}

void MainWindow::FiveIsClicked(){
    AddText("5");
}

void MainWindow::SixIsClicked(){
    AddText("6");
}

void MainWindow::SevenIsClicked(){
    AddText("7");
}

void MainWindow::EightIsClicked(){
    AddText("8");
}

void MainWindow::NineIsClicked(){
    AddText("9");
}

void MainWindow::AddComma()
{
    if (!ui->l_result->text().contains('.')){
        if(new_number_input_flag_){
            ui->l_result->setText("0.");
        } else {
            ui->l_result->setText(ui->l_result->text()+'.');
        }
        new_number_input_flag_ = false;
    }
}

void MainWindow::NegateNumber()
{
    QString result = ui->l_result->text();
    if( result[0]!= '-'){
        ui->l_result->setText('-' + result);
    } else if(result[0] == '-'){
        ui->l_result->setText(result.remove(0,1));
    }
}

void MainWindow::ClearSymbol()
{
    QString result = ui->l_result->text();
    if (result == "0" || result == "-0") {
        return;
    }
    if (result[0] =='-' && result.length() == 2){
        result = "-0";
        new_number_input_flag_ = true;
    } else if (result[0] !='-' && result.length() == 1){
        result = "0";
        new_number_input_flag_ = true;
    } else {
        result.chop(1);
    }
    ui->l_result->setText(result);
}

//     Operators and saving        //

QString OpToString(Calculator::Operation op)
{
    switch(op) {
    case Calculator::Operation::NO_OPERATION: return "";
    case Calculator::Operation::ADDITION: return " + ";
    case Calculator::Operation::DIVISION: return " ÷ ";
    case Calculator::Operation::MULTIPLICATION: return " × ";
    case Calculator::Operation::SUBSTRACTION: return " − ";
    case Calculator::Operation::POWER: return " ^ ";
    }
}

void MainWindow::SetOperation(Calculator::Operation op)
{
    current_operation_ = op;
    cached_number_ = ui->l_result->text();
    new_number_input_flag_ = true;
    ui->l_formula->setText(ui->l_result->text()+ OpToString(op));
}

void MainWindow::RunOperator()
{
    if(current_operation_ == Calculator::Operation::NO_OPERATION){
        return;
    }

    ui->l_formula->setText(ui->l_formula->text() + ui->l_result->text() +" =");

    switch(current_operation_){
    case Calculator::Operation::ADDITION:
        active_number_ = Calculator::Add(cached_number_,ui->l_result->text());
        break;
    case Calculator::Operation::SUBSTRACTION:
        active_number_ = Calculator::Sub(cached_number_,ui->l_result->text());
        break;
    case Calculator::Operation::DIVISION:
        active_number_ = Calculator::Div(cached_number_,ui->l_result->text());
        break;
    case Calculator::Operation::MULTIPLICATION:
        active_number_ = Calculator::Mul(cached_number_,ui->l_result->text());
        break;
    case Calculator::Operation::POWER:
        active_number_ = Calculator::Pow(cached_number_,ui->l_result->text());
        break;
    default:
        return;
    }

    ui->l_result->setText(QString::number(active_number_));
    current_operation_=Calculator::Operation::NO_OPERATION;
    new_number_input_flag_ = true;
    cached_number_ = "";
}

void MainWindow::SetAdditionOperator()
{
    SetOperation(Calculator::Operation::ADDITION);
}

void MainWindow::SetSubstractionOperator()
{
    SetOperation(Calculator::Operation::SUBSTRACTION);
}
void MainWindow::SetMultiplicationOperator()
{
    SetOperation(Calculator::Operation::MULTIPLICATION);
}
void MainWindow::SetDivisionOperator()
{
    SetOperation(Calculator::Operation::DIVISION);
}
void MainWindow::SetPowerOperator()
{
    SetOperation(Calculator::Operation::POWER);
}

void MainWindow::ResetCalculations()
{
    current_operation_=Calculator::Operation::NO_OPERATION;
    cached_number_ = "";
    ui->l_result->setText("0");
    ui->l_formula->setText("");
    active_number_ =0.f;
    new_number_input_flag_ = true;
}

void MainWindow::SaveNumber()
{
    saved_number_= ui->l_result->text();
    ui->l_memory->setText("M");
    saved_number_flag_ = true;
}
void MainWindow::ClearMemory()
{
    saved_number_="";
    ui->l_memory->setText("");
    saved_number_flag_ = false;
}
void MainWindow::LoadNumber()
{
    if(!saved_number_flag_){
        return;
    }
    ui->l_result->setText(saved_number_);

}
