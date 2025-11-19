#pragma once

#include "calculator.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:

private:
    //  Variables   //
    Ui::MainWindow* ui;
    Calculator::Operation current_operation_;
    Calculator::Number active_number_;
    QString saved_number_;
    QString cached_number_;

    //Calculator* calculator_; // решил отказаться - в классе только статическе методы и enum операторов
    //QString input_number_; // решил отказаться - функционально хуже не стало
    // минус лишний шаг, для ввода и так есть рабочий контейнер

    //  Flags //
    bool new_number_input_flag_;
    bool cached_number_flag_;
    bool saved_number_flag_;

    //  Functions   //

    // void SetText(const QString& text); решил отказаться:
    //  В имплементации в соответствии с описанием не вижу проблем,
    //  но имхо базовую нормализацию ввода нелогично отделять от ввода
    void AddText(const QString& suffix);

    // Operators ///
    void SetOperation(Calculator::Operation op);
    void RunOperator();
    void SetAdditionOperator();
    void SetSubstractionOperator();
    void SetMultiplicationOperator();
    void SetDivisionOperator();
    void SetPowerOperator();

    void ResetCalculations();
    void ClearMemory();
    void SaveNumber();
    void LoadNumber();

    // Buttons //
    void ZeroIsClicked();
    void OneIsClicked();
    void TwoIsClicked();
    void ThreeIsClicked();
    void FourIsClicked();
    void FiveIsClicked();
    void SixIsClicked();
    void SevenIsClicked();
    void EightIsClicked();
    void NineIsClicked();
    void NegateNumber();
    void AddComma();
    void ClearSymbol();
};
