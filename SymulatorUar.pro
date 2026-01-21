QT       += core gui printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    arxsettingsdialog.cpp \
    generator.cpp \
    generatordialog.cpp \
    main.cpp \
    mainwindow.cpp \
    modelarx.cpp \
    prostyuar.cpp \
    qcustomplot.cpp \
    regulatoronoff.cpp \
    regulatorpid.cpp \
    testy_uar.cpp \
    uarservice.cpp

HEADERS += \
    arxsettingsdialog.h \
    generator.h \
    generatordialog.h \
    mainwindow.h \
    modelarx.h \
    prostyuar.h \
    qcustomplot.h \
    regulatoronoff.h \
    regulatorpid.h \
    testy_uar.h \
    uarservice.h

FORMS += \
    arxsettingsdialog.ui \
    generatordialog.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
