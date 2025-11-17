#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPropertyAnimation>

// Forward-declare all your page classes
class SignupWindow;
class LoginWindow;
class ContactsWindow;
class LoadingWindow;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void showLoginPage();
    void showSignupPage();
    void showContactsPage();
    void showLoadingPage(QWidget* onFinishedPage);

private:
    void switchPages(QWidget *to);  // ADD THIS MISSING FUNCTION

    QStackedWidget *m_stack;

    SignupWindow *m_signupPage;
    LoginWindow *m_loginPage;
    ContactsWindow *m_contactsPage;
    LoadingWindow *m_loadingPage;
};

#endif // MAINWINDOW_H
