#include "chatwindow.h"
#include <QDebug>
#include <QScrollBar>
#include <QTimer>  // Add this include

ChatWindow::ChatWindow(QWidget *parent) : QWidget(parent)
{
    messageManager = new MessageManager(this);
    setupUI();

    // Connect MessageManager signals
    connect(messageManager, &MessageManager::messageSentSuccess, this, &ChatWindow::onMessageSentSuccess);
    connect(messageManager, &MessageManager::messageSentError, this, &ChatWindow::onMessageSentError);
    connect(messageManager, &MessageManager::conversationMessagesReceived, this, &ChatWindow::onConversationMessagesReceived);
}

void ChatWindow::setupUI()
{
    setObjectName("chatWindow");

    // Top bar with back button and contact name
    QWidget *topBar = new QWidget(this);
    topBar->setObjectName("topBar");
    topBar->setFixedHeight(60);

    m_backButton = new QPushButton("← Back", this);
    m_backButton->setObjectName("backButton");
    m_backButton->setCursor(Qt::PointingHandCursor);

    m_contactNameLabel = new QLabel("Select a contact", this);
    m_contactNameLabel->setObjectName("contactNameLabel");

    QHBoxLayout *topBarLayout = new QHBoxLayout(topBar);
    topBarLayout->setContentsMargins(15, 0, 15, 0);
    topBarLayout->addWidget(m_backButton);
    topBarLayout->addWidget(m_contactNameLabel, 1);
    topBarLayout->setAlignment(m_contactNameLabel, Qt::AlignCenter);

    // Messages area
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setObjectName("scrollArea");
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    m_messagesContainer = new QWidget();
    m_messagesContainer->setObjectName("messagesContainer");
    m_messagesLayout = new QVBoxLayout(m_messagesContainer);
    m_messagesLayout->setAlignment(Qt::AlignTop);
    m_messagesLayout->setContentsMargins(10, 10, 10, 10);
    m_messagesLayout->setSpacing(5);

    m_scrollArea->setWidget(m_messagesContainer);

    // Input area
    QWidget *inputWidget = new QWidget(this);
    inputWidget->setObjectName("inputWidget");
    inputWidget->setFixedHeight(60);

    m_messageInput = new QLineEdit(this);
    m_messageInput->setObjectName("messageInput");
    m_messageInput->setPlaceholderText("Type a message...");

    m_sendButton = new QPushButton("Send", this);
    m_sendButton->setObjectName("sendButton");
    m_sendButton->setCursor(Qt::PointingHandCursor);

    QHBoxLayout *inputLayout = new QHBoxLayout(inputWidget);
    inputLayout->setContentsMargins(15, 10, 15, 10);
    inputLayout->addWidget(m_messageInput, 1);
    inputLayout->addWidget(m_sendButton);

    // Main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addWidget(topBar);
    mainLayout->addWidget(m_scrollArea, 1);
    mainLayout->addWidget(inputWidget);

    // Connect signals
    connect(m_backButton, &QPushButton::clicked, this, &ChatWindow::backToContacts);
    connect(m_sendButton, &QPushButton::clicked, this, &ChatWindow::onSendButtonClicked);
    connect(m_messageInput, &QLineEdit::returnPressed, this, &ChatWindow::onSendButtonClicked);

    // Apply styles
    QString qss = R"(
        #chatWindow { background: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.7, fx:0.5, fy:0.5, stop:0 #002244, stop:1 #000000); }
        #topBar { background-color: rgba(10, 20, 30, 0.9); border-bottom: 1px solid #00ffff; }
        #backButton { background-color: transparent; color: #00ffff; border: 1px solid #00ffff; border-radius: 5px; padding: 8px 15px; font-size: 10pt; font-weight: bold; }
        #backButton:hover { background-color: #00ffff; color: #000000; }
        #contactNameLabel { color: #ffffff; font-size: 14pt; font-weight: bold; }
        #scrollArea { border: none; background-color: transparent; }
        #scrollArea QScrollBar:vertical { border: none; background: rgba(0,0,0,0.3); width: 10px; margin: 0px; }
        #scrollArea QScrollBar::handle:vertical { background: #00ffff; min-height: 20px; border-radius: 5px; }
        #messagesContainer { background-color: transparent; }
        #inputWidget { background-color: rgba(10, 20, 30, 0.9); border-top: 1px solid #00ffff; }
        #messageInput { border: 1px solid #007777; border-radius: 20px; padding: 12px 20px; font-size: 11pt; background-color: rgba(0, 0, 0, 0.4); color: #ffffff; }
        #messageInput:focus { border: 1px solid #00ffff; }
        #sendButton { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #00ffff, stop:1 #ff00ff); color: white; border: none; border-radius: 20px; padding: 12px 25px; font-size: 11pt; font-weight: bold; }
        #sendButton:hover { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #33ffff, stop:1 #ff33ff); }

        .messageBubble { border-radius: 15px; padding: 8px 12px; margin: 2px 10px; max-width: 70%; font-size: 11pt; }
        .myMessage { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #00ffff, stop:1 #0088ff); color: #000000; border-bottom-right-radius: 5px; align-self: flex-end; }
        .theirMessage { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #ff00ff, stop:1 #ff88ff); color: #ffffff; border-bottom-left-radius: 5px; align-self: flex-start; }
    )";
    this->setStyleSheet(qss);
}

void ChatWindow::prepareChat(const QString &contactEmail, const QString &contactUsername)
{
    m_contactEmail = contactEmail;
    m_contactUsername = contactUsername;

    m_contactNameLabel->setText(contactUsername + " (" + contactEmail + ")");

    // Clear previous messages
    QLayoutItem* item;
    while ((item = m_messagesLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    // Load chat data for this conversation
    loadChatData();
}

void ChatWindow::loadChatData()
{
    if (m_contactEmail.isEmpty()) {
        qDebug() << "❌ No contact email set";
        return;
    }

    qDebug() << "=== LOADING CHAT DATA FOR ===";
    qDebug() << "Contact:" << m_contactEmail;
    qDebug() << "============================";

    // Use the new method to get conversation messages
    messageManager->getConversationMessages(m_contactEmail);
}

void ChatWindow::onSendButtonClicked()
{
    QString message = m_messageInput->text().trimmed();
    if (message.isEmpty() || m_contactEmail.isEmpty()) {
        return;
    }

    qDebug() << "=== SENDING MESSAGE ===";
    qDebug() << "To:" << m_contactEmail;
    qDebug() << "Message:" << message;

    // Clear input immediately
    m_messageInput->clear();

    // Send message using MessageManager
    messageManager->sendMessage(m_contactEmail, message);
}

void ChatWindow::onMessageSentSuccess()
{
    qDebug() << "✅ Message sent successfully!";

    // Reload messages to show the newly sent message
    loadChatData();
}

void ChatWindow::onMessageSentError(const QString &error)
{
    qDebug() << "❌ Failed to send message:" << error;

    // You could show an error message to the user here
    // For now, we'll just log it
}

void ChatWindow::onConversationMessagesReceived(const QString &otherUser, const QJsonArray &messages)
{
    qDebug() << "=== CONVERSATION MESSAGES RECEIVED ===";
    qDebug() << "Other user:" << otherUser;
    qDebug() << "Expected user:" << m_contactEmail;
    qDebug() << "Number of messages:" << messages.size();

    // Only process if the messages are for the current conversation
    if (otherUser == m_contactEmail) {
        displayMessages(messages);
    } else {
        qDebug() << "⚠️ Ignoring messages for different conversation:" << otherUser;
    }
}

void ChatWindow::displayMessages(const QJsonArray &messages)
{
    qDebug() << "=== DISPLAYING MESSAGES ===";
    qDebug() << "Total messages to display:" << messages.size();

    // Clear existing messages
    QLayoutItem* item;
    while ((item = m_messagesLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    // Add messages to the chat
    for (const QJsonValue &messageValue : messages) {
        if (messageValue.isObject()) {
            QJsonObject messageObj = messageValue.toObject();

            QString sender = messageObj["sender"].toString();
            QString text = messageObj["text"].toString();
            QString timestamp = messageObj["created_at"].toString();
            bool isMe = messageObj["is_me"].toBool();

            qDebug() << "  📨 Message from" << sender << ":" << text;

            addMessageToChat(sender, text, timestamp, isMe);
        }
    }

    // Scroll to bottom to show latest messages
    scrollToBottom();
}

void ChatWindow::addMessageToChat(const QString &sender, const QString &message, const QString &timestamp, bool isMe)
{
    // Create a single widget for the message bubble
    QWidget *messageBubble = new QWidget();

    QHBoxLayout *bubbleLayout = new QHBoxLayout(messageBubble);
    bubbleLayout->setContentsMargins(12, 8, 12, 8);

    QLabel *messageLabel = new QLabel(message);
    messageLabel->setWordWrap(true);
    messageLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    bubbleLayout->addWidget(messageLabel);

    // Apply styling based on who sent the message
    QString styleSheet = isMe ?
                             "background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #00ffff, stop:1 #0088ff); color: #000000; border-radius: 15px; border-bottom-right-radius: 5px; padding: 8px 12px; margin: 2px 10px; max-width: 70%; font-size: 11pt;" :
                             "background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #ff00ff, stop:1 #ff88ff); color: #ffffff; border-radius: 15px; border-bottom-left-radius: 5px; padding: 8px 12px; margin: 2px 10px; max-width: 70%; font-size: 11pt;";

    messageBubble->setStyleSheet(styleSheet);

    // Create container for alignment
    QWidget *container = new QWidget();
    QHBoxLayout *containerLayout = new QHBoxLayout(container);
    containerLayout->setContentsMargins(0, 0, 0, 0);
    containerLayout->setSpacing(0);

    if (isMe) {
        containerLayout->addStretch();
        containerLayout->addWidget(messageBubble);
    } else {
        containerLayout->addWidget(messageBubble);
        containerLayout->addStretch();
    }

    m_messagesLayout->addWidget(container);
}

void ChatWindow::scrollToBottom()
{
    QTimer::singleShot(50, this, [this]() {
        QScrollBar *scrollBar = m_scrollArea->verticalScrollBar();
        scrollBar->setValue(scrollBar->maximum());
    });
}
