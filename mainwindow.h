#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QTimer>
#include <QGraphicsEllipseItem>
#include "graph.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    int nodeNameToId(QString name);

private slots:
    void startDelivery();
    void updatePath();

private:
    QGraphicsView *view;
    QGraphicsScene *scene;
    QTimer *timer;
    CityMap city;
    std::vector<int> path;
    int step;
    QGraphicsEllipseItem *boy;
    QLineEdit *startInput;
    QLineEdit *endInput;
};
#endif