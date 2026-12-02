#include "common/tableutils.h"

#include <QAbstractItemView>
#include <QHeaderView>
#include <QTableView>

void TableUtils::applyStyle(QTableView *view, const QString &emptyText)
{
    if (!view) {
        return;
    }

    // 无数据占位提示（必须在设置 model 之后调用才可见）
    if (!emptyText.isEmpty()) {
        setEmptyText(view, emptyText);
    }

    // 隔行交替底色（斑马行）
    view->setAlternatingRowColors(true);

    // 选中整行、单选
    view->setSelectionBehavior(QAbstractItemView::SelectRows);
    view->setSelectionMode(QAbstractItemView::SingleSelection);

    // 禁止单元格直接编辑，只通过编辑弹窗修改数据
    view->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 表头：加粗、浅灰底（样式表统一控制），支持手动拖动调整列宽
    QHeaderView *hHeader = view->horizontalHeader();
    if (hHeader) {
        hHeader->setSectionResizeMode(QHeaderView::Interactive);
        hHeader->setStretchLastSection(true);
        hHeader->setHighlightSections(false);
        hHeader->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    }
    QHeaderView *vHeader = view->verticalHeader();
    if (vHeader) {
        vHeader->setVisible(false);
        vHeader->setDefaultSectionSize(30);
    }

    // 去掉焦点虚线框
    view->setFocusPolicy(Qt::StrongFocus);
    view->setShowGrid(false);
    view->setWordWrap(false);
}

void TableUtils::setEmptyText(QTableView *view, const QString &text)
{
    if (!view) {
        return;
    }
    // QTableView 无数据时在中央显示占位提示文字。
    // 这里使用动态属性 + 全局 QSS 中的 qproperty-placeholderText 规则，
    // 避免直接 setStyleSheet 覆盖掉全局表格样式（斑马行 / 表头 / 选中色）。
    view->setProperty("placeholderText", text);
    // 属性变更后强制重绘，保证占位文字立即生效
    view->viewport()->update();
}

void TableUtils::resizeColumnsToContents(QTableView *view)
{
    if (!view) {
        return;
    }
    view->resizeColumnsToContents();
    // 限制最小列宽，避免内容过窄影响阅读
    QHeaderView *hHeader = view->horizontalHeader();
    if (hHeader) {
        const int count = hHeader->count();
        for (int i = 0; i < count; ++i) {
            if (hHeader->sectionSize(i) < 80) {
                hHeader->resizeSection(i, 80);
            }
        }
    }
}
