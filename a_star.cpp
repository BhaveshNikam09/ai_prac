#include <iostream>
#include <vector>
#include <climits>
using namespace std;

#define INF INT_MAX

int n; // number of vertices
vector<vector<int>> graph;      // adjacency matrix
vector<int> heuristic;          // heuristic values
vector<int> parent;             // to reconstruct path
vector<int> dist;               // actual distance (g)
vector<bool> visited;           // visited nodes

// Find node with minimum f = g + h
int getMinNode() {
    int minNode = -1;
    int minF = INF;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && dist[i] != INF) {
            int f = dist[i] + heuristic[i];
            if (f < minF) {
                minF = f;
                minNode = i;
            }
        }
    }
    return minNode;
}

// Print path recursively
void printPath(int goal) {
    if (parent[goal] == -1) {
        cout << goal;
        return;
    }
    printPath(parent[goal]);
    cout << " -> " << goal;
}

// A* algorithm
void aStar(int start, int goal) {
    dist.assign(n, INF);
    parent.assign(n, -1);
    visited.assign(n, false);

    dist[start] = 0;

    while (true) {
        int u = getMinNode();
        if (u == -1) break;   // no more reachable nodes
        if (u == goal) break; // goal reached
        visited[u] = true;

        for (int v = 0; v < n; v++) {
            if (graph[u][v] != INF) {
                int cost = graph[u][v];
                if (dist[u] + cost < dist[v]) {
                    dist[v] = dist[u] + cost;
                    parent[v] = u;
                }
            }
        }
    }

    if (dist[goal] == INF) {
        cout << "No path found!" << endl;
    } else {
        cout << "Shortest path cost = " << dist[goal] << endl;
        cout << "Path: ";
        printPath(goal);
        cout << endl;
    }
}

int main() {
    int edges;
    cout << "Enter number of vertices: ";
    cin >> n;

    graph.assign(n, vector<int>(n, INF));
    heuristic.resize(n);

    cout << "Enter number of edges: ";
    cin >> edges;

    cout << "Enter edges (u v cost):" << endl;
    for (int i = 0; i < edges; i++) {
        int u, v, cost;
        cin >> u >> v >> cost;
        graph[u][v] = cost;
    }

    cout << "Enter heuristic values for each vertex:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> heuristic[i];
    }

    int start, goal;
    cout << "Enter start and goal vertices: ";
    cin >> start >> goal;

    aStar(start, goal);

    return 0;
}