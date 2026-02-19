#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<qcustomplot.h>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>
#include <functional>
#include <stack>
#include<QString>
#include <QTimer>               // 用于动画定时器
#include <algorithm>            // 用于 std::max_element
#include <cmath>
#include <string>
#include <map>
#include <functional>
#include <stack>
#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include<QImage>
#include <map>
#include <functional>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <map>
#include <functional>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <limits>
#include <sstream>
#include <stdexcept>



#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <map>
#include <cmath>
#include <algorithm>
#include <cctype>



#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <map>
#include <cmath>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <algorithm>
#include <sstream>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
#include <stack>
#include <unordered_set>
#include <cmath>
#include <cctype>
using namespace std;
//以下是输入类：


#include <string>
#include <map>
#include <functional>
#include <stack>
#include <vector>
#include <algorithm>
#include <sstream>
#include <cmath>
#include <limits>
#include <stdexcept>

using namespace std;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    ,
    animationTimer(nullptr)  // 初始化新增成员
    , x(nullptr)
    , y(nullptr)
// ... 其他成员初始化 ...
{
    ui->setupUi(this);
    // 其他初始化代码...
}
class TRAN {
private:
    std::string cur_situation;
    std::vector<std::string> postfix;

    bool parseExpression(const std::string& s);
    void tokenize(const std::string& s, std::vector<std::string>& tokens);
    bool processTokens(std::vector<std::string>& tokens);
    bool infixToPostfix(const std::vector<std::string>& tokens);

    bool isOperator(const std::string& token) const;
    bool isFunction(const std::string& token) const;
    bool isNumber(const std::string& token) const;

    int getPrecedence(const std::string& op) const;
    bool isRightAssociative(const std::string& op) const;

public:
    explicit TRAN(const std::string& s);
    double f(double x) const;
    std::string get_state() const { return cur_situation; }
};

TRAN::TRAN(const std::string& s) : cur_situation("ERROR") {
    if (parseExpression(s)) cur_situation = "SUCCESS";
}

bool TRAN::parseExpression(const std::string& s) {
    std::vector<std::string> tokens;
    tokenize(s, tokens);
    return processTokens(tokens) && infixToPostfix(tokens);
}

void TRAN::tokenize(const std::string& s, std::vector<std::string>& tokens) {
    std::string tmp;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (isspace(c)) continue;

        if (isalnum(c)) {
            tmp += c;
            // 处理连续字母组成的函数名
            while (i+1 < s.size() && isalnum(s[i+1])) {
                tmp += s[++i];
            }
            tokens.push_back(tmp);
            tmp.clear();
        } else if (c == '.' || (isdigit(c) && !tmp.empty())) {
            tmp += c;
        } else {
            if (!tmp.empty()) {
                tokens.push_back(tmp);
                tmp.clear();
            }

            // 处理 e^x 的特殊情况
            if (c == 'e' && i+1 < s.size() && s[i+1] == '^') {
                tokens.push_back("exp");
                i += 1; // 跳过 ^
                tokens.push_back("(");
                if (i+1 < s.size() && s[i+1] == '(') {
                    i++;
                } else {
                    // 添加参数并自动补全括号
                    size_t j = i+1;
                    std::string arg;
                    while (j < s.size() && (isalnum(s[j]) || s[j] == '.')) {
                        arg += s[j++];
                    }
                    tokens.push_back(arg.empty() ? "x" : arg);
                    tokens.push_back(")");
                    i = j-1; // 跳过已处理的字符
                }
            } else {
                tokens.push_back(std::string(1, c));
            }
        }
    }
    if (!tmp.empty()) tokens.push_back(tmp);
}

