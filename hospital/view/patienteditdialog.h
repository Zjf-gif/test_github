#ifndef PATIENTEDITDIALOG_H
#define PATIENTEDITDIALOG_H

/*
 * ============================= View 层 =============================
 * PatientEditDialog —— 编辑患者信息对话框（模态）
 * ------------------------------------------------------------------
 * 新增模式：清空表单，ID 只读显示“保存后自动生成”
 * 修改模式：自动回填选中行患者数据，ID 不可修改
 * 保存前由 PatientViewModel 做输入校验，校验失败弹窗提示 + 输入框标红，
 * 校验失败不关闭对话框。
 * ==================================================================
 */

#include <QDialog>

namespace Ui {
class PatientEditDialog;
}

class PatientViewModel;

class PatientEditDialog : public QDialog
{
    Q_OBJECT

public:
    enum Mode {
        AddMode = 0,    // 新增
        EditMode        // 修改
    };

    explicit PatientEditDialog(Mode mode, QWidget *parent = nullptr);
    ~PatientEditDialog() override;

    // 修改模式：设置要编辑的患者主键（内部自动回填）
    void setPatientId(int id);

private slots:
    void onSaveClicked();
    void onCancelClicked();

private:
    void setupUiStyle();
    void clearForm();
    void fillForm(int id);
    void markInvalid(const QString &field);
    void clearInvalidMarks();
    void showWarning(const QString &title, const QString &text);

    Ui::PatientEditDialog *ui;
    PatientViewModel      *m_viewModel;
    Mode                   m_mode;
    int                    m_patientId;
};

#endif // PATIENTEDITDIALOG_H
