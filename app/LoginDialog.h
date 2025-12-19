#pragma once

#include <QDialog>

class QLineEdit;
class QLabel;

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog() override;

private slots:
    void onLoginClicked();
    void onCancelClicked();

private:
    void setupUi();

    QLineEdit *m_usernameEdit{nullptr};
    QLineEdit *m_passwordEdit{nullptr};
    QLabel *m_statusLabel{nullptr};
};