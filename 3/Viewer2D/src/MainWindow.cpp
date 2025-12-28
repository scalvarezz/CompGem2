#include "MainWindow.h"
#include "DrawingWidget.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QToolBar>
#include <QAction>
#include <QStatusBar>
#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QGroupBox>
#include <QMessageBox>
#include <QSplitter>
#include <QGridLayout>

#include <string>

#include "PlaneGeometry/Real.h"
#include "PlaneGeometry/Geometry.h"

// Декларация функции p
int p(LongDouble x1, LongDouble y1, LongDouble x2, LongDouble y2, LongDouble x3, LongDouble y3);

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_infoLabel(new QLabel(this))
    , m_resultLabel(new QLabel(this))
    , m_drawingWidget(new DrawingWidget(this))
{
    auto* splitter = new QSplitter(this);
    splitter->setOrientation(Qt::Horizontal);

    auto* leftPanel = new QWidget(this);
    auto* leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(6, 6, 6, 6);

    m_infoLabel->setText(
        "ЛКМ по холсту: задайте точки A, B, затем T.\n"
        "Можно ввести координаты вручную.\n"
        );
    leftLayout->addWidget(m_infoLabel);

    auto* inputGroup = new QGroupBox("Координаты точек A, B, T", this);
    auto* gLayout = new QGridLayout(inputGroup);

    m_axEdit = new QLineEdit(inputGroup);
    m_ayEdit = new QLineEdit(inputGroup);
    m_bxEdit = new QLineEdit(inputGroup);
    m_byEdit = new QLineEdit(inputGroup);
    m_pxEdit = new QLineEdit(inputGroup);
    m_pyEdit = new QLineEdit(inputGroup);

    m_axEdit->setPlaceholderText("Ax");
    m_ayEdit->setPlaceholderText("Ay");
    m_bxEdit->setPlaceholderText("Bx");
    m_byEdit->setPlaceholderText("By");
    m_pxEdit->setPlaceholderText("Tx");
    m_pyEdit->setPlaceholderText("Ty");

    int row = 0;
    gLayout->addWidget(new QLabel("A:"), row, 0);
    gLayout->addWidget(m_axEdit, row, 1);
    gLayout->addWidget(m_ayEdit, row, 2);

    row++;
    gLayout->addWidget(new QLabel("B:"), row, 0);
    gLayout->addWidget(m_bxEdit, row, 1);
    gLayout->addWidget(m_byEdit, row, 2);

    row++;
    gLayout->addWidget(new QLabel("T:"), row, 0);
    gLayout->addWidget(m_pxEdit, row, 1);
    gLayout->addWidget(m_pyEdit, row, 2);

    auto* applyBtn = new QPushButton("Применить", inputGroup);
    row++;
    gLayout->addWidget(applyBtn, row, 0, 1, 3);

    leftLayout->addWidget(inputGroup);

    splitter->addWidget(m_drawingWidget);
    splitter->addWidget(leftPanel);
    splitter->setStretchFactor(1, 1);

    setCentralWidget(splitter);

    auto* toolbar = addToolBar("Инструменты");
    auto* resetAction = toolbar->addAction("Сброс");
    connect(resetAction, &QAction::triggered, m_drawingWidget, &DrawingWidget::reset);

    statusBar()->showMessage("Готово");

    connect(m_drawingWidget, &DrawingWidget::classificationChanged,
            this, &MainWindow::onClassificationChanged);

    connect(applyBtn, &QPushButton::clicked, this, &MainWindow::on_pushButton_clicked);

    setWindowTitle("Point vs Segment — Новый UI");
}

PlaneGeometry::Point2D MainWindow::parsePoint(const QString& xStr,
                                              const QString& yStr,
                                              bool& ok) const
{
    ok = true;
    PlaneGeometry::Point2D p{0,0};

    try {
        std::string xs = xStr.trimmed().toStdString();
        std::string ys = yStr.trimmed().toStdString();

        if (!xs.empty())
            p.x = static_cast<PlaneGeometry::Real>(std::stold(xs));
        else
            ok = false;

        if (!ys.empty())
            p.y = static_cast<PlaneGeometry::Real>(std::stold(ys));
        else
            ok = false;
    } catch (...) {
        ok = false;
    }

    return p;
}

void MainWindow::applyInputPoints()
{
    bool okA = false, okB = false, okP = false;
    auto A = parsePoint(m_axEdit->text(), m_ayEdit->text(), okA);
    auto B = parsePoint(m_bxEdit->text(), m_byEdit->text(), okB);
    auto P = parsePoint(m_pxEdit->text(), m_pyEdit->text(), okP);

    if (!okA || !okB || !okP) {
        QMessageBox::warning(this, tr("Ошибка ввода"),
                             tr("Не удалось корректно разобрать координаты.Проверьте формат чисел (используйте точку как разделитель)."));
        return;
    }

    m_drawingWidget->setPointsFromInput(A, B, P);
}

