#include "PlaneGeometry/Geometry.h"
#include <algorithm>
#include <cmath>

namespace PlaneGeometry {

namespace {
    constexpr Real EPS = static_cast<Real>(1e-18L);
}

int pointSegmentOrientation(const Point2D& a, const Point2D& b, const Point2D& t)
{
    const Real abx = b.x - a.x;
    const Real aby = b.y - a.y;
    const Real atx = t.x - a.x;
    const Real aty = t.y - a.y;

    const Real cross = abx * aty - aby * atx;

    if (cross > EPS)
        return 1;   // слева
    if (cross < -EPS)
        return -1;  // справа

    // Коллинеарный случай
    return 0;
}

bool isPointOnSegment(const Point2D& a, const Point2D& b, const Point2D& t)
{
    const Real minX = std::min(a.x, b.x) - EPS;
    const Real maxX = std::max(a.x, b.x) + EPS;
    const Real minY = std::min(a.y, b.y) - EPS;
    const Real maxY = std::max(a.y, b.y) + EPS;

    if (t.x < minX || t.x > maxX || t.y < minY || t.y > maxY)
        return false;

    return pointSegmentOrientation(a, b, t) == 0;
}

}
