#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>

using namespace std;

void printPath(vector<int>& parent, int vertex) {
    if (vertex == -1)
        return;
    printPath(parent, parent[vertex]);
    cout << vertex << " ";
}

void dijkstra(int V, vector<vector<pair<int, int>>>& graph, int source) {
    vector<int> dist(V, INT_MAX);
    vector<int> parent(V, -1);

    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int currentDist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (currentDist > dist[u])
            continue;

        for (auto edge : graph[u]) {
            int v = edge.first;
            int weight = edge.second;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    cout << "\nShortest Distance and Path from Source " << source << ":\n";

    for (int i = 0; i < V; i++) {
        cout << "\nVertex " << i << endl;

        if (dist[i] == INT_MAX) {
            cout << "Distance : INF\n";
            cout << "Path     : No Path\n";
        } else {
            cout << "Distance : " << dist[i] << endl;
            cout << "Path     : ";
            printPath(parent, i);
            cout << endl;
        }
    }
}

int main() {
    int V = 6;
    int E;

    cout << "Enter number of edges: ";
    cin >> E;

    vector<vector<pair<int, int>>> graph(V);

    cout << "Enter each edge (source destination weight):\n";

    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});   // Directed graph
    }

    dijkstra(V, graph, 0);

    return 0;
}