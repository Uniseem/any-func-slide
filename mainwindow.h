#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QTimer>
#include <QElapsedTimer>
#include <QVector>
#include <algorithm>
#include <cmath>
#include <QLabel>
#include <QPixmap>
#include "qcustomplot.h"
class TRAN;
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void Simulation(int n,double left,double right,TRAN*FYC);



private slots:
    void on_beginButtom_clicked();

    void on_toolButton_clicked();

private:
    QTimer* animationTimer = nullptr;
    QElapsedTimer elapsedTimer;
    double* x = nullptr;
    double* y = nullptr;
    double* v = nullptr;
    double* t = nullptr;
    int currentFlag = 0;
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
