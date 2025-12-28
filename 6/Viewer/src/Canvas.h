#pragma once
#include <QWidget>
#include <QVector>
#include "core/Geometry.h"

class DrawingWidget : public QWidget {
    Q_OBJECT
public:
    explicit DrawingWidget(QWidget *parent = nullptr);

    void rebuildTriangulation();

public slots:
    void setAutoUpdate(bool enabled);
    void clearAll();
    void calculateTriangulation();

signals:
    void pointsCountChanged(int count);
    void trianglesCountChanged(int count);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    QVector<Point> points;
    QVector<Triangle> triangles;
    int draggingIndex;
    bool autoUpdate;

    void updateCounters();
};
