#ifndef TABLEUTILS_H
#define TABLEUTILS_H

/*
 * 表格通用工具（View 层辅助，不含任何 SQL）
 * ------------------------------------------------------------------
 * 统一 QTableView 的展示风格：表头加粗、斑马行、选中高亮、
 * 列宽自适应、禁止单元格直接编辑、无数据占位提示。
 * ------------------------------------------------------------------
 */

#include <QString>

class QTableView;

class TableUtils
{
public:
    // 应用统一的表格展示风格
    // emptyText：无数据时表格中央显示的占位提示文字（如：暂无患者数据）
    static void applyStyle(QTableView *view, const QString &emptyText = QString());

    // 设置无数据时的占位提示文字（如：暂无患者数据）
    // 注意：内部通过 setProperty("placeholderText") 实现，
    // 不会覆盖全局 QSS 中的表格样式（斑马行 / 表头 / 选中色）。
    static void setEmptyText(QTableView *view, const QString &text);

    // 列宽自适应内容（同时允许用户手动拖动调整）
    static void resizeColumnsToContents(QTableView *view);
};

#endif // TABLEUTILS_H