void MainWindow::onClassificationChanged(int orientation, bool hasSegment, bool pointOnSegment)
{
    if (!hasSegment) {
        statusBar()->showMessage(tr("Сначала задайте отрезок двумя точками A и B."));
        m_resultLabel->setText("—");
        return;
    }

    QString status;
    QString resText;

    if (!pointOnSegment && orientation == 0) {
        status = tr("Точка коллинеарна прямой AB, но лежит вне отрезка.");
        resText = "0";
    } else if (orientation > 0) {
        status = tr("Результат: 1 (точка слева от направленного отрезка AB)");
        resText = "1";
    } else if (orientation < 0) {
        status = tr("Результат: -1 (точка справа от направленного отрезка AB)");
        resText = "-1";
    } else {
        status = tr("Результат: 0 (точка лежит на отрезке)");
        resText = "0";
    }

    statusBar()->showMessage(status);
    m_resultLabel->setText(resText);
}

int p(LongDouble x1, LongDouble y1, LongDouble x2, LongDouble y2, LongDouble x3, LongDouble y3) {
    LongDouble a1 = x3 - x1;
    LongDouble b1 = y3 - y1;
    LongDouble a2 = x2 - x1;
    LongDouble b2 = y2 - y1;
    LongDouble v = a1 * b2 - a2 * b1;
    if (v > LongDouble(0.0)) return 1;
    if (v < LongDouble(0.0)) return -1;
    return 0;
}

void MainWindow::on_pushButton_clicked()
{
    bool ok1, ok2, ok3, ok4, ok5, ok6;
    LongDouble x1, x2, x3, y1, y2, y3;

    x1 = LongDouble(m_axEdit->text().toStdString(), &ok1);
    y1 = LongDouble(m_ayEdit->text().toStdString(), &ok2);
    x2 = LongDouble(m_bxEdit->text().toStdString(), &ok3);
    y2 = LongDouble(m_byEdit->text().toStdString(), &ok4);
    x3 = LongDouble(m_pxEdit->text().toStdString(), &ok5);
    y3 = LongDouble(m_pyEdit->text().toStdString(), &ok6);

    if (!ok1 || !ok2 || !ok3 || !ok4 || !ok5 || !ok6) {
        QMessageBox::warning(this, "Ошибка", "Введите корректные значения координат");
        return;
    }

    // Вычисляем результат
    int result = p(x1, y1, x2, y2, x3, y3);
    m_resultLabel->setText(QString("%1").arg(result));

    // Также устанавливаем точки в DrawingWidget для отображения графики
    // Создаем точки из LongDouble

    // Способ 1: Если LongDouble имеет оператор преобразования в double или метод toDouble()
    // Способ 2: Используем существующий метод parsePoint для преобразования
    PlaneGeometry::Point2D A, B, P;

    // Используем parsePoint для преобразования строк в Point2D
    bool okA, okB, okP;
    A = parsePoint(m_axEdit->text(), m_ayEdit->text(), okA);
    B = parsePoint(m_bxEdit->text(), m_byEdit->text(), okB);
    P = parsePoint(m_pxEdit->text(), m_pyEdit->text(), okP);

    // Проверяем успешность преобразования
    if (!okA || !okB || !okP) {
        QMessageBox::warning(this, "Ошибка", "Ошибка преобразования координат");
        return;
    }

    // Устанавливаем точки в виджет для отображения
    m_drawingWidget->setPointsFromInput(A, B, P);

    // Обновляем статус-бар вручную
    QString status;
    if (result == 1) {
        status = tr("Результат: 1 (точка слева от направленного отрезка AB)");
    } else if (result == -1) {
        status = tr("Результат: -1 (точка справа от направленного отрезка AB)");
    } else {
        // result == 0
        // Определяем, лежит ли точка на отрезке или только на прямой
        // Проверяем, находится ли точка в пределах bounding box отрезка
        // Используем значения LongDouble для сравнения
        LongDouble minX = (x1 < x2) ? x1 : x2;
        LongDouble maxX = (x1 > x2) ? x1 : x2;
        LongDouble minY = (y1 < y2) ? y1 : y2;
        LongDouble maxY = (y1 > y2) ? y1 : y2;

        // Используем сравнение LongDouble напрямую
        if (x3 >= minX && x3 <= maxX && y3 >= minY && y3 <= maxY) {
            status = tr("Результат: 0 (точка лежит на отрезке)");
        } else {
            status = tr("Точка коллинеарна прямой AB, но лежит вне отрезка.");
        }
    }

    statusBar()->showMessage(status);
}
