#include "MainWindow.h"
#include "CanvasWidget.h"

#include <QPushButton>
#include <QRadioButton>
#include <QStatusBar>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include "ui_MainWindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    Ui::MainWindow ui;
    ui.setupUi(this);

    m_btnCreateSecond   = findChild<QPushButton*>("btnCreateSecond");
    m_btnFinalizeSecond = findChild<QPushButton*>("btnFinalizeSecond");
    m_btnCompute        = findChild<QPushButton*>("btnCompute");
    m_btnClear = findChild<QPushButton*>("btnClear");
    if (!m_btnClear) m_btnClear = findChild<QPushButton*>("pushButtonClear");
    if (!m_btnClear) m_btnClear = findChild<QPushButton*>("pushButton_4");

    if (!m_btnClear) {
        qWarning() << "[UI] Кнопка очистки не найдена. Проверьте objectName в .ui (должен быть 'btnClear')";
    } else {
        bool ok = connect(m_btnClear, &QPushButton::clicked,
                          this, &MainWindow::onClearAll);
        qWarning() << "[UI] connect(btnClear->clicked) =" << ok;
    };

    m_rbIntersect  = findChild<QRadioButton*>("rbIntersect");
    m_rbUnion      = findChild<QRadioButton*>("rbUnion");
    m_rbDifference = findChild<QRadioButton*>("rbDifference");

    QWidget* placeholder = findChild<QWidget*>("canvasPlaceholder");
    m_canvas = new CanvasWidget(this);

    if (placeholder) {
        auto* parentLay = qobject_cast<QBoxLayout*>(placeholder->parentWidget()->layout());
        if (parentLay) {
            int idx = parentLay->indexOf(placeholder);
            parentLay->insertWidget(idx, m_canvas, 1);
            placeholder->hide();
            placeholder->deleteLater();
        } else {
            QWidget* cw = findChild<QWidget*>("centralwidget");
            if (!cw) cw = new QWidget(this), setCentralWidget(cw);
            auto* lay = new QHBoxLayout(cw);
            lay->setContentsMargins(10,10,10,10);
            lay->addWidget(m_canvas, 1);
        }
    } else {
        setCentralWidget(m_canvas);
    }

    connect(m_btnCreateSecond,   &QPushButton::clicked, this, &MainWindow::onCreateSecond);
    connect(m_btnFinalizeSecond, &QPushButton::clicked, this, &MainWindow::onFinalizeSecond);
    connect(m_btnCompute,        &QPushButton::clicked, this, &MainWindow::onCompute);
    connect(m_btnClear,          &QPushButton::clicked, this, &MainWindow::onClearAll);

    statusBar()->showMessage("ЛКМ — добавление/перетаскивание точек. "
                             "Двойной клик или 'Создать второй' — завершить A; "
                             "ещё двойной — завершить B.");
}


void MainWindow::onCreateSecond() {
    if (m_canvas) {
        m_canvas->finalizeFirst();
        statusBar()->showMessage("Добавляйте точки полигона B. Двойной клик — завершить B.");
    }
}

void MainWindow::onFinalizeSecond() {
    if (m_canvas) {
        m_canvas->finalizeSecond();
        statusBar()->showMessage("Оба полигона зафиксированы. Выберите операцию или очистите сцену.");
    }
}

void MainWindow::onCompute() {
    if (!m_canvas) return;
    if (m_rbIntersect && m_rbIntersect->isChecked()) {
        m_canvas->setOp(CanvasWidget::Op::Intersect);
        statusBar()->showMessage("Операция: Пересечение");
    } else if (m_rbUnion && m_rbUnion->isChecked()) {
        m_canvas->setOp(CanvasWidget::Op::Union);
        statusBar()->showMessage("Операция: Объединение");
    } else if (m_rbDifference && m_rbDifference->isChecked()) {
        m_canvas->setOp(CanvasWidget::Op::Difference);
        statusBar()->showMessage("Операция: Разность (A \\ B)");
    }
}


void MainWindow::onClearAll() {
    if (!m_canvas) return;
    m_canvas->clearAll();         
    statusBar()->showMessage("Сцена очищена. Начните с полигона A.");
}