bool TRAN::processTokens(std::vector<std::string>& tokens) {
    for (size_t i = 0; i+1 < tokens.size(); ++i) {
        const std::string& current = tokens[i];
        const std::string& next = tokens[i+1];

        // 处理隐式乘法，如 2x -> 2*x, 3sin(x) -> 3*sin(x), -2x -> -2*x
        if ((current == ")" || isNumber(current) || current == "x") &&
            (next == "(" || isFunction(next) || next == "x")) {
            tokens.insert(tokens.begin() + i + 1, "*");
        }
    }
    return true;
}

bool TRAN::infixToPostfix(const std::vector<std::string>& tokens) {
    std::stack<std::string> opStack;
    std::vector<std::string> output;

    for (size_t i = 0; i < tokens.size(); ++i) {
        const auto& token = tokens[i];
        if (token == "x" || isNumber(token)) {
            output.push_back(token);
        } else if (isFunction(token)) {
            opStack.push(token);
        } else if (token == ",") {
            while (!opStack.empty() && opStack.top() != "(") {
                output.push_back(opStack.top());
                opStack.pop();
            }
        } else if (isOperator(token)) {
            // 处理一元负号
            bool isUnaryMinus = (token == "-" && (i == 0 ||
                                                  tokens[i-1] == "(" || isOperator(tokens[i-1])));
            if (isUnaryMinus) output.push_back("0");

            while (!opStack.empty() && isOperator(opStack.top()) &&
                   (getPrecedence(opStack.top()) > getPrecedence(token) ||
                    (getPrecedence(opStack.top()) == getPrecedence(token) &&
                     !isRightAssociative(token)))) {
                output.push_back(opStack.top());
                opStack.pop();
            }
            opStack.push(token);
        } else if (token == "(") {
            opStack.push(token);
        } else if (token == ")") {
            while (!opStack.empty() && opStack.top() != "(") {
                output.push_back(opStack.top());
                opStack.pop();
            }
            if (opStack.empty()) return false;
            opStack.pop();
            if (!opStack.empty() && isFunction(opStack.top())) {
                output.push_back(opStack.top());
                opStack.pop();
            }
        } else {
            return false;
        }
    }

    while (!opStack.empty()) {
        if (opStack.top() == "(") return false;
        output.push_back(opStack.top());
        opStack.pop();
    }

    postfix = output;
    return true;
}

bool TRAN::isOperator(const std::string& token) const {
    const static std::vector<std::string> ops = {"+", "-", "*", "/", "^"};
    return std::find(ops.begin(), ops.end(), token) != ops.end();
}

bool TRAN::isFunction(const std::string& token) const {
    const static std::vector<std::string> funcs = {
        "sin", "cos", "tan", "exp", "log", "sqrt", "abs",
        "asin", "acos", "atan", "sinh", "cosh", "tanh", "log10"
    };
    return std::find(funcs.begin(), funcs.end(), token) != funcs.end();
}

bool TRAN::isNumber(const std::string& token) const {
    try {
        size_t pos;
        std::stod(token, &pos);
        return pos == token.size();
    } catch (...) {
        return false;
    }
}

int TRAN::getPrecedence(const std::string& op) const {
    if (op == "^") return 4;
    if (op == "*" || op == "/") return 3;
    if (op == "+" || op == "-") return 2;
    return 0;
}

bool TRAN::isRightAssociative(const std::string& op) const {
    return op == "^";
}

