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
    QVector<Point> polygonPoints;     // исходные точки полигона
    QVector<Point> hull;              // вершины выпуклой оболочки
    QVector<Point> extraPoints;       // новые точки после построения оболочки
    bool hullBuilt;
    double delta;
    int draggedIndex;
    bool draggingPolygonPoint;

    void rebuildDelta();
    void rebuildHull();
};
