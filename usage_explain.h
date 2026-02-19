#ifndef USAGE_EXPLAIN_H
#define USAGE_EXPLAIN_H

#include <QMainWindow>

namespace Ui {
class usage_explain;
}

class usage_explain : public QMainWindow
{
    Q_OBJECT

public:
    explicit usage_explain(QWidget *parent = nullptr);
    ~usage_explain();

private:
    Ui::usage_explain *ui;
};

#endif // USAGE_EXPLAIN_H
