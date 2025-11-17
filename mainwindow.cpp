#include "mainwindow.h"
#include <QVBoxLayout>
#include <QPropertyAnimation>  // ADD THIS

// Include all your page headers
#include "signupwindow.h"
#include "loginwindow.h"
#include "contactswindow.h"
#include "loadingwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // --- 1. Create the Stack ---
    m_stack = new QStackedWidget(this);

    // --- 2. Create all the pages ---
    m_signupPage = new SignupWindow();
    m_loginPage = new LoginWindow();
    m_contactsPage = new ContactsWindow();
    m_loadingPage = new LoadingWindow();

    // --- 3. Add pages to the stack ---
    m_stack->addWidget(m_loadingPage);
    m_stack->addWidget(m_signupPage);
    m_stack->addWidget(m_loginPage);
    m_stack->addWidget(m_contactsPage);

    // --- 4. Set the stack as the central widget ---
    this->setCentralWidget(m_stack);

    // --- 5. Connect all navigation signals ---

    // Auth transitions
    connect(m_signupPage, &SignupWindow::switchToLogin, this, &MainWindow::showLoginPage);
    connect(m_loginPage, &LoginWindow::switchToSignup, this, &MainWindow::showSignupPage);

    // Main App Flow
    connect(m_loginPage, &LoginWindow::loginSuccessful, this, &MainWindow::showContactsPage);
    connect(m_contactsPage, &ContactsWindow::logOut, this, &MainWindow::showLoginPage);

    // --- 6. Set initial state ---
    showLoadingPage(m_signupPage);

    // Show maximized to fill screen but respect taskbar
    this->showMaximized();
}

MainWindow::~MainWindow() { }

// --- ADD THIS MISSING FUNCTION ---
void MainWindow::switchPages(QWidget *to)
{
    m_stack->setWindowOpacity(0.0);
    m_stack->setCurrentWidget(to);
    QPropertyAnimation *fadeIn = new QPropertyAnimation(m_stack, "windowOpacity");
    fadeIn->setDuration(200);
    fadeIn->setStartValue(0.0);
    fadeIn->setEndValue(1.0);
    fadeIn->start(QAbstractAnimation::DeleteWhenStopped);
}

// --- Your navigation slots ---

void MainWindow::showLoginPage()
{
    switchPages(m_loginPage);
}

void MainWindow::showSignupPage()
{
    switchPages(m_signupPage);
}

void MainWindow::showContactsPage()
{
    m_contactsPage->prepareToLoad();
    switchPages(m_contactsPage);
}

void MainWindow::showLoadingPage(QWidget* onFinishedPage)
{
    disconnect(m_loadingPage, &LoadingWindow::loadingFinished, 0, 0);
    connect(m_loadingPage, &LoadingWindow::loadingFinished, this, [=]() {
        switchPages(onFinishedPage);
    });
    m_stack->setCurrentWidget(m_loadingPage);
}
