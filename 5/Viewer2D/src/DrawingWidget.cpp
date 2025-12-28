#include "DrawingWidget.h"
#include <QPainter>
#include <QMouseEvent>

DrawingWidget::DrawingWidget(QWidget* parent)
    : QWidget(parent)
{
    setMouseTracking(true);
}

void DrawingWidget::setOnlineMode(bool b) { m_online = b; }

void DrawingWidget::computeHull()
{
    m_hull = Geometry::convexHull(m_points);
    update();
}

int DrawingWidget::findPoint(const QPointF& pos)
{
    const double R = 5;
    for (int i = 0; i < (int)m_points.size(); i++) {
        double dx = pos.x() - m_points[i].x;
        double dy = pos.y() - m_points[i].y;
        if (dx*dx + dy*dy < R*R) return i;
    }
    return -1;
}

void DrawingWidget::recomputeIfNeeded()
{
    if (m_online) computeHull();
}

void DrawingWidget::mousePressEvent(QMouseEvent* e)
{
    if (e->button() != Qt::LeftButton) return;

    int idx = findPoint(e->pos());
    if (idx >= 0) m_drag = idx;
    else {
        Geometry::Point p{static_cast<double>(e->pos().x()),
                          static_cast<double>(e->pos().y())};
        m_points.push_back(p);
        recomputeIfNeeded();
    }
    update();
}

void DrawingWidget::mouseMoveEvent(QMouseEvent* e)
{
    if (m_drag >= 0) {
        m_points[m_drag].x = e->pos().x();
        m_points[m_drag].y = e->pos().y();
        recomputeIfNeeded();
        update();
    }
}

void DrawingWidget::mouseReleaseEvent(QMouseEvent*) { m_drag = -1; }

void DrawingWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), Qt::white);

    // рисуем оболочку
    p.setPen(QPen(Qt::blue,2));
    for (size_t i=0;i+1<m_hull.size();i++)
        p.drawLine(QPointF(m_hull[i].x,m_hull[i].y), QPointF(m_hull[i+1].x,m_hull[i+1].y));
    if (m_hull.size() > 2)
        p.drawLine(QPointF(m_hull.back().x,m_hull.back().y), QPointF(m_hull.front().x,m_hull.front().y));

    // рисуем точки
    p.setPen(Qt::red);
    p.setBrush(Qt::black);
    for (auto& pt : m_points)
        p.drawEllipse(QPointF(pt.x, pt.y), 4, 4);
}
