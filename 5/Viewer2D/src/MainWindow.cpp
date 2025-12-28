#include "MainWindow.h"
#include "DrawingWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QCheckBox>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    // Центральный виджет
    auto* central = new QWidget(this);
    setCentralWidget(central);

    auto* vLayout = new QVBoxLayout(central);

    // Верхняя панель с кнопкой и чекбоксом
    auto* hLayout = new QHBoxLayout();
    auto* btnBuild = new QPushButton("Построить оболочку");
    auto* chkOnline = new QCheckBox("Пересчёт");
    chkOnline->setChecked(true);

    hLayout->addWidget(btnBuild);
    hLayout->addWidget(chkOnline);
    hLayout->addStretch();

    vLayout->addLayout(hLayout);

    // Канвас для рисования
    m_canvas = new DrawingWidget(this);
    vLayout->addWidget(m_canvas, 1);

    // Связываем сигналы с слотами
    connect(btnBuild, &QPushButton::clicked, this, &MainWindow::buildHull);
    connect(chkOnline, &QCheckBox::toggled, this, &MainWindow::toggleOnline);
}

void MainWindow::buildHull()
{
    m_canvas->computeHull();
}

void MainWindow::toggleOnline(bool flag)
{
    m_canvas->setOnlineMode(flag);
}
