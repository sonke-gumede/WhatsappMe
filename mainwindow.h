#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtGui/QMainWindow>
#include <QKeyEvent>
#include <QMenuBar>
#include <QAction>
#include <QMenu>


#include <QtGui/QStyledItemDelegate>
#include <QtGui/QPainter>
#include <QtGui/QPen>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QtGui/QListWidget>
#include <QtGui/QStyleOption>
#include <QtCore/QModelIndex>
#include <QtCore/QStringList>
#include <QtGui/QStyleOptionViewItemV4>


namespace Ui {
    class MainWindow;
}


// --- Delegate (goes in mainwindow.h before MainWindow class) --
class ChatItemDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit ChatItemDelegate(QObject *parent = 0) : QStyledItemDelegate(parent) {}

protected:
    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const
    {


        painter->save();

        QStyledItemDelegate::paint(painter, option, index);

        QString name    = index.data(Qt::UserRole).toString();
        QString preview = index.data(Qt::UserRole + 1).toString();
        QString time    = index.data(Qt::UserRole + 2).toString();

        // Avatar
        int avatarSize = 36;
        int avatarX    = option.rect.left() + 4;
        int avatarY    = option.rect.top() + (option.rect.height() - avatarSize) / 2;
        QRect avatarRect(avatarX, avatarY, avatarSize, avatarSize);

        static const QColor colors[] = {
            QColor("#E53935"), QColor("#8E24AA"), QColor("#1E88E5"),
            QColor("#00897B"), QColor("#F4511E"), QColor("#6D4C41"),
            QColor("#039BE5"), QColor("#43A047"), QColor("#FFB300"),
            QColor("#E91E63")
        };
        int colorIndex = name.isEmpty() ? 0 : (name.at(0).toUpper().unicode() - 'A') % 10;

        painter->setRenderHint(QPainter::Antialiasing);
        painter->setBrush(colors[colorIndex]);
        painter->setPen(Qt::NoPen);
        painter->drawEllipse(avatarRect);

        QFont initialFont = option.font;
        initialFont.setBold(true);
        initialFont.setPointSize(14);
        painter->setFont(initialFont);
        painter->setPen(Qt::white);
        painter->drawText(avatarRect, Qt::AlignCenter, name.left(1).toUpper());

        // Text area
        int textX  = avatarX + avatarSize + 6;
        QRect r    = QRect(textX, option.rect.top() + 4,
                           option.rect.width() - textX - 4,
                           option.rect.height() - 8);

        QFont nameFont = option.font;
        nameFont.setBold(true);
        nameFont.setPointSize(7);

        QFont previewFont = option.font;
        previewFont.setPointSize(6);

        QFont timeFont = option.font;
        timeFont.setPointSize(6);

        QPen normalPen = QPen(option.palette.highlightedText().color());
        QPen mutedPen  = QPen(option.palette.highlightedText().color());

        // Name
        painter->setFont(nameFont);
        painter->setPen(normalPen);
        int timeWidth  = QFontMetrics(timeFont).width(time) + 2;
        QRect nameRect = QRect(r.left(), r.top(), r.width() - timeWidth, 18);
        painter->drawText(nameRect, Qt::AlignLeft | Qt::AlignVCenter,
                          QFontMetrics(nameFont).elidedText(name, Qt::ElideRight, nameRect.width()));

        // Time
        painter->setFont(timeFont);
        painter->setPen(mutedPen);
        QRect timeRect = QRect(r.right() - timeWidth, r.top(), timeWidth, 18);
        painter->drawText(timeRect, Qt::AlignRight | Qt::AlignVCenter, time);

        // Preview
        painter->setFont(previewFont);
        painter->setPen(mutedPen);
        QRect previewRect = QRect(r.left(), r.top() + 18, r.width(), 16);
        painter->drawText(previewRect, Qt::AlignLeft | Qt::AlignVCenter,
                          QFontMetrics(previewFont).elidedText(preview, Qt::ElideRight, previewRect.width()));


        painter->restore();




    }

    QSize sizeHint(const QStyleOptionViewItem &, const QModelIndex &) const
    {
        return QSize(240, 52);
    }
};


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    enum ScreenOrientation {
        ScreenOrientationLockPortrait,
        ScreenOrientationLockLandscape,
        ScreenOrientationAuto
    };

    explicit MainWindow(QWidget *parent = 0);
    virtual ~MainWindow();

    void setOrientation(ScreenOrientation orientation);
    void showExpanded();

private:
    Ui::MainWindow *ui;

    void setupTabs();
    void setupChatsTab();
    void setupStatusTab();
    void setupCallsTab();
    void setupSoftkeys();

protected:
    void keyPressEvent(QKeyEvent *event);
    void paintEvent(QPaintEvent *event);
};

#endif // MAINWINDOW_H
