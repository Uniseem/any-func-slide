QT += core gui widgets printsupport  # QCustomPlot 必需模块
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets printsupport

CONFIG += c++17

# 禁用过时API（可选）
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000

# 源文件和头文件
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    qcustomplot.cpp \
    usage_explain.cpp

HEADERS += \
    mainwindow.h \
    qcustomplot.h \
    usage_explain.h

FORMS += \
    mainwindow.ui \
    usage_explain.ui

# 部署规则
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# # QCustomPlot 配置（假设源码在项目目录下）
# INCLUDEPATH += $$PWD
# SOURCES += $$PWD/qcustomplot.cpp
# HEADERS += $$PWD/qcustomplot.h

# 数学库链接（标准数学函数）
LIBS += -lm

# 已移除的OpenGL相关库：
# LIBS += -lglut -lGLU (已删除)

DISTFILES +=

RESOURCES += \
    images.qrc
