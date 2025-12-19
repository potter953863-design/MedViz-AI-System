#include "LoginDialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QFrame>
#include <QPropertyAnimation>
#include <QGraphicsDropShadowEffect> 
#include <QPainter> 

// 定义登录界面专属的样式表
const QString LOGIN_STYLESHEET = R"(
    /* 【关键修改】
       这里不再设置 QDialog 的背景，而是设置内部 MainFrame 的背景 
    */
    QFrame#LoginMainFrame {
        background-color: #2b2b2b;  /* 深灰色实心背景 */
        border: 1px solid #404040;  /* 边框 */
        border-radius: 10px;        /* 圆角 */
    }

    /* 标题标签 */
    QLabel#LoginTitleLabel {
        font-family: "Microsoft YaHei";
        font-size: 20pt;
        font-weight: bold;
        color: #0078d7; /* 医疗蓝 */
        margin-bottom: 20px;
    }

    /* 普通文本标签 (账号/密码) */
    QLabel {
        font-family: "Microsoft YaHei";
        font-size: 12pt; /* 字号加大 */
        color: #e0e0e0;
    }

    /* 输入框样式优化 */
    QLineEdit {
        background-color: #1e1e1e;
        border: 1px solid #505050;
        border-radius: 5px;
        min-height: 40px; /* 【关键】增加高度，让输入框更大气 */
        padding: 0px 10px;
        font-size: 12pt; /* 字号加大 */
        color: #ffffff;
        selection-background-color: #0078d7;
    }
    QLineEdit:focus {
        border: 1px solid #0078d7;
        background-color: #252525;
    }

    /* 错误提示标签 */
    QLabel#LoginStatusLabel {
        color: #ff5555; 
        font-size: 11pt;
        min-height: 25px;
    }

    /* 按钮通用样式 */
    QPushButton {
        font-family: "Microsoft YaHei";
        font-size: 12pt;
        border-radius: 5px;
        min-height: 35px; /* 增加按钮高度 */
        min-width: 100px;
    }

    /* 主操作按钮 (登录) */
    QPushButton#LoginPrimaryBtn {
        background-color: #0078d7;
        border: 1px solid #0078d7;
        color: white;
        font-weight: bold;
    }
    QPushButton#LoginPrimaryBtn:hover {
        background-color: #198ce6;
    }
    QPushButton#LoginPrimaryBtn:pressed {
        background-color: #005a9e;
    }

    /* 次要操作按钮 (退出) */
    QPushButton#LoginSecondaryBtn {
        background-color: #3d3d3d;
        border: 1px solid #505050;
        color: #cccccc;
    }
    QPushButton#LoginSecondaryBtn:hover {
        background-color: #4d4d4d;
    }
    QPushButton#LoginSecondaryBtn:pressed {
        background-color: #2b2b2b;
    }
)";

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
{
    setObjectName("LoginDialog");
    
    // 1. 设置窗口属性：无边框 + 透明背景
    setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    setAttribute(Qt::WA_TranslucentBackground); 

    // 2. 设置固定大小 (稍微加大一点，显得不那么局促)
    setFixedSize(480, 360);

    // 3. 构造界面
    setupUi();
}

LoginDialog::~LoginDialog() = default;

