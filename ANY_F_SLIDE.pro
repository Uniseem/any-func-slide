QT += core gui widgets printsupport

TARGET = AnyFuncSlide
TEMPLATE = app

CONFIG += c++17
DEFINES += _USE_MATH_DEFINES

msvc: QMAKE_CXXFLAGS += /utf-8
macx {
    QMAKE_APPLE_DEVICE_ARCHS = x86_64 arm64
    ICON = app.icns
    QMAKE_INFO_PLIST = Info.plist
}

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

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

unix: LIBS += -lm

RESOURCES += \
    images.qrc
