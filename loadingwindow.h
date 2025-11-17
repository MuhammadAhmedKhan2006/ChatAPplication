#ifndef LOADINGWINDOW_H
#define LOADINGWINDOW_H

#include <QWidget>
#include <QLabel>
#include <QTimer>
#include <QShowEvent>

class LoadingWindow : public QWidget
{
    Q_OBJECT

public:
    explicit LoadingWindow(QWidget *parent = nullptr);

signals:
    void loadingFinished();

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void onLoadingFinished();

private:
    QLabel *logoLabel;
    QTimer *timer;
};

#endif // LOADINGWINDOW_H
