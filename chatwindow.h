#ifndef CHATWINDOW_H
#define CHATWINDOW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QDateTime>
#include "messagemanager.h"

class ChatWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ChatWindow(QWidget *parent = nullptr);
    void prepareChat(const QString &contactEmail, const QString &contactUsername);

signals:
    void backToContacts();

private slots:
    void onSendButtonClicked();
    void onMessageSentSuccess();
    void onMessageSentError(const QString &error);
    void onConversationMessagesReceived(const QString &otherUser, const QJsonArray &messages);

private:
    void setupUI();
    void loadChatData();
    void displayMessages(const QJsonArray &messages);
    void addMessageToChat(const QString &sender, const QString &message, const QString &timestamp, bool isMe);
    void scrollToBottom();

    QString m_contactEmail;
    QString m_contactUsername;

    QLabel *m_contactNameLabel;
    QPushButton *m_backButton;
    QScrollArea *m_scrollArea;
    QWidget *m_messagesContainer;
    QVBoxLayout *m_messagesLayout;
    QLineEdit *m_messageInput;
    QPushButton *m_sendButton;

    MessageManager *messageManager;
};

#endif // CHATWINDOW_H
