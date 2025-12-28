#pragma once
#include <QWidget>
#include <vector>
#include "PlaneGeometry/Geometry.h"

class DrawingWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DrawingWidget(QWidget* parent = nullptr);

    void computeHull();
    void setOnlineMode(bool);

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;

private:
    std::vector<Geometry::Point> m_points;
    std::vector<Geometry::Point> m_hull;

    bool m_online = true;
    int m_drag = -1;

    int findPoint(const QPointF& pos);
    void recomputeIfNeeded();
};
