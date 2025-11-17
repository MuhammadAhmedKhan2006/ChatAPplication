#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>
#include "tokenmanager.h"

class LoginWindow : public QWidget
{
    Q_OBJECT

public:
    LoginWindow(QWidget *parent = nullptr);

signals:
    void switchToSignup();
    void loginSuccessful();

private slots:
    void onLoginClicked();
    void onSignupLinkClicked();
    void onLoginFinished(QNetworkReply *reply);

private:
    QLineEdit *emailEdit;
    QLineEdit *passwordEdit;
    QPushButton *loginButton;
    QLabel *statusLabel;
    QLabel *signupLink;
    QNetworkAccessManager *networkManager;

    QString apiBaseUrl = "https://leady-unparolable-keeley.ngrok-free.dev/login";
};

#endif // LOGINWINDOW_H
