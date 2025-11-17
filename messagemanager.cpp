#include "messagemanager.h"
#include <QNetworkRequest>
#include <QDebug>
#include <QNetworkReply>
#include <QTimer>

MessageManager::MessageManager(QObject *parent)
    : QObject(parent)
{
    networkManager = new QNetworkAccessManager(this);
}

void MessageManager::addAuthHeader(QNetworkRequest &request)
{
    QString token = TokenManager::getInstance().readToken();
    if (!token.isEmpty()) {
        request.setRawHeader("Authorization", ("Bearer " + token).toUtf8());
        qDebug() << "✅ Authorization header added";
    } else {
        qDebug() << "❌ WARNING: No token available for authentication";
    }
}

void MessageManager::sendMessage(const QString &receiver, const QString &message)
{
    if (receiver.isEmpty() || message.isEmpty()) {
        qDebug() << "❌ Error: Receiver or message is empty";
        emit messageSentError("Receiver and message cannot be empty");
        return;
    }

    QJsonObject jsonData;
    jsonData["receiver"] = receiver;
    jsonData["message"] = message;

    QJsonDocument jsonDoc(jsonData);
    QByteArray postData = jsonDoc.toJson();

    qDebug() << "=== SENDING MESSAGE ===";
    qDebug() << "To:" << receiver;
    qDebug() << "Message:" << message;

    QNetworkRequest request;
    request.setUrl(QUrl(apiBaseUrl + "/sendMessage"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("ngrok-skip-browser-warning", "true");
    request.setRawHeader("User-Agent", "ChatApp/1.0");
    request.setRawHeader("Accept", "application/json");

    addAuthHeader(request);

    QNetworkReply *reply = networkManager->post(request, postData);
    connect(reply, &QNetworkReply::finished, this, &MessageManager::onSendMessageFinished);
}

void MessageManager::onSendMessageFinished()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) {
        qDebug() << "❌ Error: Reply object is null";
        return;
    }

    QVariant statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
    QByteArray responseData = reply->readAll();
    QString responseString = QString::fromUtf8(responseData);

    qDebug() << "=== SEND MESSAGE RESPONSE ===";
    qDebug() << "Status code:" << statusCode.toInt();
    qDebug() << "Response:" << responseString;

    if (reply->error() == QNetworkReply::NoError && statusCode.toInt() == 200) {
        qDebug() << "✅ Message sent successfully!";
        emit messageSentSuccess();
    } else {
        QString errorMessage = reply->errorString();
        if (statusCode.isValid()) {
            int httpStatus = statusCode.toInt();
            errorMessage = QString("HTTP Error %1: %2").arg(httpStatus).arg(responseString);
        }
        qDebug() << "❌ Failed to send message:" << errorMessage;
        emit messageSentError(errorMessage);
    }

    reply->deleteLater();
}

void MessageManager::getConversationMessages(const QString &otherUser)
{
    if (otherUser.isEmpty()) {
        qDebug() << "❌ Error: Other user email is empty";
        emit conversationMessagesReceived(otherUser, QJsonArray());
        return;
    }

    qDebug() << "=== GETTING CONVERSATION MESSAGES ===";
    qDebug() << "URL:" << (apiBaseUrl + "/getMessages");
    qDebug() << "Other user:" << otherUser;

    // ✅ Updated to match your backend API
    QJsonObject jsonData;
    jsonData["other_user"] = otherUser;

    QJsonDocument jsonDoc(jsonData);
    QByteArray postData = jsonDoc.toJson();

    QNetworkRequest request;
    request.setUrl(QUrl(apiBaseUrl + "/getMessages"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("ngrok-skip-browser-warning", "true");
    request.setRawHeader("User-Agent", "ChatApp/1.0");
    request.setRawHeader("Accept", "application/json");

    addAuthHeader(request);

    QNetworkReply *reply = networkManager->post(request, postData);

    // Store the otherUser in the reply object for later use
    reply->setProperty("otherUser", otherUser);

    connect(reply, &QNetworkReply::finished, this, &MessageManager::onGetConversationMessagesFinished);
}

void MessageManager::onGetConversationMessagesFinished()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) {
        qDebug() << "❌ Error: Reply object is null";
        emit conversationMessagesReceived("", QJsonArray());
        return;
    }

    QString otherUser = reply->property("otherUser").toString();
    QVariant statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
    QByteArray responseData = reply->readAll();
    QString responseString = QString::fromUtf8(responseData);

    qDebug() << "=== GET CONVERSATION MESSAGES RESPONSE ===";
    qDebug() << "Status code:" << statusCode.toInt();
    qDebug() << "Other user:" << otherUser;
    qDebug() << "Response length:" << responseData.size();
    qDebug() << "Raw response:" << responseString;
    qDebug() << "=========================================";

    if (reply->error() == QNetworkReply::NoError && statusCode.toInt() == 200) {
        QJsonDocument jsonDoc = QJsonDocument::fromJson(responseData);
        QJsonArray messagesArray;

        if (!jsonDoc.isNull() && jsonDoc.isObject()) {
            QJsonObject jsonObj = jsonDoc.object();

            // ✅ Parse your new API response format
            if (jsonObj.contains("messages") && jsonObj["messages"].isArray()) {
                messagesArray = jsonObj["messages"].toArray();

                qDebug() << "✅ Successfully loaded" << messagesArray.size()
                         << "messages for conversation with" << otherUser;

                // Process each message to add additional fields if needed
                QString currentUserEmail = TokenManager::getInstance().readUserEmail();

                // Use regular for loop to avoid range-loop issues
                for (int i = 0; i < messagesArray.size(); ++i) {
                    QJsonObject messageObj = messagesArray[i].toObject();

                    // Add contact field for filtering
                    QString sender = messageObj["sender"].toString();
                    QString contact = (sender == currentUserEmail) ? otherUser : sender;
                    messageObj["contact"] = contact;

                    messagesArray[i] = messageObj;

                    qDebug() << "  ✉️ Message from" << sender
                             << ":" << messageObj["text"].toString()
                             << "at" << messageObj["created_at"].toString();
                }
            } else {
                qDebug() << "❌ 'messages' field missing or not an array in response";
            }
        } else {
            qDebug() << "❌ Invalid JSON response";
        }

        emit conversationMessagesReceived(otherUser, messagesArray);
    } else {
        qDebug() << "❌ Failed to get conversation messages:" << reply->errorString();
        if (statusCode.isValid()) {
            qDebug() << "   HTTP Status:" << statusCode.toInt();
        }
        emit conversationMessagesReceived(otherUser, QJsonArray());
    }

    reply->deleteLater();
}
