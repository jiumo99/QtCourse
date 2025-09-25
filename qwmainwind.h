#ifndef QWMAINWIND_H
#define QWMAINWIND_H
#include <QMainWindow>
#include <QLabel>
#include <QProgressBar>
#include <QSpinBox>
#include <QFontComboBox>
#include <QMessageBox>
#include <QAction>  // 确保包含QAction头文件（原有代码可能已隐含，此处显式保留）

namespace Ui {
class QWMainWind;
}

class QWMainWind : public QMainWindow
{
    Q_OBJECT

private:
    QString     fCurFileName;       // 当前文件名
    QLabel      *fLabCurFile;       // 状态栏显示当前文件的Label
    QProgressBar*progressBar1;      // 状态栏进度条（字体大小）
    QSpinBox    *spinFontSize;      // 工具栏字体大小选择框
    QFontComboBox*comboFont;        // 工具栏字体选择框
    QAction     *actSave;           // 保存动作（原有）
    QAction     *actSaveAs;         // 另存为动作（原有）
    QAction     *actAbout;          // 【新增】About动作（显示个人信息）

    // 原有私有函数
    void    updateCurFile(QString aFile);
    void    iniUI();
    void    iniSignalSlots();
    void    createNew();

public:
    explicit QWMainWind(QWidget *parent = 0);
    ~QWMainWind();

private slots:
    // 原有UI生成/自定义槽函数
    void on_actFontBold_triggered(bool checked);
    void on_actFontItalic_triggered(bool checked);
    void on_actFontUnder_triggered(bool checked);
    void on_actNew_triggered();
    void on_actOpen_triggered();
    void on_actFont_triggered();
    void on_txtEdit_selectionChanged();
    void on_txtEdit_copyAvailable(bool b);
    void on_actToolbarLab_triggered(bool checked);
    void on_spinBoxFontSize_valueChanged(int aFontSize);
    void on_comboFont_currentIndexChanged(const QString &arg1);
    void on_actSave_triggered();
    void on_actSaveAs_triggered();

    // 【新增】About动作的槽函数（点击触发弹窗）
    void on_actAbout_triggered();

private:
    Ui::QWMainWind *ui;
    bool saveFile(const QString &fileName);  // 原有保存文件公共函数
};

#endif // QWMAINWIND_H
