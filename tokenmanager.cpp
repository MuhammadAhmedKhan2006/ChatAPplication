#include "tokenmanager.h"

TokenManager::TokenManager()
{
    // File paths for token and email storage
    QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(appDataPath);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    tokenFilePath = appDataPath + "/auth_token.txt";
    emailFilePath = appDataPath + "/user_email.txt";

    qDebug() << "Token file path:" << tokenFilePath;
    qDebug() << "Email file path:" << emailFilePath;
}

TokenManager& TokenManager::getInstance()
{
    static TokenManager instance;
    return instance;
}

void TokenManager::saveToken(const QString& token)
{
    QFile file(tokenFilePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << token;
        file.close();
        qDebug() << "✅ Token saved to file:" << tokenFilePath;
    } else {
        qDebug() << "❌ Error: Could not save token to file";
    }
}

QString TokenManager::readToken()
{
    QFile file(tokenFilePath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString token = in.readAll();
        file.close();
        qDebug() << "✅ Token read from file";
        return token;
    }
    qDebug() << "❌ No token file found";
    return "";
}

bool TokenManager::hasToken()
{
    QFile file(tokenFilePath);
    return file.exists() && file.size() > 0;
}

void TokenManager::clearToken()
{
    QFile::remove(tokenFilePath);
    QFile::remove(emailFilePath);
    qDebug() << "✅ Token and email files cleared";
}

void TokenManager::saveUserEmail(const QString& email)
{
    QFile file(emailFilePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << email;
        file.close();
        qDebug() << "✅ User email saved to file:" << emailFilePath;
    } else {
        qDebug() << "❌ Error: Could not save email to file";
    }
}

QString TokenManager::readUserEmail()
{
    QFile file(emailFilePath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString email = in.readAll();
        file.close();
        qDebug() << "✅ User email read from file";
        return email;
    }
    qDebug() << "❌ No email file found";
    return "";
}
