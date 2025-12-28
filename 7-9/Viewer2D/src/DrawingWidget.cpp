#include "DrawingWidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QMouseEvent>
#include <QStyleOption>

using PlaneGeometry::Point;
using PlaneGeometry::Polygon;


static QPainterPath pathFromPoly(const PlaneGeometry::Polygon& poly, const CanvasWidget* w) {
    QPainterPath path;
    if (poly.empty()) return path;
    path.moveTo(w->toScreen(poly[0]));
    for (size_t i=1;i<poly.size();++i) path.lineTo(w->toScreen(poly[i]));
    path.closeSubpath();
    return path;
}


CanvasWidget::CanvasWidget(QWidget* parent) : QWidget(parent) {
    setMouseTracking(true);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setAutoFillBackground(true);
}

void CanvasWidget::finalizeFirst() {
    if (!m_ptsA.empty()) {
        m_hullA = PlaneGeometry::convexHull(m_ptsA);
        m_phase = Phase::EditingSecond;
        recomputeResult();
        update();
    }
}

void CanvasWidget::finalizeSecond() {
    if (!m_ptsB.empty()) {
        m_hullB = PlaneGeometry::convexHull(m_ptsB);
        m_phase = Phase::Ready;
        recomputeResult();
        update();
    }
}

void CanvasWidget::clearAll() {
    m_ptsA.clear(); m_ptsB.clear();
    m_hullA.clear(); m_hullB.clear();
    m_result.clear();
    m_intersection.clear();

    m_phase = Phase::EditingFirst;

    m_dragIndex = -1;
    m_dragging = false;
    m_pressedOnPoint = false;
    m_moved = false;
    m_suppressClick = false;

    update();
}

QPointF CanvasWidget::toScreen(const Point& p) const {
    const double xmin=-10, xmax=10, ymin=-10, ymax=10;
    double sx = (p.x - xmin)/(xmax-xmin)*width();
    double sy = height() - (p.y - ymin)/(ymax-ymin)*height();
    return {sx, sy};
}
Point CanvasWidget::fromScreen(const QPointF& q) const {
    const double xmin=-10, xmax=10, ymin=-10, ymax=10;
    double x = xmin + q.x()/width()*(xmax-xmin);
    double y = ymin + (height()-q.y())/height()*(ymax-ymin);
    return {x,y};
}

std::optional<int> CanvasWidget::hitPointIndex(const std::vector<Point>& pts,
                                               const QPoint& pos, double tol) const {
    for (int i=0;i<(int)pts.size();++i) {
        QPointF s = toScreen(pts[i]);
        if (QLineF(s, pos).length() <= tol) return i;
    }
    return std::nullopt;
}
std::vector<Point>& CanvasWidget::currentPts() {
    return (m_phase==Phase::EditingSecond) ? m_ptsB : m_ptsA;
}

bool CanvasWidget::nearExistingPoint(const std::vector<Point>& pts,
                                     const Point& p, double tol) const {
    for (const auto& q : pts) {
        double dx = q.x - p.x, dy = q.y - p.y;
        if (dx*dx + dy*dy <= tol*tol) return true;
    }
    return false;
}

void CanvasWidget::recomputeHulls() {
    m_hullA = m_ptsA.empty() ? Polygon{} : PlaneGeometry::convexHull(m_ptsA);
    m_hullB = m_ptsB.empty() ? Polygon{} : PlaneGeometry::convexHull(m_ptsB);
}

void CanvasWidget::recomputeResult() {
    recomputeHulls();
    m_result.clear();
    m_intersection.clear();

    if (m_hullA.empty() && m_hullB.empty()) return;

    switch (m_op) {
    case Op::Intersect: {
        Polygon I = PlaneGeometry::intersectConvex(m_hullA, m_hullB);
        if (!I.empty()) m_result.push_back(std::move(I));
    } break;

    case Op::Difference: {            //  A\B
        const Polygon& Left  = m_diffBA ? m_hullB : m_hullA;
        const Polygon& Right = m_diffBA ? m_hullA : m_hullB;
        Polygon D = PlaneGeometry::differenceConvex(Left, Right);
        if (!D.empty()) m_result.push_back(std::move(D));
        m_intersection = PlaneGeometry::intersectConvex(Left, Right);
    } break;

    case Op::Union: {
        auto parts = PlaneGeometry::unionConvexDecomposed(m_hullA, m_hullB);
        for (auto& p : parts) if (!p.empty()) m_result.push_back(std::move(p));
    } break;
    }
}

void CanvasWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.fillRect(rect(), palette().window());
    p.setRenderHint(QPainter::Antialiasing, true);

    auto drawOutline = [&](const Polygon& poly, QColor edge, Qt::PenStyle style){
        if (poly.empty()) return;
        QPen pen(edge, 2); pen.setStyle(style);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        QPainterPath ph = pathFromPoly(poly, this);
        p.drawPath(ph);
    };

    QPainterPath pathA = pathFromPoly(m_hullA, this);
    QPainterPath pathB = pathFromPoly(m_hullB, this);

    if (m_op == Op::Intersect) {
        QPainterPath I = pathA.intersected(pathB);
        if (!I.isEmpty()) {
            p.setPen(QPen(QColor(0,180,80), 3));
            p.setBrush(QColor(0,180,80,150));
            p.drawPath(I);
        }
    }
    else if (m_op == Op::Union) {
        QPainterPath U = pathA.united(pathB);
        if (!U.isEmpty()) {
            p.setPen(QPen(QColor(0,160,220), 3));
            p.setBrush(QColor(0,160,220,130));
            p.drawPath(U);
        }
    }
    else if (m_op == Op::Difference) {
        if (!pathA.isEmpty()) {
            p.setPen(QPen(QColor(20,120,255), 2));      // синий контур A
            p.setBrush(QColor(20,120,255,90));          // синяя полупрозрачная заливка A
            p.drawPath(pathA);
        }
        if (!pathB.isEmpty()) {
            p.setPen(QPen(QColor(255,120,20), 2));      // оранжевый контур B
            p.setBrush(QColor(255,120,20,90));          // оранжевая полупрозрачная заливка B
            p.drawPath(pathB);
        }

        QPainterPath I = pathA.intersected(pathB);
        if (!I.isEmpty()) {
            p.setPen(Qt::NoPen);
            p.setBrush(Qt::black);
            p.drawPath(I);
        }
    }

    drawOutline(m_hullA, QColor(20,120,255), Qt::DashLine);
    drawOutline(m_hullB, QColor(255,120,20), Qt::DashLine);


    auto drawPoints = [&](const std::vector<PlaneGeometry::Point>& pts, QColor c) {
        p.setPen(Qt::NoPen); p.setBrush(c);
        for (const auto& v : pts) {
            QPointF s = toScreen(v);
            p.drawEllipse(QRectF(s.x()-3, s.y()-3, 6, 6));
        }
    };
    drawPoints(m_ptsA, QColor(20,120,255));
    drawPoints(m_ptsB, QColor(255,120,20));
}


void CanvasWidget::mousePressEvent(QMouseEvent* e) {
    if (e->button() != Qt::LeftButton) return;

    m_pressPos = e->pos();
    m_moved = false;

    auto& pts = currentPts();
    if (auto idx = hitPointIndex(pts, e->pos()); idx.has_value()) {
        m_dragIndex = *idx;
        m_dragging = true;
        m_pressedOnPoint = true;
    } else {
        m_dragIndex = -1;
        m_dragging = false;
        m_pressedOnPoint = false;
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent* e) {
    if ((e->pos() - m_pressPos).manhattanLength() > 3) m_moved = true;

    if (m_dragging && m_dragIndex >= 0) {
        auto& pts = currentPts();
        if (m_dragIndex < (int)pts.size()) {
            pts[m_dragIndex] = fromScreen(e->position());
            recomputeResult();
            update();
        }
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent* e) {
    if (e->button() != Qt::LeftButton) return;

    // Если был drag существующей точки — ничего не добавляем
    if (m_dragging) {
        m_dragging = false;
        m_dragIndex = -1;
        m_pressedOnPoint = false;
        m_moved = false;
        return;
    }

    // если только что был double click — подавляем добавление
    if (m_suppressClick) {
        m_suppressClick = false;
    } else if (!m_pressedOnPoint && !m_moved) {
        // клик по пустому месту — добавляем одну точку
        auto& pts = currentPts();
        Point w = fromScreen(e->position());
        if (!nearExistingPoint(pts, w, 0.15)) {
            pts.push_back(w);
            recomputeResult();
            update();
        }
    }

    m_dragIndex = -1;
    m_pressedOnPoint = false;
    m_moved = false;
}

void CanvasWidget::mouseDoubleClickEvent(QMouseEvent*) {
    // подавляем последующий release
    m_suppressClick = true;

    if (m_phase == Phase::EditingFirst) finalizeFirst();
    else if (m_phase == Phase::EditingSecond) finalizeSecond();
}
