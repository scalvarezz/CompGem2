#include "MainWindow.h"
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    resize(800,600);
    polygonBuilt = false;
    delta = 5.0;
    draggedIndex = -1;

    auto btn = new QPushButton("Build Polygon", this);
    btn->move(10,10);
    connect(btn,&QPushButton::clicked,[this](){
        if(currentPolygon.size() >= 3){
            polygons.clear();
            polygons.append(currentPolygon); // внешний контур
            polygonBuilt = true;
            rebuildDelta();
            update();
        }
    });
}

void MainWindow::rebuildDelta(){
    if(polygons.isEmpty()) return;
    std::vector<Point> all;
    for(const auto &poly : polygons)
        all.insert(all.end(), poly.begin(), poly.end());
    delta = Geometry::minDistance(all)/10.0;
}

void MainWindow::paintEvent(QPaintEvent *){
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // рисуем текущий полигон до построения
    if(!polygonBuilt){
        painter.setPen(Qt::blue);
        for(int i=0;i<currentPolygon.size();++i){
            QPointF a(currentPolygon[i].x, currentPolygon[i].y);
            if(i>0){
                QPointF b(currentPolygon[i-1].x, currentPolygon[i-1].y);
                painter.drawLine(a,b);
            }
            painter.drawEllipse(a,5,5);
        }
        return;
    }

    // рисуем зафиксированный полигон
    painter.setPen(Qt::black);
    for(const auto &poly : polygons){
        if(poly.size()<2) continue;
        for(int i=0;i<poly.size();++i){
            QPointF a(poly[i].x, poly[i].y);
            QPointF b(poly[(i+1)%poly.size()].x, poly[(i+1)%poly.size()].y);
            painter.drawLine(a,b);
        }
    }

    // рисуем свободные точки
    for(const auto &p : freePoints){
        QColor c = Qt::red;
        if(polygonBuilt){
            std::vector<std::vector<Point>> stdPolygons;
            for(const auto &poly : polygons)
                stdPolygons.push_back(std::vector<Point>(poly.begin(), poly.end()));

            PointPosition pos = Geometry::pointInPolygon(p, stdPolygons, delta);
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

    if(!polygonBuilt){
        if(event->button() == Qt::LeftButton){
            // добавление точки во вводимый полигон
            currentPolygon.append(Point(pos.x(), pos.y()));
            update();
        }
        return;
    }

    // проверка нажатия на свободные точки
    for(int i=0;i<freePoints.size();++i){
        double d2 = (freePoints[i].x - pos.x())*(freePoints[i].x - pos.x()) +
                    (freePoints[i].y - pos.y())*(freePoints[i].y - pos.y());
        if(d2 < 100.0){
            draggedIndex = i;
            return;
        }
    }

    // клик по пустому месту → добавление свободной точки
    if(event->button() == Qt::LeftButton){
        freePoints.append(Point(pos.x(), pos.y()));
        update();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event){
    if(draggedIndex==-1) return;
    QPointF pos = event->localPos();
    freePoints[draggedIndex] = Point(pos.x(), pos.y());
    update();
}

void MainWindow::mouseReleaseEvent(QMouseEvent *){
    draggedIndex = -1;
}
