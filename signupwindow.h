#ifndef SIGNUPWINDOW_H
#define SIGNUPWINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QNetworkAccessManager>
#include <QNetworkReply>

class SignupWindow : public QWidget
{
    Q_OBJECT

public:
    SignupWindow(QWidget *parent = nullptr);

signals:
    void switchToLogin();
    void signupSuccessful();

private slots:
    void onSignupClicked();
    void onLoginLinkClicked();
    void onSignupFinished(QNetworkReply *reply);

private:
    QLineEdit *emailEdit;
    QLineEdit *usernameEdit;
    QLineEdit *passwordEdit;
    QPushButton *signupButton;
    QLabel *statusLabel;
    QLabel *loginLink;
    QNetworkAccessManager *networkManager;

    QString apiBaseUrl = "https://leady-unparolable-keeley.ngrok-free.dev/signup";
};

#endif // SIGNUPWINDOW_H
