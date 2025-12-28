#include "Canvas.h"
#include <QPainter>
#include <QMouseEvent>
#include <QFont>
#include <cmath>

DrawingWidget::DrawingWidget(QWidget *parent)
    : QWidget(parent),
    draggingIndex(-1),
    autoUpdate(false) {
    setMouseTracking(true);
}

void DrawingWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);


    painter.setPen(QPen(QColor(255, 255, 255), 2));
    for (const auto &t : triangles) {
        painter.drawLine(QPointF(t.a.x, t.a.y), QPointF(t.b.x, t.b.y));
        painter.drawLine(QPointF(t.b.x, t.b.y), QPointF(t.c.x, t.c.y));
        painter.drawLine(QPointF(t.c.x, t.c.y), QPointF(t.a.x, t.a.y));
    }


    for (int i = 0; i < points.size(); ++i) {
        const auto &p = points[i];

        if (i == draggingIndex) {
            painter.setBrush(QColor(76, 175, 80));
            painter.setPen(QPen(QColor(56, 142, 60), 2));
        } else {
            painter.setBrush(QColor(52, 152, 219));
            painter.setPen(QPen(QColor(41, 128, 185), 2));
        }

        painter.drawEllipse(QPointF(p.x, p.y), 7, 7);
    }
}

void DrawingWidget::mousePressEvent(QMouseEvent* event) {
    QPointF pos = event->position();
    draggingIndex = -1;

    for (int i = 0; i < points.size(); ++i) {
        if (std::hypot(points[i].x - pos.x(), points[i].y - pos.y()) < 10) {
            draggingIndex = i;
            break;
        }
    }

    if (draggingIndex == -1) {
        points.append({pos.x(), pos.y()});
        updateCounters();
        if (autoUpdate) rebuildTriangulation();
        update();
    }
}

void DrawingWidget::mouseMoveEvent(QMouseEvent* event) {
    if (draggingIndex != -1) {
        QPointF pos = event->position();
        points[draggingIndex] = {pos.x(), pos.y()};
        if (autoUpdate) rebuildTriangulation();
        update();
    }
}

void DrawingWidget::mouseReleaseEvent(QMouseEvent*) {
    if (draggingIndex != -1) {
        if (autoUpdate) {
            rebuildTriangulation();
        }
        updateCounters();
    }
    draggingIndex = -1;
}

void DrawingWidget::rebuildTriangulation() {
    if (points.size() < 3) {
        triangles.clear();
        updateCounters();
        update();
        return;
    }

    std::vector<Point> stdPoints;
    stdPoints.reserve(points.size());
    for (const auto &p : points) {
        stdPoints.push_back(p);
    }

    std::vector<Triangle> temp = Geometry::delaunayTriangulation(stdPoints);

    triangles.clear();
    triangles.reserve(temp.size());
    for (const auto &t : temp) {
        triangles.append(t);
    }

    updateCounters();
    update();
}


void DrawingWidget::setAutoUpdate(bool enabled) {
    autoUpdate = enabled;
    update();
}

void DrawingWidget::clearAll() {
    points.clear();
    triangles.clear();
    draggingIndex = -1;
    updateCounters();
    update();
}

void DrawingWidget::calculateTriangulation() {
    rebuildTriangulation();
}

void DrawingWidget::updateCounters() {
    emit pointsCountChanged(points.size());
    emit trianglesCountChanged(triangles.size());
}
