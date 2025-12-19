#include "UserManager.h"
#include <QDebug>

void UserManager::login(const QString &user)
{
    m_currentUser = user;
    qDebug() << "User logged in:" << m_currentUser;
}

void UserManager::logout()
{
    qDebug() << "User logged out:" << m_currentUser;
    m_currentUser.clear();
}

QString UserManager::currentUser() const
{
    return m_currentUser;
}