double TRAN::f(double x) const {
    std::stack<double> stack;

    for (const auto& token : postfix) {
        if (token == "x") {
            stack.push(x);
        } else if (isNumber(token)) {
            stack.push(std::stod(token));
        } else if (isOperator(token)) {
            double b = stack.top(); stack.pop();
            double a = stack.top(); stack.pop();
            if (token == "+") stack.push(a + b);
            else if (token == "-") stack.push(a - b);
            else if (token == "*") stack.push(a * b);
            else if (token == "/") stack.push(a / b);
            else if (token == "^") stack.push(std::pow(a, b));
        } else if (isFunction(token)) {
            double a = stack.top(); stack.pop();

            // 处理log(x) 和 log10(x) 的情况
            if (token == "log") {
                if (a <= 0) {
                    throw std::invalid_argument("log(x) is undefined for x <= 0");
                }
                stack.push(std::log(a));
            }
            else if (token == "log10") {
                if (a <= 0) {
                    throw std::invalid_argument("log10(x) is undefined for x <= 0");
                }
                stack.push(std::log10(a));
            }
            else if (token == "sin") stack.push(std::sin(a));
            else if (token == "cos") stack.push(std::cos(a));
            else if (token == "tan") stack.push(std::tan(a));
            else if (token == "exp") stack.push(std::exp(a));
            else if (token == "sqrt") stack.push(std::sqrt(a));
            else if (token == "abs") stack.push(std::abs(a));
            else if (token == "asin") stack.push(std::asin(a));
            else if (token == "acos") stack.push(std::acos(a));
            else if (token == "atan") stack.push(std::atan(a));
            else if (token == "sinh") stack.push(std::sinh(a));
            else if (token == "cosh") stack.push(std::cosh(a));
            else if (token == "tanh") stack.push(std::tanh(a));
        }
    }

    return stack.top();
}

// int main() {
//     // Test 1: f(x) = 2x, f(1)
//     try {
//         TRAN t1("2x");
//         std::cout << "f(1) = " << t1.f(1) << std::endl;
//         std::cout << "State: " << t1.get_state() << std::endl;
//     } catch (const std::exception& e) {
//         std::cout << "Error: " << e.what() << std::endl;
//     }

//     // Test 2: f(x) = -2x, f(1)
//     try {
//         TRAN t2("-2x");
//         std::cout << "f(1) = " << t2.f(1) << std::endl;
//         std::cout << "State: " << t2.get_state() << std::endl;
//     } catch (const std::exception& e) {
//         std::cout << "Error: " << e.what() << std::endl;
//     }

//     // Test 3: f(x) = 3sin(x), f(0)
//     try {
//         TRAN t3("3sin(x)");
//         std::cout << "f(0) = " << t3.f(0) << std::endl;
//         std::cout << "State: " << t3.get_state() << std::endl;
//     } catch (const std::exception& e) {
//         std::cout << "Error: " << e.what() << std::endl;
//     }

//     return 0;
// }
//仿真函数

// void MainWindow::Simulation(int n, double left, double right, TRAN* FYC) {
//     // 清理之前的资源
//     if (animationTimer && animationTimer->isActive()) {
//         animationTimer->stop();
//         delete animationTimer;
//         animationTimer = nullptr;
//     }

//     // 释放之前的内存
//     if (x) { delete[] x; x = nullptr; }
//     if (y) { delete[] y; y = nullptr; }
//     if (v) { delete[] v; v = nullptr; }
//     if (t) { delete[] t; t = nullptr; }

//     // 状态检查
//     if (FYC->get_state() != "SUCCESS") {
//         ui->state->setText(QString::fromStdString(FYC->get_state()));
//         return;
//     }
//     ui->state->setText(QString::fromStdString(FYC->get_state()));

//     // 分配内存
//     x = new double[n+1]{0};
//     y = new double[n+1]{0};
//     v = new double[n+1]{0};
//     t = new double[n+1]{0};

//     double g = 9.81;
//     double h = (right - left) / n;
//     currentFlag = n;

//     // 计算路径和速度
//     for (int i = 0; i <= n; i++) {
//         x[i] = left + h * i;
//         y[i] = FYC->f(x[i]);

//         if (i > 0) {
//             if ((g * (y[i-1] - y[i]) + v[i-1] * v[i-1]) > 0) {
//                 v[i] = sqrt(g * (y[i-1] - y[i]) + v[i-1] * v[i-1]);
//             } else {
//                 currentFlag = std::max(0, i-1);
//                 break;
//             }
//             t[i] = t[i-1] + sqrt(h * h + (y[i-1] - y[i]) * (y[i-1] - y[i])) / v[i];
//         }
//     }

