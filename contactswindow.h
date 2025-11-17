#ifndef CONTACTSWINDOW_H
#define CONTACTSWINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QShowEvent>
#include <QStackedWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>

class ChatWindow;
class MessageManager;

class ContactsWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ContactsWindow(QWidget *parent = nullptr);
    void prepareToLoad();

signals:
    void logOut();

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void onContactClicked(QListWidgetItem *item);
    void onLogOutClicked();
    void onSearchQueryChanged(const QString &text);
    void showPlaceholder();
    void onGetUsersFinished(QNetworkReply *reply);

private:
    void loadContacts();
    void addContactToList(const QString &email, const QString &username);

    QLineEdit *searchBar;
    QPushButton *newChatButton;
    QListWidget *contactsList;
    QPushButton *logOutButton;

    bool m_needsLoading = true;

    QStackedWidget *m_chatStack;
    QWidget *m_placeholderWidget;
    ChatWindow *m_chatWindow;

    QNetworkAccessManager *networkManager;
    MessageManager *messageManager;
    QString apiBaseUrl = "https://leady-unparolable-keeley.ngrok-free.dev";
};

#endif // CONTACTSWINDOW_H
