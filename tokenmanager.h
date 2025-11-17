#ifndef TOKENMANAGER_H
#define TOKENMANAGER_H

#include <QString>
#include <QFile>
#include <QTextStream>
#include <QStandardPaths>
#include <QDir>
#include <QDebug>

class TokenManager
{
public:
    static TokenManager& getInstance();

    void saveToken(const QString& token);
    QString readToken();
    bool hasToken();
    void clearToken();

    void saveUserEmail(const QString& email);
    QString readUserEmail();

private:
    TokenManager();
    ~TokenManager() = default;

    QString tokenFilePath;
    QString emailFilePath;
};

#endif // TOKENMANAGER_H