//     // 绘制曲线
//     ui->XY->clearGraphs();

//     // 主曲线
//     ui->XY->addGraph();
//     ui->XY->graph(0)->setData(QVector<double>(x, x + currentFlag + 1),
//                               QVector<double>(y, y + currentFlag + 1));
//     ui->XY->graph(0)->setPen(QPen(Qt::blue, 2));
//     ui->XY->graph(0)->setName("y-x曲线");

//     // 小球图形
//     QCPGraph *ball = ui->XY->addGraph();
//     ball->setLineStyle(QCPGraph::lsNone);
//     ball->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssDisc, 12));
//     ball->setPen(QPen(Qt::red));
//     ball->setBrush(QBrush(Qt::red));

//     // 设置初始位置
//     QVector<double> ballPosX = {x[0]};
//     QVector<double> ballPosY = {y[0]};
//     ball->setData(ballPosX, ballPosY);

//     // 坐标轴设置
//     ui->XY->xAxis->setLabel("x");
//     ui->XY->yAxis->setLabel("y");
//     ui->XY->xAxis->setRange(*std::min_element(x, x + currentFlag + 1),
//                             *std::max_element(x, x + currentFlag + 1));

//     double y_min = *std::min_element(y, y + currentFlag + 1);
//     double y_max = *std::max_element(y, y + currentFlag + 1);
//     double y_range = y_max - y_min;
//     ui->XY->yAxis->setRange(y_min - y_range * 0.1, y_max + y_range * 0.1);

//     ui->XY->legend->setVisible(true);
//     ui->XY->replot();

//     // 动画定时器
//     animationTimer = new QTimer(this);
//     connect(animationTimer, &QTimer::timeout, this, [=]() {
//         double currentTime = elapsedTimer.elapsed() / 1000.0;
//         double totalTime = t[currentFlag];

//         if (currentTime >= totalTime) {
//             QVector<double> finalPosX = {x[currentFlag]};
//             QVector<double> finalPosY = {y[currentFlag]};
//             ball->setData(finalPosX, finalPosY);
//             ui->XY->replot();
//             animationTimer->stop();
//             return;
//         }

//         int segment = 1;
//         while (segment <= currentFlag && t[segment] < currentTime) {
//             segment++;
//         }
//         segment = std::min(segment, currentFlag);

//         double ratio = (currentTime - t[segment-1]) / (t[segment] - t[segment-1]);
//         double ballX = x[segment-1] + ratio * (x[segment] - x[segment-1]);
//         double ballY = y[segment-1] + ratio * (y[segment] - y[segment-1]);

//         QVector<double> currentPosX = {ballX};
//         QVector<double> currentPosY = {ballY};
//         ball->setData(currentPosX, currentPosY);
//         ui->XY->replot();
//     });

