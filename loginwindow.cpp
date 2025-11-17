#include "loginwindow.h"
#include <QFont>
#include <QCursor>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QNetworkRequest>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>
#include <QDebug>
#include <QRegularExpression>
#include "tokenmanager.h"

LoginWindow::LoginWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("ChatApp - Login");

    // Initialize network manager
    networkManager = new QNetworkAccessManager(this);

    QFrame *centralCard = new QFrame(this);
    centralCard->setObjectName("centralCard");
    centralCard->setMaximumWidth(450);

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(40);
    shadow->setXOffset(0);
    shadow->setYOffset(0);
    shadow->setColor(QColor(0, 200, 255, 100));
    centralCard->setGraphicsEffect(shadow);

    // --- Create widgets for the card ---
    QLabel *logoLabel = new QLabel("ChatApp", this);
    logoLabel->setObjectName("logoLabel");

    QLabel *titleLabel = new QLabel("Welcome Back", this);
    titleLabel->setObjectName("titleLabel");

    QLabel *emailLabel = new QLabel("Email:", this);
    emailEdit = new QLineEdit(this);
    emailEdit->setPlaceholderText("Enter your email");

    QLabel *passwordLabel = new QLabel("Password:", this);
    passwordEdit = new QLineEdit(this);
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setPlaceholderText("Enter your password");

    loginButton = new QPushButton("Login", this);
    statusLabel = new QLabel(this);
    statusLabel->setObjectName("statusLabel");
    statusLabel->setWordWrap(true);

    signupLink = new QLabel("<a href='#'>Don't have an account? Signup</a>", this);
    signupLink->setTextFormat(Qt::RichText);
    signupLink->setTextInteractionFlags(Qt::TextBrowserInteraction);
    signupLink->setOpenExternalLinks(false);
    signupLink->setCursor(QCursor(Qt::PointingHandCursor));
    signupLink->setObjectName("link");

    // --- Create layout for the card ---
    QVBoxLayout *cardLayout = new QVBoxLayout(centralCard);
    cardLayout->setSpacing(15);
    cardLayout->setContentsMargins(40, 40, 40, 40);

    cardLayout->addWidget(logoLabel);
    cardLayout->addSpacing(5);

    cardLayout->addWidget(titleLabel);
    cardLayout->addWidget(emailLabel);
    cardLayout->addWidget(emailEdit);
    cardLayout->addWidget(passwordLabel);
    cardLayout->addWidget(passwordEdit);
    cardLayout->addSpacing(10);
    cardLayout->addWidget(loginButton);
    cardLayout->addWidget(statusLabel);
    cardLayout->addSpacing(10);
    cardLayout->addWidget(signupLink);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(centralCard, 0, Qt::AlignCenter);
    setLayout(mainLayout);

    // --- Apply the stylesheet ---
    QString qss = R"(
        LoginWindow { background: qradialgradient( spread:pad, cx:0.5, cy:0.5, radius:0.7, fx:0.5, fy:0.5, stop:0 #002244, stop:1 #000000 ); }
        #centralCard { background-color: rgba(10, 20, 30, 0.85); border-radius: 12px; border: 1px solid #00ffff; }

        #logoLabel {
            font-size: 10pt;
            font-weight: bold;
            color: #007777;
            qproperty-alignment: 'AlignCenter';
        }

        #titleLabel { font-size: 24pt; font-weight: bold; color: #ffffff; qproperty-alignment: 'AlignCenter'; }
        QLabel { font-size: 11pt; color: #dddddd; font-weight: bold; }
        QLineEdit { border: 1px solid #007777; border-radius: 5px; padding: 10px; font-size: 10pt; background-color: rgba(0, 0, 0, 0.4); color: #ffffff; }
        QLineEdit:focus { border: 1px solid #00ffff; }
        QPushButton { background: qlineargradient( x1:0, y1:0, x2:1, y2:0, stop:0 #00ffff, stop:1 #ff00ff ); color: white; border: none; border-radius: 5px; padding: 10px; font-size: 11pt; font-weight: bold; }
        QPushButton:hover { background: qlineargradient( x1:0, y1:0, x2:1, y2:0, stop:0 #33ffff, stop:1 #ff33ff ); }
        QPushButton:pressed { background-color: #ff00ff; }
        QPushButton:disabled { background: #666666; color: #cccccc; }
        #statusLabel { color: #ff4444; qproperty-alignment: 'AlignCenter'; font-weight: normal; padding: 5px; }
        #link { qproperty-alignment: 'AlignCenter'; font-size: 9pt; font-weight: normal; }
        #link a { color: #ff00ff; text-decoration: none; }
        #link a:hover { text-decoration: underline; }
    )";
    this->setStyleSheet(qss);

    // --- Connections ---
    connect(loginButton, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(signupLink, &QLabel::linkActivated, this, &LoginWindow::onSignupLinkClicked);
    connect(networkManager, &QNetworkAccessManager::finished, this, &LoginWindow::onLoginFinished);
}

void LoginWindow::onLoginClicked()
{
    QString email = emailEdit->text().trimmed();
    QString password = passwordEdit->text();

    // Validation
    if(email.isEmpty() || password.isEmpty()) {
        statusLabel->setText("Please fill all fields.");
        statusLabel->setStyleSheet("color: #ff4444;");
        return;
    }

    // Email validation
    QRegularExpression emailRegex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    if(!emailRegex.match(email).hasMatch()) {
        statusLabel->setText("Please enter a valid email address.");
        statusLabel->setStyleSheet("color: #ff4444;");
        return;
    }

    loginButton->setEnabled(false);
    statusLabel->setText("Logging in...");
    statusLabel->setStyleSheet("color: #ffff00;");

    // Prepare JSON data matching backend expectations
    QJsonObject jsonData;
    jsonData["email"] = email;
    jsonData["password"] = password;

    QJsonDocument jsonDoc(jsonData);
    QByteArray postData = jsonDoc.toJson();

    qDebug() << "=== SENDING LOGIN REQUEST ===";
    qDebug() << "URL:" << apiBaseUrl;
    qDebug() << "JSON Data:" << jsonData;
    qDebug() << "=============================";

    // Create network request
    QNetworkRequest request;
    request.setUrl(QUrl(apiBaseUrl));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // 🔥 CRITICAL: ngrok bypass header - THIS IS MANDATORY FOR NGROK!
    request.setRawHeader("ngrok-skip-browser-warning", "true");
    request.setRawHeader("User-Agent", "ChatApp/1.0");
    request.setRawHeader("Accept", "application/json");

    qDebug() << "✅ Request headers set with ngrok bypass";

    // Send POST request
    networkManager->post(request, postData);
}

void LoginWindow::onLoginFinished(QNetworkReply *reply)
{
    // Re-enable button
    loginButton->setEnabled(true);

    // Get HTTP status code
    QVariant statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
    QByteArray responseData = reply->readAll();
    QString responseString = QString::fromUtf8(responseData);

    qDebug() << "=== LOGIN API RESPONSE ===";
    qDebug() << "Response status:" << statusCode.toInt();
    qDebug() << "Response data:" << responseString;
    qDebug() << "Error string:" << reply->errorString();
    qDebug() << "==========================";

    if (reply->error() == QNetworkReply::NoError && statusCode.toInt() == 200) {
        // SUCCESS
        QJsonDocument jsonDoc = QJsonDocument::fromJson(responseData);
        QString successMessage = "✓ Login successful!";

        if (!jsonDoc.isNull()) {
            QJsonObject jsonObj = jsonDoc.object();

            // Extract message
            if (jsonObj.contains("message")) {
                QString serverMessage = jsonObj["message"].toString();
                successMessage = "✓ " + serverMessage;
            }

            // Save JWT token
            if (jsonObj.contains("token")) {
                QString token = jsonObj["token"].toString();

                // Save token and email
                TokenManager::getInstance().saveToken(token);
                TokenManager::getInstance().saveUserEmail(emailEdit->text().trimmed());

                qDebug() << "✅ JWT Token saved successfully!";
                qDebug() << "User:" << emailEdit->text().trimmed();
                qDebug() << "Token length:" << token.length();
            }
        }

        statusLabel->setText(successMessage);
        statusLabel->setStyleSheet("color: #00ff00;");

        qDebug() << "LOGIN SUCCESS - User authenticated";

        // Clear fields and emit success signal
        QTimer::singleShot(1500, this, [this]() {
            emailEdit->clear();
            passwordEdit->clear();
            emit loginSuccessful();
        });

    } else {
        // Handle errors
        QString errorMessage;

        if (statusCode.isValid()) {
            int httpStatus = statusCode.toInt();

            if (httpStatus == 400) {
                errorMessage = "Error: Email and password are required.";
            }
            else if (httpStatus == 401) {
                errorMessage = "Error: Invalid email or password.";
            }
            else if (httpStatus == 404) {
                errorMessage = "Error: User not found.";
            }
            else if (httpStatus == 500) {
                errorMessage = "Error: Server error. Please try again later.";
            }
            else {
                errorMessage = responseString.isEmpty()
                ? QString("Error: HTTP %1").arg(httpStatus)
                : "Error: " + responseString;
            }
        } else {
            // Network errors
            if (reply->errorString().contains("HostNotFound", Qt::CaseInsensitive)) {
                errorMessage = "Cannot connect to server.\nCheck internet & backend status.";
            }
            else if (reply->errorString().contains("Connection refused", Qt::CaseInsensitive)) {
                errorMessage = "Connection refused. Backend may be down.";
            }
            else {
                errorMessage = "Network Error: " + reply->errorString();
            }
        }

        statusLabel->setText(errorMessage);
        statusLabel->setStyleSheet("color: #ff4444;");

        qDebug() << "Login failed:" << errorMessage;
    }

    reply->deleteLater();
}

void LoginWindow::onSignupLinkClicked()
{
    emit switchToSignup();
}
