#include "qwmainwind.h"
#include "ui_qwmainwind.h"
#include <QFile>
#include <QFileDialog>
#include <QTextStream>
#include <QFontDialog>
#include <QCoreApplication>
#include <QTextCharFormat>
#include <QMessageBox>

// 原有函数：更新当前文件名与状态栏
void QWMainWind::updateCurFile(QString aFile)
{
    fCurFileName = aFile;
    fLabCurFile->setText("当前文件：" + fCurFileName);
    setWindowTitle(fCurFileName.isEmpty() ? "文本编辑器" : fCurFileName + " - 文本编辑器");
}

// 原有函数：初始化UI（状态栏、工具栏）
void QWMainWind::iniUI()
{
    // 状态栏初始化（原有）
    fLabCurFile = new QLabel;
    fLabCurFile->setMinimumWidth(150);
    fLabCurFile->setText("当前文件：");
    ui->statusBar->addWidget(fLabCurFile);

    progressBar1 = new QProgressBar;
    progressBar1->setMaximumWidth(200);
    progressBar1->setMinimum(5);
    progressBar1->setMaximum(50);
    progressBar1->setValue(ui->txtEdit->font().pointSize());
    ui->statusBar->addWidget(progressBar1);

    // 工具栏初始化（原有）
    spinFontSize = new QSpinBox;
    spinFontSize->setMinimum(5);
    spinFontSize->setMaximum(50);
    spinFontSize->setValue(ui->txtEdit->font().pointSize());
    spinFontSize->setMinimumWidth(50);
    ui->mainToolBar->addWidget(new QLabel("字体大小 "));
    ui->mainToolBar->addWidget(spinFontSize);
    ui->mainToolBar->addSeparator();

    ui->mainToolBar->addWidget(new QLabel(" 字体 "));
    comboFont = new QFontComboBox;
    comboFont->setMinimumWidth(150);
    ui->mainToolBar->addWidget(comboFont);

    setCentralWidget(ui->txtEdit);
}

// 原有函数：信号槽关联（新增About的关联）
void QWMainWind::iniSignalSlots()
{
    // 原有信号槽（字体大小、字体选择、保存、另存为）
    connect(spinFontSize, SIGNAL(valueChanged(int)),
            this, SLOT(on_spinBoxFontSize_valueChanged(int)));
    connect(comboFont, SIGNAL(currentIndexChanged(const QString &)),
            this, SLOT(on_comboFont_currentIndexChanged(const QString &)));
    connect(actSave, SIGNAL(triggered()), this, SLOT(on_actSave_triggered()));
    connect(actSaveAs, SIGNAL(triggered()), this, SLOT(on_actSaveAs_triggered()));

    // 【新增】About动作的信号槽关联（点击按钮触发弹窗）
    connect(actAbout, SIGNAL(triggered()), this, SLOT(on_actAbout_triggered()));
}

// 构造函数（新增About动作初始化）
QWMainWind::QWMainWind(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::QWMainWind)
{
    ui->setupUi(this);
    iniUI();  // 原有UI初始化

    // 原有：初始化“保存”动作
    actSave = new QAction(QIcon(":/images/images/save.bmp"), "保存", this);
    actSave->setObjectName("actSave");
    actSave->setShortcut(QKeySequence::Save);
    actSave->setToolTip("保存当前文件");
    ui->menu->addAction(actSave);
    ui->mainToolBar->addAction(actSave);

    // 原有：初始化“另存为”动作
    actSaveAs = new QAction("另存为...", this);
    actSaveAs->setObjectName("actSaveAs");
    actSaveAs->setShortcut(QKeySequence::SaveAs);
    actSaveAs->setToolTip("另存为新文件");
    ui->menu->addAction(actSaveAs);

    // 【新增】初始化“About”动作（显示个人信息）
    actAbout = new QAction(
        QIcon(":/images/images/info-circle.svg"),  // 替换为你的About图标路径（RemixIcon）
        "关于",
        this
        );
    actAbout->setObjectName("actAbout");
    actAbout->setToolTip("关于本编辑器");  // 鼠标悬浮提示
    ui->mainToolBar->addSeparator();       // 加分隔符，区分其他工具按钮
    ui->mainToolBar->addAction(actAbout);  // 将About按钮添加到工具栏

    // 原有：信号槽关联 + 字体动作添加到菜单
    iniSignalSlots();
    ui->menu_3->addSeparator();
    ui->menu_3->addAction(ui->actFont);
}

// 析构函数（原有，无修改）
QWMainWind::~QWMainWind()
{
    delete ui;
}

// 原有函数：文本复制可用状态更新
void QWMainWind::on_txtEdit_copyAvailable(bool b)
{
    ui->actCut->setEnabled(b);
    ui->actCopy->setEnabled(b);
    ui->actPaste->setEnabled(ui->txtEdit->canPaste());
}

// 原有函数：打开文件
void QWMainWind::on_actOpen_triggered()
{
    QString curPath = QCoreApplication::applicationDirPath();
    QString aFileName = QFileDialog::getOpenFileName(this, tr("打开一个文件"), curPath,
                                                     "C++程序文件(*.cpp);;H头文件(*.h);;文本文件(*.txt);;所有文件(*.*)");
    if (!aFileName.isEmpty())
    {
        QFile aFile(aFileName);
        if (aFile.open(QIODevice::ReadWrite | QIODevice::Text))
        {
            QTextStream aStream(&aFile);
            ui->txtEdit->setText(aStream.readAll());
            aFile.close();
            updateCurFile(aFileName);
        }
        else
        {
            QMessageBox::warning(this, "错误", "无法打开文件：" + aFile.errorString());
        }
    }
}