//     // 启动动画
//     elapsedTimer.restart();
//     animationTimer->start(16);
// }
// MainWindow::MainWindow(QWidget *parent)
//     : QMainWindow(parent)
//     , ui(new Ui::MainWindow)
// {
//     ui->setupUi(this);
// }
void MainWindow::Simulation(int n, double left, double right, TRAN* FYC) {
    // 清理之前的资源
    if (animationTimer && animationTimer->isActive()) {
        animationTimer->stop();
        delete animationTimer;
        animationTimer = nullptr;
    }

    // 释放之前的内存
    if (x) { delete[] x; x = nullptr; }
    if (y) { delete[] y; y = nullptr; }
    if (v) { delete[] v; v = nullptr; }
    if (t) { delete[] t; t = nullptr; }

    // 状态检查
    if (FYC->get_state() != "SUCCESS") {
        ui->state->setText(QString::fromStdString(FYC->get_state()));
        return;
    }
    ui->state->setText(QString::fromStdString(FYC->get_state()));

    // 分配内存 - 完整范围
    x = new double[n+1]{0};
    y = new double[n+1]{0};
    v = new double[n+1]{0};
    t = new double[n+1]{0};

    double g = 9.81;
    double h = (right - left) / n;
    currentFlag = n;

    // 计算完整范围的函数值
    for (int i = 0; i <= n; i++) {
        x[i] = left + h * i;
        y[i] = FYC->f(x[i]);
    }

    // 计算有效运动范围
    for (int i = 1; i <= n; i++) {
        if ((2*g * (y[i-1] - y[i]) + v[i-1] * v[i-1]) > 0) {
            v[i] = sqrt(2*g * (y[i-1] - y[i]) + v[i-1] * v[i-1]);
            t[i] = t[i-1] + sqrt(h * h + (y[i-1] - y[i]) * (y[i-1] - y[i])) / v[i];
        } else {
            currentFlag = std::max(0, i-1);
            break;
        }
    }
    //double v2v=0;
    //v2v=sqrt(2*g*(y[0]-y[n])+0.0001);
   // double gapp=0;//误差
    //if(v2v>0.03){
     //  gapp=fabs(v[n]-v2v)/v2v;
    //}
    QString timeall=QString::number(t[currentFlag],'f',6);//时间
    QString v1=QString::number(v[currentFlag],'f',6);//实际末速度
    //QString v2=QString::number(v2v,'f',6);//理论末速度
    timeall=timeall+"(s)";
    v1=v1+"(m/s)";

    //QString gap=QString::number(100*gapp,'f',6);//相对误差
    //gap=gap+"%";
     ui->time->setText(timeall);
    ui->v1->setText(v1);
    // ui->v2->setText(v2);
     // ui->gap->setText(gap);





    // 绘制完整函数曲线
    ui->XY->clearGraphs();

    // 1. 先绘制完整曲线（灰色虚线）
    ui->XY->addGraph();
    ui->XY->graph(0)->setData(QVector<double>(x, x + n + 1),
                              QVector<double>(y, y + n + 1));
    ui->XY->graph(0)->setPen(QPen(Qt::gray, 1, Qt::DashLine));
    ui->XY->graph(0)->setName("完整曲线");

    // 2. 绘制有效运动范围的曲线（蓝色实线）
    ui->XY->addGraph();
    ui->XY->graph(1)->setData(QVector<double>(x, x + currentFlag + 1),
                              QVector<double>(y, y + currentFlag + 1));
    ui->XY->graph(1)->setPen(QPen(Qt::blue, 2));
    ui->XY->graph(1)->setName("有效路径");

    // 3. 添加小球图形
    QCPGraph *ball = ui->XY->addGraph();
    ball->setLineStyle(QCPGraph::lsNone);
    ball->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssDisc, 12));
    ball->setPen(QPen(Qt::red));
    ball->setBrush(QBrush(Qt::red));
    ball->setName("小球");

    // 设置初始位置
    QVector<double> ballPosX = {x[0]};
    QVector<double> ballPosY = {y[0]};
    ball->setData(ballPosX, ballPosY);

    // 坐标轴设置（基于完整范围）
    ui->XY->xAxis->setLabel("x");
    ui->XY->yAxis->setLabel("y");
    ui->XY->xAxis->setRange(left, right);

    double y_min = *std::min_element(y, y + n + 1);
    double y_max = *std::max_element(y, y + n + 1);
    double y_range = y_max - y_min;
    ui->XY->yAxis->setRange(y_min - y_range * 0.1, y_max + y_range * 0.1);

    ui->XY->legend->setVisible(true);
    ui->XY->replot();

    // 动画定时器（只在有效范围内运动）
    animationTimer = new QTimer(this);
    connect(animationTimer, &QTimer::timeout, this, [=]() {
        if (currentFlag <= 0) return;

        double currentTime = elapsedTimer.elapsed() / 1000.0;
        double totalTime = t[currentFlag];

        if (currentTime >= totalTime) {
            QVector<double> finalPosX = {x[currentFlag]};
            QVector<double> finalPosY = {y[currentFlag]};
            ball->setData(finalPosX, finalPosY);
            ui->XY->replot();
            animationTimer->stop();
            return;
        }

        int segment = 1;
        while (segment <= currentFlag && t[segment] < currentTime) {
            segment++;
        }
        segment = std::min(segment, currentFlag);

        double ratio = (currentTime - t[segment-1]) / (t[segment] - t[segment-1]);
        double ballX = x[segment-1] + ratio * (x[segment] - x[segment-1]);
        double ballY = y[segment-1] + ratio * (y[segment] - y[segment-1]);

        QVector<double> currentPosX = {ballX};
        QVector<double> currentPosY = {ballY};
        ball->setData(currentPosX, currentPosY);
        ui->XY->replot();
    });

    // 启动动画
    elapsedTimer.restart();
    animationTimer->start(16);
}
MainWindow::~MainWindow()
{
    delete ui;
    // if (animationTimer) {
    //     animationTimer->stop();
    //     delete animationTimer;
    // }
    // if (x) delete[] x;
    // if (y) delete[] y;
    // if (v) delete[] v;
    // if (t) delete[] t;
}

