#pragma once

#include <QString>

class UserManager
{
public:
    UserManager() = default;
    ~UserManager() = default;

    void login(const QString &user);
    void logout();
    QString currentUser() const;

private:
    QString m_currentUser;
};

