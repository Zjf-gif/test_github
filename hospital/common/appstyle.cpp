#include "common/appstyle.h"

/*
 * 样式表集中管理：所有窗口共用同一份 QSS，避免零散写样式。
 * Qt5.15.2 完全兼容（仅使用 Qt5 支持的伪状态 :hover / :pressed / :focus / :disabled）。
 */
QString AppStyle::globalStyleSheet()
{
    return QStringLiteral(
        /* ---------------- 全局基础 ---------------- */
        "QWidget {"
        "  background-color: #F5F6F8;"
        "  color: #33383F;"
        "  font-family: 'Microsoft YaHei', 'PingFang SC', sans-serif;"
        "  font-size: 14px;"
        "}"

        /* 对话框 / 窗口统一白底 */
        "QDialog, QMainWindow {"
        "  background-color: #F5F6F8;"
        "}"

        /* ---------------- 标题标签 ---------------- */
        "QLabel#titleLabel {"
        "  font-size: 22px;"
        "  font-weight: bold;"
        "  color: #2F3542;"
        "  padding: 6px 0px;"
        "}"

        "QLabel#subTitleLabel {"
        "  font-size: 13px;"
        "  color: #8A9099;"
        "}"

        /* 表单标签左对齐 */
        "QLabel#formLabel {"
        "  font-size: 14px;"
        "  color: #4A5058;"
        "  min-width: 72px;"
        "}"

        /* ---------------- 输入框 ---------------- */
        "QLineEdit, QComboBox, QDateEdit, QDoubleSpinBox, QSpinBox {"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #D8DCE2;"
        "  border-radius: 6px;"
        "  padding: 6px 10px;"
        "  min-height: 22px;"
        "  selection-background-color: #4A7EBB;"
        "  selection-color: #FFFFFF;"
        "}"
        "QLineEdit:hover, QComboBox:hover, QDateEdit:hover, QDoubleSpinBox:hover {"
        "  border: 1px solid #B9C2CE;"
        "}"
        /* 获得焦点时边框高亮 */
        "QLineEdit:focus, QComboBox:focus, QDateEdit:focus, QDoubleSpinBox:focus {"
        "  border: 1px solid #4A7EBB;"
        "  background-color: #FFFFFF;"
        "}"
        "QLineEdit:read-only {"
        "  background-color: #EFF1F4;"
        "  color: #8A9099;"
        "}"
        "QLineEdit:disabled, QComboBox:disabled, QDateEdit:disabled, QDoubleSpinBox:disabled {"
        "  background-color: #EFF1F4;"
        "  color: #A6ACB5;"
        "}"

        /* 下拉框箭头区域 */
        "QComboBox::drop-down {"
        "  border: none;"
        "  width: 22px;"
        "}"
        "QComboBox QAbstractItemView {"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #D8DCE2;"
        "  selection-background-color: #E4EDF8;"
        "  selection-color: #2F3542;"
        "  outline: none;"
        "}"

        /* 日期控件上下按钮 */
        "QDateEdit::up-button, QDateEdit::down-button,"
        "QDoubleSpinBox::up-button, QDoubleSpinBox::down-button {"
        "  width: 18px;"
        "  border: none;"
        "  background-color: transparent;"
        "}"

        /* ---------------- 普通按钮 ---------------- */
        "QPushButton {"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #D8DCE2;"
        "  border-radius: 6px;"
        "  padding: 6px 18px;"
        "  min-height: 24px;"
        "  min-width: 72px;"
        "  color: #33383F;"
        "}"
        "QPushButton:hover {"
        "  background-color: #EDF2F9;"
        "  border: 1px solid #A9C0DE;"
        "  color: #2F3542;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #DCE6F3;"
        "  border: 1px solid #8FAED4;"
        "}"
        "QPushButton:disabled {"
        "  background-color: #F0F1F3;"
        "  color: #B4B9C0;"
        "  border: 1px solid #E2E5E9;"
        "}"

        /* ---------------- 表格 ---------------- */
        "QTableView {"
        "  background-color: #FFFFFF;"
        "  alternate-background-color: #F7F9FB;"
        "  border: 1px solid #D8DCE2;"
        "  border-radius: 6px;"
        "  gridline-color: #E6E9ED;"
        "  selection-background-color: #D6E4F5;"
        "  selection-color: #22303F;"
        "  outline: none;"
        "}"
        "QTableView::item {"
        "  padding: 4px 6px;"
        "  border: none;"
        "}"
        "QTableView::item:selected {"
        "  background-color: #D6E4F5;"
        "  color: #22303F;"
        "}"
        /* 无数据占位提示文字（由 TableUtils::setEmptyText 通过动态属性设置） */
        "QTableView {"
        "  qproperty-placeholderText: \"暂无数据\";"
        "}"
        "QHeaderView::section {"
        "  background-color: #EDEFF2;"
        "  color: #3A4048;"
        "  font-weight: bold;"
        "  padding: 6px 8px;"
        "  border: none;"
        "  border-right: 1px solid #E1E4E8;"
        "  border-bottom: 1px solid #D8DCE2;"
        "}"
        "QHeaderView::section:hover {"
        "  background-color: #E4E8ED;"
        "}"
        "QTableCornerButton::section {"
        "  background-color: #EDEFF2;"
        "  border: none;"
        "}"

        /* 滚动条 */
        "QScrollBar:vertical {"
        "  background: transparent;"
        "  width: 10px;"
        "  margin: 0px;"
        "}"
        "QScrollBar::handle:vertical {"
        "  background: #C8CED6;"
        "  border-radius: 5px;"
        "  min-height: 24px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "  background: #AEB6C0;"
        "}"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {"
        "  height: 0px;"
        "}"
        "QScrollBar:horizontal {"
        "  background: transparent;"
        "  height: 10px;"
        "  margin: 0px;"
        "}"
        "QScrollBar::handle:horizontal {"
        "  background: #C8CED6;"
        "  border-radius: 5px;"
        "  min-width: 24px;"
        "}"
        "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {"
        "  width: 0px;"
        "}"

        /* ---------------- 提示框 ---------------- */
        "QMessageBox {"
        "  background-color: #FFFFFF;"
        "}"
        "QMessageBox QLabel {"
        "  background-color: transparent;"
        "  font-size: 14px;"
        "  color: #33383F;"
        "  min-width: 260px;"
        "}"
        "QMessageBox QPushButton {"
        "  min-width: 80px;"
        "}"

        /* ---------------- 工具提示 ---------------- */
        "QToolTip {"
        "  background-color: #3A4048;"
        "  color: #FFFFFF;"
        "  border: none;"
        "  padding: 4px 8px;"
        "  border-radius: 4px;"
        "}"
    );
}

QString AppStyle::developerLabelStyle()
{
    // 开发者信息：灰色、居中、不抢主视觉
    return QStringLiteral(
        "QLabel {"
        "  color: #9AA1AA;"
        "  font-size: 12px;"
        "  background-color: transparent;"
        "}"
    );
}

QString AppStyle::backButtonStyle()
{
    // 返回箭头图标按钮：无边框、圆形悬浮反馈
    return QStringLiteral(
        "QPushButton {"
        "  background-color: transparent;"
        "  border: 1px solid transparent;"
        "  border-radius: 16px;"
        "  min-width: 32px;"
        "  max-width: 32px;"
        "  min-height: 32px;"
        "  max-height: 32px;"
        "  padding: 0px;"
        "  font-size: 18px;"
        "  color: #5A6270;"
        "}"
        "QPushButton:hover {"
        "  background-color: #E4EDF8;"
        "  border: 1px solid #B9CDE6;"
        "  color: #2F3542;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #D2E0F1;"
        "}"
    );
}

QString AppStyle::primaryButtonStyle()
{
    // 主强调按钮：柔和蓝色
    return QStringLiteral(
        "QPushButton {"
        "  background-color: #4A7EBB;"
        "  border: 1px solid #4A7EBB;"
        "  border-radius: 6px;"
        "  color: #FFFFFF;"
        "  font-weight: bold;"
        "  padding: 6px 18px;"
        "  min-height: 24px;"
        "  min-width: 72px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #5C8DC7;"
        "  border: 1px solid #5C8DC7;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #3D6BA1;"
        "  border: 1px solid #3D6BA1;"
        "}"
        "QPushButton:disabled {"
        "  background-color: #A9C0DE;"
        "  border: 1px solid #A9C0DE;"
        "  color: #F2F5F9;"
        "}"
    );
}

QString AppStyle::dangerButtonStyle()
{
    // 删除按钮：柔和橙红警示色
    return QStringLiteral(
        "QPushButton {"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #E0A98F;"
        "  border-radius: 6px;"
        "  color: #C46A45;"
        "  padding: 6px 18px;"
        "  min-height: 24px;"
        "  min-width: 72px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #FBEDE6;"
        "  border: 1px solid #D9825B;"
        "  color: #B85C36;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #F5DED2;"
        "  border: 1px solid #C46A45;"
        "}"
    );
}

QString AppStyle::cardButtonStyle()
{
    // 欢迎主菜单卡片按钮：圆角、浅底色、hover 上浮变色
    return QStringLiteral(
        "QPushButton {"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #DCE1E8;"
        "  border-radius: 12px;"
        "  color: #3A4048;"
        "  font-size: 17px;"
        "  font-weight: bold;"
        "  padding: 18px 12px;"
        "  min-width: 150px;"
        "  min-height: 96px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #EDF3FB;"
        "  border: 1px solid #A9C0DE;"
        "  color: #2F5C93;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #DCE7F5;"
        "  border: 1px solid #8FAED4;"
        "  padding-top: 20px;"
        "  padding-bottom: 16px;"
        "}"
    );
}

QString AppStyle::invalidInputStyle()
{
    // 输入非法：背景轻微标红
    return QStringLiteral(
        "QLineEdit, QComboBox, QDateEdit, QDoubleSpinBox {"
        "  background-color: #FDF0EC;"
        "  border: 1px solid #D9825B;"
        "  border-radius: 6px;"
        "  padding: 6px 10px;"
        "  min-height: 22px;"
        "}"
    );
}

QString AppStyle::normalInputStyle()
{
    // 恢复为正常输入框样式（清空 styleSheet 即可回到全局样式）
    return QString();
}
