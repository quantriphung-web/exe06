#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "circlewidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onChangeColor();
    void onClear();
    void onSave();
    void onOpen();

private:
    CircleWidget *m_circleWidget;
};

#endif // MAINWINDOW_H
