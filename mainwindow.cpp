#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    QWidget *base = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(base);
    view = new QGraphicsView();
    scene = new QGraphicsScene(0, 0, 900, 600);
    view->setScene(scene);

    startInput = new QLineEdit("A");
    endInput = new QLineEdit("Z");
    QPushButton *btn = new QPushButton("Start Delivery");

    layout->addWidget(view);
    layout->addWidget(new QLabel("Start Node:")); layout->addWidget(startInput);
    layout->addWidget(new QLabel("End Node:")); layout->addWidget(endInput);
    layout->addWidget(btn);
    setCentralWidget(base);

    // Draw Map: Nodes, Names, and Weights
    for(int i=0; i<50; i++) {
        scene->addEllipse(city.coords[i].x()-5, city.coords[i].y()-5, 10, 10, QPen(Qt::black), QBrush(Qt::lightGray));
        scene->addText(city.nodeNames[i])->setPos(city.coords[i].x()+5, city.coords[i].y()-15);
        for(auto& e : city.adj[i]) {
            scene->addLine(QLineF(city.coords[i], city.coords[e.to]), QPen(Qt::gray));
            QPointF mid = (city.coords[i] + city.coords[e.to]) / 2;
            scene->addText(QString::number((int)e.weight))->setPos(mid);
        }
    }
    boy = scene->addEllipse(0,0,12,12, QPen(Qt::black), QBrush(Qt::red));
    boy->setVisible(false);
    connect(btn, &QPushButton::clicked, this, &MainWindow::startDelivery);
}

int MainWindow::nodeNameToId(QString name) {
    for(int i=0; i<50; i++) if(city.nodeNames[i] == name) return i;
    return 0;
}

void MainWindow::startDelivery() {
    path = city.dijkstra(nodeNameToId(startInput->text()), nodeNameToId(endInput->text()));
    step = 0;
    boy->setVisible(true);
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updatePath);
    timer->start(1000);
}

void MainWindow::updatePath() {
    if(step < (int)path.size()) {
        boy->setPos(city.coords[path[step]].x()-6, city.coords[path[step]].y()-6);
        step++;
    } else { timer->stop(); }
}