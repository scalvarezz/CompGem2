#pragma once
#include <vector>

namespace Geometry
{
    struct Point
    {
        double x;
        double y;
    };

    // Возвращает точки выпуклой оболочки в порядке обхода
    std::vector<Point> convexHull(const std::vector<Point>& pts);
}
