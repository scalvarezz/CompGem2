#pragma once
#include <QMainWindow>

class DrawingWidget;
class QPushButton;
class QCheckBox;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void buildHull();        // вызов вычисления выпуклой оболочки
    void toggleOnline(bool); // переключение онлайн-режима

private:
    DrawingWidget* m_canvas;
};