void MainWindow::on_beginButtom_clicked()
{
    QString s=ui->input_f->text();//输入函数
    string s1=s.toStdString();
    double lx=ui->input_left->text().toDouble();
    double rx=ui->input_right->text().toDouble();//获得范围
    int n=ui->get_n->text().toInt();//获得切片数
    TRAN FYC(s1);//构造
    MainWindow::Simulation(n,lx,rx,&FYC);//运行
}


// 在头文件中添加（如 mainwindow.h）
#include <QGraphicsView>
#include <QWheelEvent>

class ImageViewer : public QGraphicsView {
public:
    ImageViewer(QWidget *parent = nullptr) : QGraphicsView(parent) {
        setRenderHint(QPainter::SmoothPixmapTransform, true);
        setDragMode(ScrollHandDrag); // 拖拽查看
    }

protected:
    void wheelEvent(QWheelEvent *event) override {
        // 按住Ctrl时缩放，否则正常滚动
        if (event->modifiers() & Qt::ControlModifier) {
            double scaleFactor = event->angleDelta().y() > 0 ? 1.1 : 0.9;
            scale(scaleFactor, scaleFactor);
        } else {
            QGraphicsView::wheelEvent(event);
        }
    }
};

void MainWindow::on_toolButton_clicked() {
    // 1. 加载图片
    QImage image(":/new/prefix1/document_00(1).jpg");
    if (image.isNull()) {
        QMessageBox::warning(this, "错误", "无法加载图片！");
        return;
    }

    // 2. 创建智能尺寸窗口
    QDialog *imageWindow = new QDialog(this);
    imageWindow->setWindowTitle("图片查看器 (Ctrl+滚轮缩放)");
    imageWindow->setAttribute(Qt::WA_DeleteOnClose);

    // 3. 设置图形视图
    ImageViewer *view = new ImageViewer(imageWindow);
    QGraphicsScene *scene = new QGraphicsScene(view);
    scene->addPixmap(QPixmap::fromImage(image));
    view->setScene(scene);

    // 4. 计算最佳窗口尺寸（不超过屏幕70%）
    QSize screenSize = QApplication::primaryScreen()->availableGeometry().size();
    QSize imageSize = image.size();
    QSize windowSize = imageSize.scaled(screenSize * 0.7, Qt::KeepAspectRatio);

    // 5. 设置布局
    QVBoxLayout *layout = new QVBoxLayout(imageWindow);
    layout->setContentsMargins(0, 0, 0, 0); // 去除边距
    layout->addWidget(view);
    imageWindow->resize(windowSize);

    // 6. 显示窗口
    imageWindow->show();
}
