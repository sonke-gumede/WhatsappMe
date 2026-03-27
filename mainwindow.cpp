#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QtCore/QCoreApplication>
#include <QStyle>
#include <QStyleOption>
#include <QPainter>
#include <QVBoxLayout>
#include <QListWidget>
#include <QListWidgetItem>
#include <QKeyEvent>
#include <QMenuBar>
#include <QAction>
#include <QMenu>
#include <QApplication>
#include <QDebug>
#include "tabwidget.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setupTabs();
    setupChatsTab();
    setupStatusTab();
    setupCallsTab();
    setupSoftkeys();
}

// --- TABS -----------------------------------------------------
void MainWindow::setupTabs()
{
    // Remove any tabs Qt Designer added
    while (ui->tabWidget->count() > 0)
        ui->tabWidget->removeTab(0);

    // Create tab pages
    QWidget *chatsPage  = new QWidget();
    QWidget *statusPage = new QWidget();
    QWidget *callsPage  = new QWidget();

    // Add tabs programmatically
    ui->tabWidget->addTab(chatsPage,  tr("Chats"));
    ui->tabWidget->addTab(statusPage, tr("Status"));
    ui->tabWidget->addTab(callsPage,  tr("Calls"));

    ui->tabWidget->setCurrentIndex(0);
}

// --- CHATS TAB ------------------------------------------------
void MainWindow::setupChatsTab()
{
    QWidget *page = ui->tabWidget->widget(0);

    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    QListWidget *chatList = new QListWidget(page);



    // Add items using UserRole instead of plain strings
    struct Entry { QString name, preview, time; };
    Entry entries[] = {
        { "John Doe",   "Hey, are you there?", "10:32"     },
        { "Jane Smith", "See you tomorrow!",   "09:15"     },
        { "Work Group", "Meeting at 3pm",      "08:45"     },
        { "Mom",        "Call me when free",   "Yesterday" },
        { "Mike",       "Lol okay",            "Yesterday" },
        { "Alice",      "Thanks!",             "Monday"    }
    };

    for (int i = 0; i < 6; i++) {
        QListWidgetItem *item = new QListWidgetItem();
        item->setData(Qt::UserRole,     entries[i].name);
        item->setData(Qt::UserRole + 1, entries[i].preview);
        item->setData(Qt::UserRole + 2, entries[i].time);
        item->setSizeHint(QSize(240, 52));
        chatList->addItem(item);
    }

    // Assign the delegate
    chatList->setItemDelegate(new ChatItemDelegate(chatList));

    layout->addWidget(chatList);
    page->setLayout(layout);
}

// --- STATUS TAB -----------------------------------------------
void MainWindow::setupStatusTab()
{
    QWidget *page = ui->tabWidget->widget(1);

    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    QListWidget *statusList = new QListWidget(page);

    QStringList statuses;
    statuses << "John Doe\nAt the gym · 2 min ago"
             << "Jane Smith\nBusy with work · 15 min ago"
             << "Mike\nAvailable · 1 hr ago"
             << "Alice\nOut for lunch · 2 hrs ago"
             << "Mom\nAt church · 3 hrs ago";

    foreach (const QString &entry, statuses) {
        QListWidgetItem *item = new QListWidgetItem(entry);
        item->setSizeHint(QSize(240, 52));
        statusList->addItem(item);
    }

    layout->addWidget(statusList);
    page->setLayout(layout);
}

// --- CALLS TAB ------------------------------------------------
void MainWindow::setupCallsTab()
{
    QWidget *page = ui->tabWidget->widget(2);

    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    QListWidget *callList = new QListWidget(page);

    QStringList calls;
    calls << "John Doe\nIncoming · Today, 10:30"
          << "Jane Smith\nOutgoing · Today, 09:10"
          << "Work Group\nMissed · Today, 08:40"
          << "Mom\nIncoming · Yesterday, 18:00"
          << "Mike\nOutgoing · Yesterday, 14:22"
          << "Alice\nMissed · Monday, 11:05";

    foreach (const QString &entry, calls) {
        QListWidgetItem *item = new QListWidgetItem(entry);
        item->setSizeHint(QSize(240, 52));
        callList->addItem(item);
    }

    layout->addWidget(callList);
    page->setLayout(layout);
}

// --- SOFTKEYS -------------------------------------------------
void MainWindow::setupSoftkeys()
{
    menuBar()->clear();

    // ? Left softkey - Options menu
    QMenu *optionsMenu = menuBar()->addMenu("Options");
    optionsMenu->addAction("New Chat");
    optionsMenu->addAction("Profile");
    optionsMenu->addAction("Settings");

    // ? Right softkey - Exit
    QAction *exitAction = new QAction("Exit", this);
    connect(exitAction, SIGNAL(triggered()), qApp, SLOT(quit()));
    menuBar()->addAction(exitAction);
}

// --- KEY NAVIGATION -------------------------------------------
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    int current = ui->tabWidget->currentIndex();
    int total   = ui->tabWidget->count();

    switch (event->key()) {
    case Qt::Key_Left:
        if (current > 0)
            ui->tabWidget->setCurrentIndex(current - 1);
        break;
    case Qt::Key_Right:
        if (current < total - 1)
            ui->tabWidget->setCurrentIndex(current + 1);
        break;
    default:
        QMainWindow::keyPressEvent(event);
        break;
    }
}

// --- PAINT EVENT ----------------------------------------------
void MainWindow::paintEvent(QPaintEvent *event)
{
    QStyleOption opt;
    opt.init(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
    QMainWindow::paintEvent(event);
}

// --- ORIENTATION ----------------------------------------------
void MainWindow::setOrientation(ScreenOrientation orientation)
{
#if defined(Q_OS_SYMBIAN)
    if (orientation != ScreenOrientationAuto) {
        const QStringList v = QString::fromAscii(qVersion()).split(QLatin1Char('.'));
        if (v.count() == 3 && (v.at(0).toInt() << 16 | v.at(1).toInt() << 8 | v.at(2).toInt()) < 0x040702) {
            qWarning("Screen orientation locking only supported with Qt 4.7.2 and above");
            return;
        }
    }
#endif
    Qt::WidgetAttribute attribute;
    switch (orientation) {
#if QT_VERSION < 0x040702
    case ScreenOrientationLockPortrait:
        attribute = static_cast<Qt::WidgetAttribute>(128);
        break;
    case ScreenOrientationLockLandscape:
        attribute = static_cast<Qt::WidgetAttribute>(129);
        break;
    default:
    case ScreenOrientationAuto:
        attribute = static_cast<Qt::WidgetAttribute>(130);
        break;
#else
    case ScreenOrientationLockPortrait:
        attribute = Qt::WA_LockPortraitOrientation;
        break;
    case ScreenOrientationLockLandscape:
        attribute = Qt::WA_LockLandscapeOrientation;
        break;
    default:
    case ScreenOrientationAuto:
        attribute = Qt::WA_AutoOrientation;
        break;
#endif
    };
    setAttribute(attribute, true);
}


// --- SHOW EXPANDED --------------------------------------------
void MainWindow::showExpanded()
{
#ifdef Q_OS_SYMBIAN
    showNormal();
#elif defined(Q_WS_MAEMO_5)
    showMaximized();
#else
    show();
#endif
}

MainWindow::~MainWindow()
{
    delete ui;
}