void LoginDialog::setupUi()
{
    // ================= 最外层布局 (用于处理阴影留白) =================
    QVBoxLayout *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(10, 10, 10, 10); // 留出阴影空间
    outerLayout->setSpacing(0);

    // ================= 核心背景框 (MainFrame) =================
    // 我们把所有内容都放在这个 Frame 里，给它设置背景色，防止透视
    QFrame *mainFrame = new QFrame(this);
    mainFrame->setObjectName("LoginMainFrame"); // 匹配样式表
    mainFrame->setStyleSheet(LOGIN_STYLESHEET); // 应用样式
    
    // 给核心框添加阴影，增加立体感
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(0, 0, 0, 150));
    shadow->setOffset(0, 0);
    mainFrame->setGraphicsEffect(shadow);

    outerLayout->addWidget(mainFrame);

    // ================= 内部布局 (在 MainFrame 里面) =================
    QVBoxLayout *innerLayout = new QVBoxLayout(mainFrame);
    innerLayout->setContentsMargins(40, 40, 40, 40); // 内部留白
    innerLayout->setSpacing(20); // 控件垂直间距

    // 1. 标题
    QLabel *titleLabel = new QLabel(QStringLiteral("医学影像可视化系统"), mainFrame);
    titleLabel->setObjectName("LoginTitleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);
    innerLayout->addWidget(titleLabel);

    // 2. 输入框区域
    // 账号
    QVBoxLayout *userGroup = new QVBoxLayout();
    userGroup->setSpacing(5);
    QLabel *userLabel = new QLabel(QStringLiteral("账号 / Account"), mainFrame);
    m_usernameEdit = new QLineEdit(mainFrame);
    m_usernameEdit->setPlaceholderText("admin");
    m_usernameEdit->setText("admin"); // 默认填好
    userGroup->addWidget(userLabel);
    userGroup->addWidget(m_usernameEdit);

    // 密码
    QVBoxLayout *passGroup = new QVBoxLayout();
    passGroup->setSpacing(5);
    QLabel *passLabel = new QLabel(QStringLiteral("密码 / Password"), mainFrame);
    m_passwordEdit = new QLineEdit(mainFrame);
    m_passwordEdit->setPlaceholderText("123456");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    passGroup->addWidget(passLabel);
    passGroup->addWidget(m_passwordEdit);

    innerLayout->addLayout(userGroup);
    innerLayout->addLayout(passGroup);

    // 3. 错误提示
    m_statusLabel = new QLabel(mainFrame);
    m_statusLabel->setObjectName("LoginStatusLabel");
    m_statusLabel->setAlignment(Qt::AlignCenter);
    innerLayout->addWidget(m_statusLabel);

    // 4. 按钮区域
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(20);

    QPushButton *btnCancel = new QPushButton(QStringLiteral("退出"), mainFrame);
    btnCancel->setObjectName("LoginSecondaryBtn");
    
    QPushButton *btnLogin = new QPushButton(QStringLiteral("登录系统"), mainFrame);
    btnLogin->setObjectName("LoginPrimaryBtn");
    btnLogin->setCursor(Qt::PointingHandCursor); // 鼠标移上去变手型

    // 弹簧撑开
    btnLayout->addWidget(btnCancel, 1);
    btnLayout->addWidget(btnLogin, 1); // 1:1 比例

    connect(btnLogin, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);
    connect(btnCancel, &QPushButton::clicked, this, &LoginDialog::onCancelClicked);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginDialog::onLoginClicked);

    innerLayout->addLayout(btnLayout);
}

void LoginDialog::onLoginClicked()
{
    QString user = m_usernameEdit->text().trimmed();
    QString pass = m_passwordEdit->text();

    if (user == "admin" && pass == "123456") {
        accept(); 
    } else {
        m_statusLabel->setText(QStringLiteral("账号或密码错误"));
        m_passwordEdit->clear();
        m_passwordEdit->setFocus();
        
        // 错误震动特效
        QPropertyAnimation *animation = new QPropertyAnimation(this, "pos");
        animation->setDuration(500);
        animation->setLoopCount(1);
        animation->setKeyValueAt(0, pos());
        animation->setKeyValueAt(0.1, pos() + QPoint(5, 0));
        animation->setKeyValueAt(0.2, pos() - QPoint(5, 0));
        animation->setKeyValueAt(0.3, pos() + QPoint(5, 0));
        animation->setKeyValueAt(0.4, pos() - QPoint(5, 0));
        animation->setKeyValueAt(0.5, pos());
        animation->start(QAbstractAnimation::DeleteWhenStopped);
    }
}

void LoginDialog::onCancelClicked()
{
    reject(); 
}