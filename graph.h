#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <queue>
#include <map>
#include <QPointF>
#include <QString>
#include <algorithm>

struct Edge { int to; double weight; };

class CityMap {
public:
    std::map<int, std::vector<Edge>> adj;
    std::map<int, QPointF> coords;
    std::map<int, QString> nodeNames;

    CityMap() {
        for(int i = 0; i < 50; ++i) {
            coords[i] = QPointF((i % 10) * 80 + 40, (i / 10) * 80 + 40);
            if(i < 26) nodeNames[i] = QChar('A' + i);
            else nodeNames[i] = QString(QChar('A' + (i - 26))) + "'";
        }
        for(int i = 0; i < 50; ++i) {
            if((i+1) % 10 != 0) addEdge(i, i+1, (rand() % 20) + 1);
            if(i + 10 < 50) addEdge(i, i+10, (rand() % 20) + 1);
        }
    }

    void addEdge(int u, int v, double w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    std::vector<int> dijkstra(int start, int end) {
        std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<>> pq;
        std::map<int, double> dist;
        std::map<int, int> parent;
        for(int i=0; i<50; i++) dist[i] = 1e9;
        dist[start] = 0; parent[start] = -1; pq.push({0, start});

        while(!pq.empty()) {
            int u = pq.top().second; pq.pop();
            if(u == end) break;
            for(auto& e : adj[u]) {
                if(dist[u] + e.weight < dist[e.to]) {
                    dist[e.to] = dist[u] + e.weight; parent[e.to] = u; pq.push({dist[e.to], e.to});
                }
            }
        }
        std::vector<int> path;
        for(int v = end; v != -1; v = parent[v]) path.push_back(v);
        std::reverse(path.begin(), path.end());
        return path;
    }
};
#endif