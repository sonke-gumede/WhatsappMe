#ifndef TABWIDGET_H
#define TABWIDGET_H

#include <QtGui/QTabWidget>
#include <QtGui/QPainter>
#include <QtGui/QStyleOption>

class TabWidget : public QTabWidget
{
    Q_OBJECT
public:
    explicit TabWidget(QWidget *parent = 0) : QTabWidget(parent) {}

protected:
    void paintEvent(QPaintEvent *)
    {
        // Draw nothing — lets parent background show through
        // This removes the native S60 pane border
    }
};

#endif // TABWIDGET_H
