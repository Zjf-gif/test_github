#include "view/welcomewindow.h"
#include "ui_welcomewindow.h"

#include "common/appstyle.h"
#include "view/departmentwindow.h"
#include "view/doctorwindow.h"
#include "view/patientwindow.h"
#include "view/operlogwindow.h"

WelcomeWindow::WelcomeWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WelcomeWindow)
{
    ui->setupUi(this);

    setFixedSize(720, 520);
    setWindowTitle(QStringLiteral("欢迎"));

    setupUiStyle();

    connect(ui->backButton, &QPushButton::clicked, this, &WelcomeWindow::onBackClicked);
    connect(ui->departmentButton, &QPushButton::clicked, this, &WelcomeWindow::onOpenDepartment);
    connect(ui->doctorButton, &QPushButton::clicked, this, &WelcomeWindow::onOpenDoctor);
    connect(ui->patientButton, &QPushButton::clicked, this, &WelcomeWindow::onOpenPatient);
    connect(ui->logButton, &QPushButton::clicked, this, &WelcomeWindow::onOpenLog);
}

WelcomeWindow::~WelcomeWindow()
{
    delete ui;
}

void WelcomeWindow::setupUiStyle()
{
    ui->titleLabel->setObjectName(QStringLiteral("titleLabel"));
    ui->subTitleLabel->setObjectName(QStringLiteral("subTitleLabel"));

    // 返回箭头图标按钮
    ui->backButton->setStyleSheet(AppStyle::backButtonStyle());

    // 卡片式功能按钮
    ui->departmentButton->setStyleSheet(AppStyle::cardButtonStyle());
    ui->doctorButton->setStyleSheet(AppStyle::cardButtonStyle());
    ui->patientButton->setStyleSheet(AppStyle::cardButtonStyle());

    // 日志查询按钮：普通按钮
    ui->logButton->setStyleSheet(QStringLiteral(
        "QPushButton {"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #D8DCE2;"
        "  border-radius: 8px;"
        "  color: #3A4048;"
        "  font-size: 14px;"
        "}"
        "QPushButton:hover { background-color: #EDF2F9; border: 1px solid #A9C0DE; color: #2F5C93; }"
        "QPushButton:pressed { background-color: #DCE6F3; border: 1px solid #8FAED4; }"
    ));

    // 当前用户标签
    ui->userLabel->setStyleSheet(QStringLiteral(
        "QLabel { color: #6B7280; font-size: 13px; background-color: transparent; }"));

    // 开发者信息：灰色居中，固定显示在底部
    ui->developerLabel->setStyleSheet(AppStyle::developerLabelStyle());
}

void WelcomeWindow::setCurrentUser(const QString &userName)
{
    ui->userLabel->setText(QStringLiteral("当前用户：%1").arg(userName));
}

void WelcomeWindow::onBackClicked()
{
    emit backToLogin();
}

void WelcomeWindow::onOpenDepartment()
{
    // 模态子窗口，栈上创建，关闭后自动释放，避免重复创建与内存泄漏
    DepartmentWindow window(this);
    window.exec();
}

void WelcomeWindow::onOpenDoctor()
{
    DoctorWindow window(this);
    window.exec();
}

void WelcomeWindow::onOpenPatient()
{
    PatientWindow window(this);
    window.exec();
}

void WelcomeWindow::onOpenLog()
{
    OperLogWindow window(this);
    window.exec();
}
