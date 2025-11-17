#include "contactswindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QListWidgetItem>
#include <QFont>
#include <QTimer>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include "tokenmanager.h"
#include "chatwindow.h"
#include "messagemanager.h"

ContactsWindow::ContactsWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("ChatApp - Contacts");

    networkManager = new QNetworkAccessManager(this);
    messageManager = new MessageManager(this);

    QFrame *leftPanel = new QFrame(this);
    leftPanel->setObjectName("leftPanel");
    leftPanel->setMaximumWidth(450);
    leftPanel->setMinimumWidth(350);

    QLabel *logoLabel = new QLabel("ChatApp", this);
    logoLabel->setObjectName("logoLabel");

    searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Search chats...");

    newChatButton = new QPushButton("+", this);
    newChatButton->setObjectName("newChatButton");
    newChatButton->setFixedSize(40, 40);
    newChatButton->setCursor(Qt::PointingHandCursor);

    QHBoxLayout *topBarLayout = new QHBoxLayout();
    topBarLayout->addWidget(searchBar, 1);
    topBarLayout->addWidget(newChatButton);

    contactsList = new QListWidget(this);
    contactsList->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    contactsList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    contactsList->setSpacing(5);

    QLabel* profileIcon = new QLabel("U");
    profileIcon->setObjectName("profileIcon");
    profileIcon->setFixedSize(35, 35);
    profileIcon->setAlignment(Qt::AlignCenter);

    QString currentUserEmail = TokenManager::getInstance().readUserEmail();
    QString displayName = currentUserEmail.isEmpty() ? "User" : currentUserEmail.split("@").first();
    QLabel* profileName = new QLabel(displayName);
    profileName->setObjectName("profileNameLabel");

    logOutButton = new QPushButton("Log Out", this);
    logOutButton->setCursor(Qt::PointingHandCursor);
    logOutButton->setObjectName("logOutButton");

    QHBoxLayout *bottomBarLayout = new QHBoxLayout();
    bottomBarLayout->setContentsMargins(10, 5, 10, 5);
    bottomBarLayout->addWidget(profileIcon);
    bottomBarLayout->addWidget(profileName, 1);
    bottomBarLayout->addWidget(logOutButton);

    QVBoxLayout *leftPanelLayout = new QVBoxLayout(leftPanel);
    leftPanelLayout->setSpacing(15);
    leftPanelLayout->setContentsMargins(20, 20, 20, 20);
    leftPanelLayout->addWidget(logoLabel);
    leftPanelLayout->addLayout(topBarLayout);
    leftPanelLayout->addWidget(contactsList, 1);

    QFrame* separator = new QFrame();
    separator->setFrameShape(QFrame::HLine);
    separator->setObjectName("separatorLine");
    leftPanelLayout->addWidget(separator);
    leftPanelLayout->addLayout(bottomBarLayout);

    m_chatStack = new QStackedWidget(this);

    m_placeholderWidget = new QWidget();
    m_placeholderWidget->setObjectName("rightPanel");
    QVBoxLayout* placeholderLayout = new QVBoxLayout(m_placeholderWidget);
    QLabel* placeholderLabel = new QLabel("Select a contact to start messaging", this);
    placeholderLabel->setObjectName("placeholderLabel");
    placeholderLayout->addWidget(placeholderLabel, 0, Qt::AlignCenter);

    m_chatWindow = new ChatWindow();

    m_chatStack->addWidget(m_placeholderWidget);
    m_chatStack->addWidget(m_chatWindow);

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addWidget(leftPanel);
    mainLayout->addWidget(m_chatStack, 1);
    setLayout(mainLayout);

    QString qss = R"(
        ContactsWindow { background-color: transparent; }
        #leftPanel { background-color: rgba(10, 20, 30, 0.85); border-right: 1px solid #00ffff; }
        #rightPanel { background: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.7, fx:0.5, fy:0.5, stop:0 #002244, stop:1 #000000); }
        #placeholderLabel { font-size: 14pt; font-weight: bold; color: #aaaaaa; }
        #logoLabel { font-size: 14pt; font-weight: bold; color: #00ffff; qproperty-alignment: 'AlignCenter'; padding-bottom: 10px; border-bottom: 1px solid #007777; }
        QLineEdit { border: 1px solid #007777; border-radius: 5px; padding: 8px 12px; font-size: 10pt; background-color: rgba(0, 0, 0, 0.4); color: #ffffff; }
        QLineEdit:focus { border: 1px solid #00ffff; }
        QListWidget { background-color: transparent; border: none; color: #ffffff; font-size: 12pt; }
        QListWidget::item { background-color: transparent; border-bottom: 1px solid #004444; padding: 0px; margin: 0px; }
        QListWidget::item:selected, QListWidget::item:hover { background-color: rgba(0, 255, 255, 0.1); border-radius: 5px; }
        QListWidget QScrollBar:vertical { border: none; background: rgba(0,0,0,0.3); width: 10px; margin: 0px; }
        QListWidget QScrollBar::handle:vertical { background: #00ffff; min-height: 20px; border-radius: 5px; }
        #avatarLabel { background-color: #ff00ff; color: white; font-size: 14pt; font-weight: bold; border-radius: 22px; }
        #nameLabel { color: #ffffff; font-weight: bold; font-size: 11pt; }
        #emailLabel { color: #aaaaaa; font-size: 9pt; }
        #separatorLine { border: none; border-top: 1px solid #004444; margin-top: 5px; margin-bottom: 5px; }
        #profileIcon { background-color: #00ffff; color: #000; font-size: 11pt; font-weight: bold; border-radius: 17px; }
        #profileNameLabel { color: #ffffff; font-weight: bold; font-size: 10pt; padding-left: 10px; }
        QPushButton { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #00ffff, stop:1 #ff00ff); color: white; border: none; border-radius: 5px; padding: 10px; font-size: 11pt; font-weight: bold; }
        QPushButton:hover { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #33ffff, stop:1 #ff33ff); }
        #newChatButton { background-color: #00ffff; color: #000; border: none; border-radius: 20px; font-size: 20pt; font-weight: bold; padding: 0px; padding-bottom: 4px; }
        #newChatButton:hover { background-color: #ff00ff; color: #fff; }
        #logOutButton { background-color: transparent; color: #ff4444; border: 1px solid #ff4444; border-radius: 5px; padding: 5px 10px; font-size: 9pt; font-weight: bold; }
        #logOutButton:hover { background-color: #ff4444; color: #ffffff; }
    )";
    this->setStyleSheet(qss);

    connect(contactsList, &QListWidget::itemClicked, this, &ContactsWindow::onContactClicked);
    connect(logOutButton, &QPushButton::clicked, this, &ContactsWindow::onLogOutClicked);
    connect(searchBar, &QLineEdit::textChanged, this, &ContactsWindow::onSearchQueryChanged);
    connect(m_chatWindow, &ChatWindow::backToContacts, this, &ContactsWindow::showPlaceholder);
    connect(networkManager, &QNetworkAccessManager::finished, this, &ContactsWindow::onGetUsersFinished);

    QTimer::singleShot(100, this, &ContactsWindow::loadContacts);
}

void ContactsWindow::prepareToLoad()
{
    m_needsLoading = true;
}

void ContactsWindow::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    if (m_needsLoading) {
        contactsList->clear();
        QTimer::singleShot(0, this, &ContactsWindow::loadContacts);
        m_needsLoading = false;
    }
}

void ContactsWindow::loadContacts()
{
    qDebug() << "=== LOADING CONTACTS FROM API ===";

    QString token = TokenManager::getInstance().readToken();
    if (token.isEmpty()) {
        qDebug() << "❌ No token found - user not logged in";
        return;
    }

    QNetworkRequest request;
    request.setUrl(QUrl(apiBaseUrl + "/getAllUsers"));
    request.setRawHeader("ngrok-skip-browser-warning", "true");
    request.setRawHeader("Authorization", ("Bearer " + token).toUtf8());
    request.setRawHeader("User-Agent", "ChatApp/1.0");
    request.setRawHeader("Accept", "application/json");

    qDebug() << "📡 Fetching users from:" << (apiBaseUrl + "/getAllUsers");

    networkManager->get(request);
}

void ContactsWindow::onGetUsersFinished(QNetworkReply *reply)
{
    if (!reply) {
        qDebug() << "❌ Reply object is null";
        return;
    }

    QVariant statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
    QByteArray responseData = reply->readAll();
    QString responseString = QString::fromUtf8(responseData);

    qDebug() << "=== GET USERS RESPONSE ===";
    qDebug() << "Status code:" << statusCode.toInt();
    qDebug() << "Response:" << responseString;
    qDebug() << "=========================";

    if (reply->error() == QNetworkReply::NoError && statusCode.toInt() == 200) {
        QJsonDocument jsonDoc = QJsonDocument::fromJson(responseData);

        if (!jsonDoc.isNull() && jsonDoc.isObject()) {
            QJsonObject jsonObj = jsonDoc.object();

            if (jsonObj.contains("users") && jsonObj["users"].isArray()) {
                QJsonArray usersArray = jsonObj["users"].toArray();

                qDebug() << "✅ Successfully loaded" << usersArray.size() << "users";

                contactsList->clear();

                QString currentUserEmail = TokenManager::getInstance().readUserEmail();
                qDebug() << "👤 Current user email:" << currentUserEmail;

                // Use regular for loop to avoid range-loop issues
                for (int i = 0; i < usersArray.size(); ++i) {
                    QJsonObject user = usersArray[i].toObject();
                    QString email = user["email"].toString();
                    QString username = user["username"].toString();

                    if (email == currentUserEmail) {
                        qDebug() << "⏩ Skipping current user:" << username << "(" << email << ")";
                        continue;
                    }

                    qDebug() << "  Adding user:" << username << "(" << email << ")";
                    addContactToList(email, username);
                }

                if (contactsList->count() == 0) {
                    qDebug() << "ℹ️ No other users found to display";
                }
            } else {
                qDebug() << "❌ 'users' field missing or not an array in response";
            }
        } else {
            qDebug() << "❌ Invalid JSON response";
        }
    } else {
        qDebug() << "❌ Failed to load users:" << reply->errorString();
    }

    reply->deleteLater();
}

void ContactsWindow::addContactToList(const QString &email, const QString &username)
{
    QFont nameFont("Arial", 11, QFont::Bold);
    QFont emailFont("Arial", 9);

    QWidget *itemWidget = new QWidget();
    QHBoxLayout *itemLayout = new QHBoxLayout(itemWidget);
    itemLayout->setContentsMargins(10, 5, 10, 5);
    itemLayout->setSpacing(10);

    QLabel *avatarLabel = new QLabel(username.left(1).toUpper());
    avatarLabel->setObjectName("avatarLabel");
    avatarLabel->setFixedSize(45, 45);
    avatarLabel->setAlignment(Qt::AlignCenter);

    QVBoxLayout *textLayout = new QVBoxLayout();
    textLayout->setSpacing(0);

    QLabel *nameLabel = new QLabel(username);
    nameLabel->setObjectName("nameLabel");
    nameLabel->setFont(nameFont);

    QLabel *emailLabel = new QLabel(email);
    emailLabel->setObjectName("emailLabel");
    emailLabel->setFont(emailFont);

    textLayout->addWidget(nameLabel);
    textLayout->addWidget(emailLabel);

    itemLayout->addWidget(avatarLabel);
    itemLayout->addLayout(textLayout, 1);

    itemWidget->setLayout(itemLayout);

    QListWidgetItem *item = new QListWidgetItem(contactsList);
    item->setSizeHint(itemWidget->sizeHint());

    QVariantMap userData;
    userData["email"] = email;
    userData["username"] = username;
    item->setData(Qt::UserRole, userData);

    contactsList->addItem(item);
    contactsList->setItemWidget(item, itemWidget);
}

void ContactsWindow::onContactClicked(QListWidgetItem *item)
{
    if (!item) return;

    QVariantMap userData = item->data(Qt::UserRole).toMap();
    QString contactEmail = userData["email"].toString();
    QString contactUsername = userData["username"].toString();

    qDebug() << "=== CONTACT SELECTED ===";
    qDebug() << "Username:" << contactUsername;
    qDebug() << "Email:" << contactEmail;
    qDebug() << "=======================";

    m_chatWindow->prepareChat(contactEmail, contactUsername);
    m_chatStack->setCurrentWidget(m_chatWindow);
}

void ContactsWindow::onLogOutClicked()
{
    contactsList->clear();
    showPlaceholder();
    emit logOut();
}

void ContactsWindow::onSearchQueryChanged(const QString &text)
{
    for(int i = 0; i < contactsList->count(); ++i)
    {
        QListWidgetItem *item = contactsList->item(i);
        QVariantMap userData = item->data(Qt::UserRole).toMap();
        QString username = userData["username"].toString();
        QString email = userData["email"].toString();

        bool matches = username.contains(text, Qt::CaseInsensitive) ||
                       email.contains(text, Qt::CaseInsensitive);

        item->setHidden(!matches);
    }
}

void ContactsWindow::showPlaceholder()
{
    m_chatStack->setCurrentWidget(m_placeholderWidget);
}
