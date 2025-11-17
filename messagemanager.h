#ifndef MESSAGEMANAGER_H
#define MESSAGEMANAGER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonValue>
#include "tokenmanager.h"

class MessageManager : public QObject
{
    Q_OBJECT

public:
    explicit MessageManager(QObject *parent = nullptr);

    // Send a message to a receiver
    void sendMessage(const QString &receiver, const QString &message);

    // Get conversation messages between current user and another user
    void getConversationMessages(const QString &otherUser);

signals:
    void messageSentSuccess();
    void messageSentError(const QString &error);
    void conversationMessagesReceived(const QString &otherUser, const QJsonArray &messages);

private slots:
    void onSendMessageFinished();
    void onGetConversationMessagesFinished();

private:
    QNetworkAccessManager *networkManager;
    QString apiBaseUrl = "https://leady-unparolable-keeley.ngrok-free.dev";

    // Helper to add Authorization header
    void addAuthHeader(QNetworkRequest &request);
};

#endif // MESSAGEMANAGER_H
