#include "core/Geometry.h"
#include <vector>
#include <cmath>
#include <algorithm>

struct Circle {
    Point center;
    double radius;
};

static double dist2(const Point& a, const Point& b) {
    return (a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y);
}

static Circle circumCircle(const Point& a, const Point& b, const Point& c) {
    double d = 2*(a.x*(b.y-c.y) + b.x*(c.y-a.y) + c.x*(a.y-b.y));
    double ux = ((a.x*a.x + a.y*a.y)*(b.y - c.y) +
                 (b.x*b.x + b.y*b.y)*(c.y - a.y) +
                 (c.x*c.x + c.y*c.y)*(a.y - b.y)) / d;
    double uy = ((a.x*a.x + a.y*a.y)*(c.x - b.x) +
                 (b.x*b.x + b.y*b.y)*(a.x - c.x) +
                 (c.x*c.x + c.y*c.y)*(b.x - a.x)) / d;
    Point center{ux, uy};
    double radius = std::sqrt(dist2(center, a));
    return {center, radius};
}

std::vector<Triangle> Geometry::delaunayTriangulation(const std::vector<Point>& points) {
    std::vector<Triangle> triangles;
    if (points.size() < 3) return triangles;

    double minX = points[0].x, maxX = points[0].x;
    double minY = points[0].y, maxY = points[0].y;
    for (auto &p : points) {
        minX = std::min(minX, p.x); maxX = std::max(maxX, p.x);
        minY = std::min(minY, p.y); maxY = std::max(maxY, p.y);
    }
    double dx = maxX - minX;
    double dy = maxY - minY;
    Point p1{minX - 10*dx, minY - 10*dy};
    Point p2{minX + 10*dx, minY - 10*dy};
    Point p3{minX, maxY + 10*dy};
    triangles.push_back({p1, p2, p3});

    for (auto &p : points) {
        std::vector<Triangle> badTriangles;
        for (auto &t : triangles) {
            Circle c = circumCircle(t.a, t.b, t.c);
            if (dist2(c.center, p) < c.radius*c.radius) {
                badTriangles.push_back(t);
            }
        }

        std::vector<std::pair<Point, Point>> polygon;
        for (auto &bt : badTriangles) {
            auto edges = std::vector<std::pair<Point, Point>>{
                {bt.a, bt.b}, {bt.b, bt.c}, {bt.c, bt.a}
            };
            for (auto &e : edges) {
                bool shared = false;
                for (auto &bt2 : badTriangles) {
                    if (&bt == &bt2) continue;
                    auto edges2 = std::vector<std::pair<Point, Point>>{
                        {bt2.a, bt2.b}, {bt2.b, bt2.c}, {bt2.c, bt2.a}
                    };
                    for (auto &e2 : edges2) {
                        if ((e.first.x == e2.first.x && e.first.y == e2.first.y &&
                             e.second.x == e2.second.x && e.second.y == e2.second.y) ||
                            (e.first.x == e2.second.x && e.first.y == e2.second.y &&
                             e.second.x == e2.first.x && e.second.y == e2.first.y)) {
                            shared = true; break;
                        }
                    }
                    if (shared) break;
                }
                if (!shared) polygon.push_back(e);
            }
        }

        triangles.erase(std::remove_if(triangles.begin(), triangles.end(),
                                       [&](Triangle &t) {
                                           return std::find(badTriangles.begin(), badTriangles.end(), t) != badTriangles.end();
                                       }), triangles.end());

        for (auto &edge : polygon) {
            triangles.push_back({edge.first, edge.second, p});
        }
    }

    triangles.erase(std::remove_if(triangles.begin(), triangles.end(),
                                   [&](Triangle &t) {
                                       return (t.a.x < minX || t.a.x > maxX || t.a.y < minY || t.a.y > maxY ||
                                               t.b.x < minX || t.b.x > maxX || t.b.y < minY || t.b.y > maxY ||
                                               t.c.x < minX || t.c.x > maxX || t.c.y < minY || t.c.y > maxY);
                                   }), triangles.end());

    return triangles;
}
