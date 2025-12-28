#pragma once
#include <QMainWindow>
#include <QVector>
#include <QMouseEvent>
#include <QPainter>
#include "PlaneGeometry/Geometry.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent=nullptr);

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    QVector<Point> currentPolygon;         // ввод внешнего полигона
    QVector<QVector<Point>> polygons;      // зафиксированный полигон
    QVector<Point> freePoints;             // свободные точки
    bool polygonBuilt;                     // построен ли полигон
    double delta;                          // для проверки границы
    int draggedIndex;                      // индекс перетаскиваемой свободной точки

    void rebuildDelta();
};
