#include "MainWindow.h"
#include "LoginDialog.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QLabel> // 【修复】必须补上这个头文件，否则无法操作 QLabel

// 专业的医学深色主题样式表
const QString MEDICAL_DARK_THEME = R"(
    /* 全局设定 */
    QWidget {
        background-color: #2b2b2b;
        color: #e0e0e0;
        font-family: "Segoe UI", "Microsoft YaHei", Arial;
        font-size: 10pt;
    }

    /* 主窗口背景 */
    QMainWindow::separator {
        background-color: #404040;
        width: 1px;
        height: 1px;
    }

    /* 菜单栏 */
    QMenuBar {
        background-color: #1e1e1e;
        color: #cccccc;
        border-bottom: 1px solid #3d3d3d;
    }
    QMenuBar::item {
        background: transparent;
        padding: 8px 12px;
    }
    QMenuBar::item:selected {
        background-color: #3d3d3d;
        color: #ffffff;
    }
    QMenuBar::item:pressed {
        background-color: #0078d7;
        color: #ffffff;
    }

    /* 下拉菜单 */
    QMenu {
        background-color: #2b2b2b;
        border: 1px solid #3d3d3d;
        padding: 5px;
    }
    QMenu::item {
        padding: 6px 24px;
    }
    QMenu::item:selected {
        background-color: #0078d7;
        color: #ffffff;
    }

    /* 工具栏 */
    QToolBar {
        background-color: #2b2b2b;
        border-bottom: 1px solid #3d3d3d;
        padding: 5px;
        spacing: 10px;
    }
    QToolButton {
        background-color: transparent;
        border: 1px solid transparent;
        border-radius: 3px;
        padding: 5px;
        color: #e0e0e0;
    }
    QToolButton:hover {
        background-color: #3d3d3d;
        border: 1px solid #505050;
    }
    QToolButton:pressed {
        background-color: #005a9e;
    }

    /* 状态栏 */
    QStatusBar {
        background-color: #0078d7; /* 底部用蓝色条强调，显得专业 */
        color: #ffffff;
    }

    /* 按钮 (通用) */
    QPushButton {
        background-color: #3d3d3d;
        border: 1px solid #505050;
        border-radius: 4px;
        padding: 6px 12px;
        min-width: 60px;
    }
    QPushButton:hover {
        background-color: #505050;
        border-color: #606060;
    }
    QPushButton:pressed {
        background-color: #0078d7;
        border-color: #0078d7;
        color: white;
    }

    /* 输入框 (用于登录界面) */
    QLineEdit {
        background-color: #1e1e1e;
        border: 1px solid #3d3d3d;
        border-radius: 3px;
        padding: 5px;
        color: #ffffff;
        selection-background-color: #0078d7;
    }
    QLineEdit:focus {
        border: 1px solid #0078d7;
    }

    /* 标签 */
    QLabel {
        color: #e0e0e0;
    }
    
    /* 登录窗口的标题特化 */
    QLabel#TitleLabel {
        font-size: 14pt;
        font-weight: bold;
        color: #0078d7;
    }

    /* DICOM 显示区域背景 */
    QLabel#dicomDisplay {
        background-color: #000000; /* 影像显示区必须是纯黑 */
        border: 1px solid #3d3d3d;
    }
)";

int main(int argc, char *argv[])
{
    // 处理高分屏缩放
#if QT_VERSION >= QT_VERSION_CHECK(5, 6, 0)
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif

    QApplication a(argc, argv);

    // 应用医疗深色皮肤
    a.setStyleSheet(MEDICAL_DARK_THEME);

    // 加载翻译（可选）
    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "medviz_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }

    // ================= 登录拦截逻辑 =================
    LoginDialog login;
    
    // 给登录窗口的标题设个 ObjectName，方便样式表特化
    // 这里使用了 QLabel 类型，所以必须要在顶部 #include <QLabel>
    QList<QLabel*> lbls = login.findChildren<QLabel*>();
    if(!lbls.isEmpty()) lbls[0]->setObjectName("TitleLabel");

    if (login.exec() == QDialog::Accepted) {
        MainWindow w;
        w.resize(1280, 800); // 设大一点，像工作站
        w.show();
        
        return a.exec(); 
    }
    
    return 0;
}