#include "MainWindow.h"
#include <QPushButton>
#include <cmath>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    resize(800,600);

    hullBuilt = false;
    delta = 5.0;
    draggedIndex = -1;
    draggingPolygonPoint = false;

    auto btn = new QPushButton("Build Convex Hull", this);
    btn->move(10,10);
    connect(btn,&QPushButton::clicked,[this](){
        if(polygonPoints.size()>=3){
            hullBuilt = true;
            rebuildHull();
            rebuildDelta();
            update();
        }
    });
}

// Пересчитываем hull из polygonPoints
void MainWindow::rebuildHull(){
    std::vector<Point> pts(polygonPoints.begin(), polygonPoints.end());
    std::vector<Point> h = Geometry::convexHull(pts);
    hull.clear();
    for(const auto &p: h) hull.append(p);
}

// Пересчитываем delta для проверки близости к границе
void MainWindow::rebuildDelta(){
    std::vector<Point> h(hull.begin(), hull.end());
    delta = Geometry::minDistance(h)/10.0;
}

void MainWindow::paintEvent(QPaintEvent *){
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Рисуем линии оболочки
    painter.setPen(Qt::black);
    if(hullBuilt && hull.size()>=2){
        for(int i=0;i<hull.size();++i){
            QPointF a(hull[i].x,hull[i].y);
            QPointF b(hull[(i+1)%hull.size()].x,hull[(i+1)%hull.size()].y);
            painter.drawLine(a,b);
        }
    } else if(polygonPoints.size()>=2){
        for(int i=0;i<polygonPoints.size()-1;++i){
            painter.drawLine(polygonPoints[i].x,polygonPoints[i].y,
                             polygonPoints[i+1].x,polygonPoints[i+1].y);
        }
    }

    // Рисуем точки полигона (синие)
    painter.setBrush(Qt::blue);
    for(const auto &p: polygonPoints)
        painter.drawEllipse(QPointF(p.x,p.y),5,5);

    // Рисуем дополнительные точки с цветом по положению
    for(const auto &p: extraPoints){
        QColor c = Qt::red;
        if(hullBuilt){
            PointPosition pos = Geometry::pointInPolygon(p,std::vector<Point>(hull.begin(),hull.end()),delta);
            switch(pos){
            case PointPosition::Inside: c = Qt::green; break;
            case PointPosition::Outside: c = Qt::red; break;
            case PointPosition::NearBoundary: c = Qt::yellow; break;
            default: break;
            }
        }
        painter.setBrush(c);
        painter.drawEllipse(QPointF(p.x,p.y),5,5);
    }
}

void MainWindow::mousePressEvent(QMouseEvent *event){
    QPointF pos = event->localPos();
    draggedIndex = -1;
    draggingPolygonPoint = false;

    // Проверяем нажатие на точки полигона
    for(int i=0;i<polygonPoints.size();++i){
        double d2 = (polygonPoints[i].x - pos.x())*(polygonPoints[i].x - pos.x()) +
                    (polygonPoints[i].y - pos.y())*(polygonPoints[i].y - pos.y());
        if(d2 < 100.0){
            draggedIndex = i;
            draggingPolygonPoint = true;
            return;
        }
    }

    // Проверяем нажатие на дополнительные точки
    for(int i=0;i<extraPoints.size();++i){
        double d2 = (extraPoints[i].x - pos.x())*(extraPoints[i].x - pos.x()) +
                    (extraPoints[i].y - pos.y())*(extraPoints[i].y - pos.y());
        if(d2 < 100.0){
            draggedIndex = i;
            draggingPolygonPoint = false;
            return;
        }
    }

    // Если клик не на существующих точках
    if(event->button() == Qt::LeftButton){
        bool exists = false;
        for(const auto &p: polygonPoints)
            if((p.x - pos.x())*(p.x - pos.x()) + (p.y - pos.y())*(p.y - pos.y()) < 25.0) exists = true;
        for(const auto &p: extraPoints)
            if((p.x - pos.x())*(p.x - pos.x()) + (p.y - pos.y())*(p.y - pos.y()) < 25.0) exists = true;

        if(!exists){
            if(!hullBuilt)
                polygonPoints.append(Point(pos.x(),pos.y()));
            else
                extraPoints.append(Point(pos.x(),pos.y()));
            update();
        }
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event){
    if(draggedIndex == -1) return;

    QPointF pos = event->localPos();
    if(draggingPolygonPoint){
        polygonPoints[draggedIndex] = Point(pos.x(),pos.y());
        rebuildHull();
        rebuildDelta();
    } else {
        extraPoints[draggedIndex] = Point(pos.x(),pos.y());
    }
    update();
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event){
    Q_UNUSED(event);
    draggedIndex = -1;
}
