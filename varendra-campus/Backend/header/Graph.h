#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <utility>

using namespace std;

const int INF = INT_MAX;
const int VERTEX_COUNT = 41; // 34 Campus Locations + 7 Junctions

inline void addVertex(int u, int v, int weight, vector<vector<pair<int, int>>> &graph)
{
    graph[u].push_back({v, weight});
    graph[v].push_back({u, weight});
}

inline pair<vector<int>, int> findPath(int source, int destination, const vector<vector<pair<int, int>>> &graph)
{
    int n = graph.size();
    vector<int> dist(n, INF);  // Stores the minimum distance
    vector<int> parent(n, -1); // It stores the ID of prev vertex
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty())
    {
        int currentDist = pq.top().first;
        int currentVertex = pq.top().second;
        pq.pop();

        if (currentDist != dist[currentVertex])
            continue;
        if (currentVertex == destination)
            break;

        for (auto edge : graph[currentVertex])
        {
            int vertex = edge.first;
            int weight = edge.second;

            if (dist[currentVertex] + weight < dist[vertex])
            {
                dist[vertex] = dist[currentVertex] + weight;
                parent[vertex] = currentVertex;
                pq.push({dist[vertex], vertex});
            }
        }
    }

    if (dist[destination] == INF)
        return {{}, -1};

    vector<int> path;
    for (int v = destination; v != -1; v = parent[v])
    {
        path.push_back(v);
    }

    vector<int> exactPath;
    for (int i = path.size() - 1; i >= 0; i--)
    {
        exactPath.push_back(path[i]);
    }

    return {exactPath, dist[destination]};
}

inline void initializeCampusGraph(vector<vector<pair<int, int>>> &graph)
{
    // 1. Bottom Outer Road
    addVertex(0, 1, 90, graph);
    addVertex(0, 2, 140, graph);

    // 2. Left & Top Outer Perimeter
    addVertex(1, 3, 100, graph);
    addVertex(3, 39, 50, graph);
    addVertex(39, 4, 90, graph);
    addVertex(4, 5, 160, graph);

    // 3. Right Outer Perimeter
    addVertex(2, 7, 110, graph);
    addVertex(7, 6, 80, graph);
    addVertex(6, 40, 40, graph);
    addVertex(40, 5, 40, graph);

    // 4. Main Gate (0) & Gate 2 (1) to P3 (36)
    addVertex(0, 36, 30, graph);
    addVertex(1, 36, 90, graph);

    // 5. P3 (36) -> P4 (37) -> Bus Stand (3)
    addVertex(36, 37, 60, graph);
    addVertex(37, 3, 70, graph);

    // 6. P3 (36) -> P5 (38) -> Stair (33) & Parking (29)
    addVertex(36, 38, 30, graph);
    addVertex(38, 33, 30, graph);
    addVertex(38, 29, 50, graph);

    // 7. Main Gate (0) & Gate 2 (1) Direct Curve to NCC Bank (23)
    addVertex(0, 23, 60, graph);
    addVertex(1, 23, 110, graph);

    // 8. NCC Bank (23) & CSE Faculty (24) Connections
    addVertex(23, 24, 20, graph);
    addVertex(23, 25, 30, graph);
    addVertex(24, 25, 20, graph);
    addVertex(24, 29, 40, graph);
    addVertex(24, 28, 50, graph);

    // 9. CSE Faculty (24) -> P1 (34) -> P2 (35) -> EEE Lab (19) & Library (9)
    addVertex(24, 34, 30, graph);
    addVertex(34, 35, 40, graph);
    addVertex(35, 19, 20, graph);
    addVertex(35, 9, 30, graph);

    // 10. Left Courtyard Loop
    addVertex(9, 17, 50, graph);
    addVertex(17, 18, 30, graph);
    addVertex(18, 19, 40, graph);
    addVertex(17, 12, 40, graph);

    // 11. Bus Stand (3) to Top-Left Gate (10), Plaza (15), Girls Common (20)
    addVertex(39, 10, 40, graph);
    addVertex(3, 15, 90, graph);
    addVertex(3, 20, 120, graph);

    // 12. Top-Left Wing
    addVertex(10, 11, 30, graph);
    addVertex(11, 13, 40, graph);
    addVertex(13, 14, 20, graph);
    addVertex(14, 15, 30, graph);
    addVertex(13, 15, 50, graph);
    addVertex(11, 12, 30, graph);
    addVertex(12, 14, 40, graph);
    addVertex(12, 16, 30, graph);
    addVertex(16, 15, 30, graph);

    // 13. Central Spine
    addVertex(33, 8, 30, graph);
    addVertex(8, 15, 40, graph);

    // 14. Top-Right Wing
    addVertex(14, 20, 50, graph);
    addVertex(20, 21, 50, graph);
    addVertex(15, 22, 40, graph);
    addVertex(22, 25, 50, graph);

    // 15. East Wing Offices, Lift, Parking & Medical
    addVertex(21, 26, 40, graph);
    addVertex(26, 27, 20, graph);
    addVertex(27, 28, 20, graph);
    addVertex(29, 30, 20, graph);
    addVertex(29, 28, 30, graph);

    // 16. Right Side Gates to Garden & Canteen
    addVertex(21, 31, 40, graph);
    addVertex(31, 40, 50, graph);
    addVertex(31, 7, 60, graph);
    addVertex(28, 32, 30, graph);
    addVertex(32, 7, 40, graph);
}

#endif