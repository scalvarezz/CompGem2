#include "CanvasWidget.h"

#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QPen>
#include <QStyleOption>

using PlaneGeometry::Point;
using PlaneGeometry::Polygon;

CanvasWidget::CanvasWidget(QWidget* parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setAutoFillBackground(true);
}

void CanvasWidget::setOp(Op op) {
    m_op = op;
    update();
}

void CanvasWidget::finalizeFirst() {
    if (m_polyA.size() >= 3) {
        m_closedA = true;
        m_phase   = Phase::EditingSecond;
        update();
    }
}

void CanvasWidget::finalizeSecond() {
    if (m_polyB.size() >= 3) {
        m_closedB = true;
        m_phase   = Phase::Ready;
        update();
    }
}

void CanvasWidget::clearAll() {
    m_polyA.clear();
    m_polyB.clear();
    m_closedA   = false;
    m_closedB   = false;
    m_dragging  = false;
    m_dragInA   = true;
    m_dragIndex = -1;
    m_phase     = Phase::EditingFirst;
    update();
}

void CanvasWidget::addPointForCurrent(const QPointF& pos) {
    Point p{pos.x(), pos.y()};
    if (m_phase == Phase::EditingFirst) {
        m_polyA.push_back(p);
    } else if (m_phase == Phase::EditingSecond) {
        m_polyB.push_back(p);
    }
}

bool CanvasWidget::pickVertex(const QPointF& pos) {
    auto tryPick = [&](Polygon& poly, bool inA) -> bool {
        for (int i = 0; i < (int)poly.size(); ++i) {
            QPointF v(poly[i].x, poly[i].y);
            if (QLineF(v, pos).length() <= m_hitRadiusPx) {
                m_dragging  = true;
                m_dragInA   = inA;
                m_dragIndex = i;
                return true;
            }
        }
        return false;
    };

    if (tryPick(m_polyA, true))  return true;
    if (tryPick(m_polyB, false)) return true;
    return false;
}

QPainterPath CanvasWidget::pathFromPoly(const Polygon& poly, bool closed) const {
    QPainterPath path;
    if (poly.empty()) return path;

    path.moveTo(poly[0].x, poly[0].y);
    for (std::size_t i = 1; i < poly.size(); ++i)
        path.lineTo(poly[i].x, poly[i].y);

    if (closed)
        path.closeSubpath();

    // Чтобы самопересечения и дырки обрабатывались адекватно
    path.setFillRule(Qt::WindingFill);
    return path;
}

void CanvasWidget::paintEvent(QPaintEvent* /*event*/) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    // Полное очищение фона — без этого бывают "хвосты"
    p.fillRect(rect(), Qt::black);

    // Рисуем стандартный фон из палитры, если хочется как в теме
    QStyleOption opt;
    opt.initFrom(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);

    auto drawPoly = [&](const Polygon& poly, bool closed,
                        const QColor& edgeColor, const QColor& vertexColor) {
        if (poly.empty()) return;
        QPen pen(edgeColor, 2);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);

        QPainterPath path = pathFromPoly(poly, closed);
        p.drawPath(path);

        p.setBrush(vertexColor);
        p.setPen(Qt::NoPen);
        const double r = 4.0;
        for (const auto& pt : poly)
            p.drawEllipse(QPointF(pt.x, pt.y), r, r);
    };

    // A — оранжевый, B — голубой
    drawPoly(m_polyA, m_closedA, QColor(220, 120, 0), QColor(160, 60, 0));
    drawPoly(m_polyB, m_closedB, QColor(0, 160, 255), QColor(0, 0, 160));

    // Булевы операции только если оба полигона замкнуты
    if (m_closedA && m_closedB) {
        QPainterPath pathA = pathFromPoly(m_polyA, true);
        QPainterPath pathB = pathFromPoly(m_polyB, true);

        if (m_op == Op::Intersect) {
            QPainterPath I = pathA.intersected(pathB);
            if (!I.isEmpty()) {
                p.setPen(QPen(QColor(0, 180, 80), 3));
                p.setBrush(QColor(0, 180, 80, 150));
                p.drawPath(I);
            }
        } else if (m_op == Op::Union) {
            QPainterPath U = pathA.united(pathB);
            if (!U.isEmpty()) {
                p.setPen(QPen(QColor(0, 160, 220), 3));
                p.setBrush(QColor(0, 160, 220, 130));
                p.drawPath(U);
            }
        } else if (m_op == Op::Difference) {
            QPainterPath D = pathA.subtracted(pathB);
            if (!D.isEmpty()) {
                p.setPen(QPen(QColor(200, 40, 40), 3));
                p.setBrush(QColor(200, 40, 40, 130));
                p.drawPath(D);
            }
        }
    }
}

void CanvasWidget::mousePressEvent(QMouseEvent* event) {
    const QPointF pos = event->position();

    if (event->button() == Qt::LeftButton) {
        // Сначала пробуем схватить вершину
        if (!pickVertex(pos)) {
            // Если не попали в вершину — добавляем новую
            addPointForCurrent(pos);
        }
        update();
    }

    QWidget::mousePressEvent(event);
}

void CanvasWidget::mouseMoveEvent(QMouseEvent* event) {
    if (m_dragging && m_dragIndex >= 0) {
        QPointF pos = event->position();
        Point p{pos.x(), pos.y()};

        if (m_dragInA) {
            if (m_dragIndex >= 0 && m_dragIndex < (int)m_polyA.size())
                m_polyA[m_dragIndex] = p;
        } else {
            if (m_dragIndex >= 0 && m_dragIndex < (int)m_polyB.size())
                m_polyB[m_dragIndex] = p;
        }
        update();
    }

    QWidget::mouseMoveEvent(event);
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_dragging  = false;
        m_dragIndex = -1;
    }
    QWidget::mouseReleaseEvent(event);
}
