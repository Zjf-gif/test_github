#-------------------------------------------------
#
# 诊疗测试系统 (hospital)
# Qt Creator 4.15.0 (Community) + Qt 5.15.2 + qmake
#
# 分层结构：
#   Model     数据访问层：DatabaseManager / UserModel / PatientModel / DoctorModel
#             / DepartmentModel / OperLogModel
#   ViewModel 视图适配层：LoginViewModel / PatientViewModel / DoctorViewModel
#             / DepartmentViewModel / OperLogViewModel / PatientTableModel 等
#   View      UI 层：LoginDialog / WelcomeWindow / PatientWindow / DoctorWindow
#             / DepartmentWindow / OperLogWindow / PatientEditDialog 等
#
#-------------------------------------------------

QT       += core gui widgets sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

TARGET   = hospital
TEMPLATE = app

# 源码统一 UTF-8 编码（按编译器区分：MSVC 用 /utf-8，GCC/MinGW 用 -finput-charset/-fexec-charset）
msvc: QMAKE_CXXFLAGS += /utf-8
!msvc: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8

DEFINES += QT_DEPRECATED_WARNINGS

# 选做模块开关（注释掉即可关闭医生/科室/日志模块）
DEFINES += ENABLE_OPTIONAL_MODULES

INCLUDEPATH += $$PWD

# ---------------- Model 层（数据访问） ----------------
HEADERS += \
    model/databasemanager.h \
    model/usermodel.h \
    model/patientmodel.h \
    model/doctormodel.h \
    model/departmentmodel.h \
    model/operlogmodel.h

SOURCES += \
    model/databasemanager.cpp \
    model/usermodel.cpp \
    model/patientmodel.cpp \
    model/doctormodel.cpp \
    model/departmentmodel.cpp \
    model/operlogmodel.cpp

# ---------------- ViewModel 层（视图适配） ----------------
HEADERS += \
    viewmodel/logviewmodel.h \
    viewmodel/patienttablemodel.h \
    viewmodel/patientviewmodel.h \
    viewmodel/doctortablemodel.h \
    viewmodel/doctorviewmodel.h \
    viewmodel/departmenttablemodel.h \
    viewmodel/departmentviewmodel.h \
    viewmodel/operlogtablemodel.h \
    viewmodel/operlogviewmodel.h

SOURCES += \
    viewmodel/logviewmodel.cpp \
    viewmodel/patienttablemodel.cpp \
    viewmodel/patientviewmodel.cpp \
    viewmodel/doctortablemodel.cpp \
    viewmodel/doctorviewmodel.cpp \
    viewmodel/departmenttablemodel.cpp \
    viewmodel/departmentviewmodel.cpp \
    viewmodel/operlogtablemodel.cpp \
    viewmodel/operlogviewmodel.cpp

# ---------------- View 层（UI） ----------------
HEADERS += \
    view/logindialog.h \
    view/welcomewindow.h \
    view/patientwindow.h \
    view/patienteditdialog.h \
    view/doctorwindow.h \
    view/doctoreditdialog.h \
    view/departmentwindow.h \
    view/departmenteditdialog.h \
    view/operlogwindow.h

SOURCES += \
    view/logindialog.cpp \
    view/welcomewindow.cpp \
    view/patientwindow.cpp \
    view/patienteditdialog.cpp \
    view/doctorwindow.cpp \
    view/doctoreditdialog.cpp \
    view/departmentwindow.cpp \
    view/departmenteditdialog.cpp \
    view/operlogwindow.cpp

FORMS += \
    view/logindialog.ui \
    view/welcomewindow.ui \
    view/patientwindow.ui \
    view/patienteditdialog.ui \
    view/doctorwindow.ui \
    view/doctoreditdialog.ui \
    view/departmentwindow.ui \
    view/departmenteditdialog.ui \
    view/operlogwindow.ui

# ---------------- 公共资源 ----------------
HEADERS += \
    common/appstyle.h \
    common/tableutils.h

SOURCES += \
    common/appstyle.cpp \
    common/tableutils.cpp

SOURCES += \
    main.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
unix:!android:!qnx: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
FORMS += view/registerdialog.ui
HEADERS += view/RegisterDialog.h
SOURCES += view/RegisterDialog.cpp
