#include "loadingwindow.h"
#include <QVBoxLayout>
#include <QGraphicsDropShadowEffect>

LoadingWindow::LoadingWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("ChatApp - Loading");

    // --- Logo ---
    logoLabel = new QLabel("ChatApp", this);
    logoLabel->setObjectName("logoLabel");

    // --- 3D "FLOAT" EFFECT ---
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(50);
    shadow->setXOffset(0);
    shadow->setYOffset(0);
    shadow->setColor(QColor(0, 255, 255, 150));
    logoLabel->setGraphicsEffect(shadow);

    // --- Layout ---
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(logoLabel, 0, Qt::AlignCenter);
    setLayout(mainLayout);

    // --- Timer ---
    timer = new QTimer(this);

    // timer->setSingleShot(true); // <-- THIS LINE HAS BEEN DELETED

    // Timer duration (1.5 seconds)
    // We will start the timer in showEvent

    // --- Stylesheet ---
    QString qss = R"(
        LoadingWindow {
            background: qradialgradient(
                spread:pad, cx:0.5, cy:0.5, radius:0.7,
                fx:0.5, fy:0.5,
                stop:0 #002244, stop:1 #000000
            );
        }
        #logoLabel {
            font-size: 50pt;
            font-weight: bold;
            color: #ffffff;
        }
    )";
    this->setStyleSheet(qss);

    // --- Connections ---
    connect(timer, &QTimer::timeout, this, &LoadingWindow::onLoadingFinished);
}

// This function is called automatically when switchWindows() shows this window
void LoadingWindow::showEvent(QShowEvent *event)
{
    // When the window is shown, start the 1.5 second timer
    timer->start(1500);
    QWidget::showEvent(event); // Call the base class implementation
}

void LoadingWindow::onLoadingFinished()
{
    timer->stop(); // This stop() is now critical, and prevents repeats
    emit loadingFinished();
}
