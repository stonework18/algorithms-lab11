#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
class Graph {
private:
    int V;
    vector<vector<int>> adj; 
    void DFSUtil(int v, vector<bool>& visited) {
        visited[v] = true; 
        cout << v << " "; 
        for (int u = 0; u < V; ++u) { 
            if (adj[v][u] != 0 && !visited[u]) {
                DFSUtil(u, visited);
            }
        }
    }
    bool cycleUtil(int v, vector<bool>& visited, int parent) {
        visited[v] = true; 
        for (int u = 0; u < V; ++u) {
            if (adj[v][u] != 0) { 
                if (!visited[u]) { 
                    if (cycleUtil(u, visited, v)) 
                        return true;
                }
                else if (u != parent) {
                    return true; 
                }
            }
        }
        return false;
    }
    void componentDFSUtil(int v, vector<bool>& visited, vector<int>& comp) {
        visited[v] = true; 
        comp.push_back(v); 
        for (int u = 0; u < V; ++u) { 
            if (adj[v][u] != 0 && !visited[u]) {
                componentDFSUtil(u, visited, comp);
            }
        }
    }
public:
    Graph(int vertices) : V(vertices) { 
        adj.assign(V, vector<int>(V, 0));
    }
    void addEdge(int u, int v, int weight = 1) {
        adj[u][v] = weight;
        adj[v][u] = weight; 
    }
    void DFS(int start) {
        vector<bool> visited(V, false);
        cout << "DFS (recursion) from " << start << ": ";
        DFSUtil(start, visited);
        cout << endl;
    }
    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        cout << "BFS from " << start << ": ";
        while (!q.empty()) {
            int v = q.front(); q.pop();
            cout << v << " ";
            for (int u = 0; u < V; ++u) {
                if (adj[v][u] != 0 && !visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
            }
        }
        cout << endl;
    }
    bool hasCycle() {
        vector<bool> visited(V, false);
        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                if (cycleUtil(i, visited, -1))
                    return true;
            }
        }
        return false;
    }
    int countComponents() {
        vector<bool> visited(V, false);
        int count = 0;
        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                count++;
                vector<int> comp;
                componentDFSUtil(i, visited, comp);
            }
        }
        return count;
    }
    void printComponents() {
        vector<bool> visited(V, false);
        int compNum = 1;
        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                vector<int> comp;
                componentDFSUtil(i, visited, comp);
                cout << "Components " << compNum++ << ": ";
                for (int v : comp) cout << v << " ";
                cout << endl;
            }
        }
    }

    vector<int> shortestPathBFS(int start, int end) {
        vector<int> dist(V, -1);
        vector<int> prev(V, -1);
        queue<int> q;
        dist[start] = 0;
        q.push(start);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            if (v == end) break;
            for (int u = 0; u < V; ++u) {
                if (adj[v][u] != 0 && dist[u] == -1) {
                    dist[u] = dist[v] + 1;
                    prev[u] = v;
                    q.push(u);
                }
            }
        }
        vector<int> path;
        if (dist[end] == -1) return path;
        for (int v = end; v != -1; v = prev[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end());
        return path;
    }
    void printShortestPath(int start, int end) {
        vector<int> path = shortestPathBFS(start, end);
        if (path.empty()) {
            cout << "The path between " << start << " and " << end << " does not exist." << endl;
        }
        else {
            cout << "The shortest path from " << start << " to " << end << ": ";
            for (size_t i = 0; i < path.size(); ++i) {
                cout << path[i];
                if (i < path.size() - 1) cout << " -> ";
            }
            cout << " (length: " << path.size() - 1 << ")" << endl;
        }
    }
    void printMatrix() {
        cout << "Adjacency matrix:" << endl;
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                cout << adj[i][j] << " ";
            }
            cout << endl;
        }
    }
};

int main() {
    Graph g(6);

    g.addEdge(0, 1, 2);
    g.addEdge(0, 3, 4);
    g.addEdge(1, 2, 1);
    g.addEdge(2, 4, 3);
    g.addEdge(3, 5, 2);
    g.addEdge(4, 5, 1);

    g.printMatrix();
    cout << endl;

    g.DFS(0);
    g.BFS(0);
    cout << endl;

    cout << "Checking for the presence of a loop: " << (g.hasCycle() ? "There is a cycle" : "There is no cycle") << endl << endl;

    cout << "Number of connected components: " << g.countComponents() << endl;
    g.printComponents();
    cout << endl;

    g.printShortestPath(0, 5);
    g.printShortestPath(1, 4);
    g.printShortestPath(0, 2);

    return 0;
}