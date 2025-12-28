#include "PlaneGeometry/Geometry.h"
#include <algorithm>

namespace Geometry
{
static double cross(const Point& O, const Point& A, const Point& B)
{
    return (A.x - O.x)*(B.y - O.y) - (A.y - O.y)*(B.x - O.x);
}

std::vector<Point> convexHull(const std::vector<Point>& pts)
{
    if (pts.size() <= 2) return pts;

    std::vector<Point> P = pts;
    std::sort(P.begin(), P.end(), [](const Point& a, const Point& b){
        return (a.x < b.x) || (a.x == b.x && a.y < b.y);
    });

    std::vector<Point> H;

    // Нижняя оболочка
    for (auto& p : P) {
        while (H.size() >= 2 && cross(H[H.size()-2], H.back(), p) <= 0)
            H.pop_back();
        H.push_back(p);
    }

    // Верхняя оболочка
    size_t lower = H.size()+1;
    for (int i = (int)P.size()-1; i >=0; i--) {
        Point p = P[i];
        while (H.size() >= lower && cross(H[H.size()-2], H.back(), p) <= 0)
            H.pop_back();
        H.push_back(p);
    }

    H.pop_back();
    return H;
}
}