// 原有函数：字体选择对话框
void QWMainWind::on_actFont_triggered()
{
    bool ok;
    QFont font = QFontDialog::getFont(&ok, ui->txtEdit->font(), this, "选择字体");
    if (ok)
    {
        ui->txtEdit->setFont(font);
        spinFontSize->setValue(font.pointSize());
        comboFont->setCurrentFont(font);
    }
}

// 原有函数：新建文件（触发createNew）
void QWMainWind::on_actNew_triggered()
{
    createNew();
}

// 原有函数：新建文件核心逻辑
void QWMainWind::createNew()
{
    if (!ui->txtEdit->toPlainText().isEmpty())
    {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "提示", "当前文件内容未保存，是否保存?",
                                      QMessageBox::Yes|QMessageBox::No|QMessageBox::Cancel);
        if (reply == QMessageBox::Yes)
        {
            on_actSave_triggered();
        }
        else if (reply == QMessageBox::Cancel)
        {
            return;
        }
    }
    ui->txtEdit->clear();
    updateCurFile("");
}

// 原有函数：字体大小修改
void QWMainWind::on_spinBoxFontSize_valueChanged(int aFontSize)
{
    QTextCharFormat fmt;
    fmt.setFontPointSize(aFontSize);
    ui->txtEdit->mergeCurrentCharFormat(fmt);
    progressBar1->setValue(aFontSize);
}

// 原有函数：字体选择修改
void QWMainWind::on_comboFont_currentIndexChanged(const QString &arg1)
{
    QTextCharFormat fmt;
    fmt.setFontFamily(arg1);
    ui->txtEdit->mergeCurrentCharFormat(fmt);
}

// 原有函数：工具栏按钮样式切换
void QWMainWind::on_actToolbarLab_triggered(bool checked)
{
    if (checked)
        ui->mainToolBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    else
        ui->mainToolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
}

// 原有函数：字体粗体切换
void QWMainWind::on_actFontBold_triggered(bool checked)
{
    QTextCharFormat fmt;
    fmt = ui->txtEdit->currentCharFormat();
    if (checked)
        fmt.setFontWeight(QFont::Bold);
    else
        fmt.setFontWeight(QFont::Normal);
    ui->txtEdit->mergeCurrentCharFormat(fmt);
}

// 原有函数：字体斜体切换
void QWMainWind::on_actFontItalic_triggered(bool checked)
{
    QTextCharFormat fmt;
    fmt = ui->txtEdit->currentCharFormat();
    fmt.setFontItalic(checked);
    ui->txtEdit->mergeCurrentCharFormat(fmt);
}

// 原有函数：字体下划线切换
void QWMainWind::on_actFontUnder_triggered(bool checked)
{
    QTextCharFormat fmt;
    fmt = ui->txtEdit->currentCharFormat();
    fmt.setFontUnderline(checked);
    ui->txtEdit->mergeCurrentCharFormat(fmt);
}

// 原有函数：文本选择状态更新（粗体/斜体/下划线）
void QWMainWind::on_txtEdit_selectionChanged()
{
    QTextCharFormat fmt;
    fmt = ui->txtEdit->currentCharFormat();
    ui->actFontItalic->setChecked(fmt.fontItalic());
    ui->actFontBold->setChecked(fmt.font().bold());
    ui->actFontUnder->setChecked(fmt.fontUnderline());
}

// 原有函数：保存文件核心逻辑
bool QWMainWind::saveFile(const QString &fileName)
{
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&file);
        out << ui->txtEdit->toPlainText();
        file.close();
        updateCurFile(fileName);
        return true;
    }
    else
    {
        QMessageBox::warning(this, "错误", "无法保存文件：" + file.errorString());
        return false;
    }
}

// 原有函数：保存动作触发
void QWMainWind::on_actSave_triggered()
{
    QString aFileName;
    if (fCurFileName.isEmpty())
    {
        on_actSaveAs_triggered();
    }
    else
    {
        saveFile(fCurFileName);
    }
}

// 原有函数：另存为动作触发
void QWMainWind::on_actSaveAs_triggered()
{
    QString aFileName = QFileDialog::getSaveFileName(this, "保存文件",
                                                     QCoreApplication::applicationDirPath(),
                                                     "文本文件(*.txt);;C++文件(*.cpp);;所有文件(*.*)");
    if (!aFileName.isEmpty())
    {
        saveFile(aFileName);
    }
}

// 【新增】About动作的槽函数（弹窗显示个人信息）
void QWMainWind::on_actAbout_triggered()
{
    // 替换为你的姓名、学号（必填，满足作业要求）
    QMessageBox::about(
        this,
        "关于文本编辑器",  // 弹窗标题
        "<center><h3>文本编辑器 V1.0</h3></center>"
         "<center>基于 Qt 5.9 开发</center><br>"
        "<center>开发者：刘雪婷</center>"
        "<center>学号：2023414290319</center>"
        );
}
