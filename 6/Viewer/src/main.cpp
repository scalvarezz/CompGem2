#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QGroupBox>
#include <QFrame>
#include "Canvas.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Триангуляция Делоне");
    window.setMinimumSize(1200, 800);

    //центральный виджет
    QWidget *centralWidget = new QWidget(&window);
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(10);

    QFrame *drawingFrame = new QFrame();
    drawingFrame->setFrameStyle(QFrame::Box | QFrame::Raised);
    drawingFrame->setStyleSheet("background-color: #f0f8ff;");

    QVBoxLayout *drawingLayout = new QVBoxLayout(drawingFrame);
    drawingLayout->setContentsMargins(5, 5, 5, 5);

    DrawingWidget *drawing = new DrawingWidget();
    drawing->setMinimumSize(800, 600);
    drawingLayout->addWidget(drawing);

    QFrame *controlFrame = new QFrame();
    controlFrame->setFrameStyle(QFrame::Box | QFrame::Raised);
    controlFrame->setMaximumWidth(300);
    controlFrame->setMinimumWidth(250);

    QVBoxLayout *controlLayout = new QVBoxLayout(controlFrame);
    controlLayout->setSpacing(15);

    QGroupBox *controlGroup = new QGroupBox("Управление");
    QVBoxLayout *groupLayout = new QVBoxLayout();

    QPushButton *clearButton = new QPushButton("Очистить все");
    clearButton->setStyleSheet("QPushButton { padding: 8px; font-weight: bold; }");

    QPushButton *calcButton = new QPushButton("Рассчитать триангуляцию");
    calcButton->setStyleSheet("QPushButton { padding: 8px; font-weight: bold; background-color: #4CAF50; color: white; }");

    QCheckBox *autoCheck = new QCheckBox("Автообновление");
    autoCheck->setStyleSheet("QCheckBox { font-weight: bold; }");

    groupLayout->addWidget(clearButton);
    groupLayout->addWidget(calcButton);
    groupLayout->addWidget(autoCheck);
    groupLayout->addStretch();

    controlGroup->setLayout(groupLayout);

    controlLayout->addWidget(controlGroup);
    controlLayout->addStretch();

    mainLayout->addWidget(drawingFrame, 4);
    mainLayout->addWidget(controlFrame, 1);

    window.setCentralWidget(centralWidget);

    QObject::connect(clearButton, &QPushButton::clicked,
                     drawing, &DrawingWidget::clearAll);

    QObject::connect(calcButton, &QPushButton::clicked,
                     drawing, &DrawingWidget::calculateTriangulation);

    QObject::connect(autoCheck, &QCheckBox::toggled,
                     drawing, &DrawingWidget::setAutoUpdate);

    window.show();

    return app.exec();
}
