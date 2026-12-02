#ifndef APPSTYLE_H
#define APPSTYLE_H

/*
 * 公共样式表（集中管理，方便统一更换配色）
 * ------------------------------------------------------------------
 * 配色方案：低饱和度商务浅灰 + 柔和蓝色强调色
 *   主强调色  #4A7EBB   （确认 / 保存 / 登录按钮）
 *   警示色    #D9825B   （删除按钮，柔和橙红）
 *   背景色    #F5F6F8
 *   卡片底色  #FFFFFF
 *   边框色    #D8DCE2
 *   主文字    #33383F
 *   次文字    #8A9099
 *
 * 修改配色时只需要改本文件中的颜色常量即可全局生效。
 * ------------------------------------------------------------------
 */

#include <QString>

class AppStyle
{
public:
    // 全局样式表（在 main.cpp 中一次性设置到 QApplication）
    static QString globalStyleSheet();

    // 开发者信息文本样式（灰色，不抢主视觉）
    static QString developerLabelStyle();

    // 返回箭头图标按钮样式
    static QString backButtonStyle();

    // 主强调按钮（登录 / 保存 / 确认）
    static QString primaryButtonStyle();

    // 警示按钮（删除）
    static QString dangerButtonStyle();

    // 卡片式功能按钮（欢迎主菜单）
    static QString cardButtonStyle();

    // 输入框非法内容标红样式（动态设置）
    static QString invalidInputStyle();

    // 输入框正常样式（用于恢复）
    static QString normalInputStyle();
};

#endif // APPSTYLE_H
