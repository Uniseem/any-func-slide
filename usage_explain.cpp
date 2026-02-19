#include "usage_explain.h"
#include "ui_usage_explain.h"

usage_explain::usage_explain(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::usage_explain)
{
    ui->setupUi(this);
}

usage_explain::~usage_explain()
{
    delete ui;
}
