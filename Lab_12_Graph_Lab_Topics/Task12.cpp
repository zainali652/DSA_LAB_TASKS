#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

// Graph class for seven hospital departments
class Graph {
    string departments[7] = {
        "Reception", "Emergency", "Pharmacy",
        "Laboratory", "Radiology", "Ward", "ICU"
    };

    vector<int> adj[7];

public:
    // Add pathway between departments
    void addPathway(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // BFS traversal
    void bfs(int start) {
        bool visited[7] = {false};

        queue<int> q;

        // Start from Reception
        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            cout << departments[current] << " ";

            // Visit connected departments
            for (int next : adj[current]) {
                if (!visited[next]) {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }
    }
};

int main() {
    Graph g;

    // Adding hospital pathways
    g.addPathway(0, 1);
    g.addPathway(0, 2);
    g.addPathway(1, 3);
    g.addPathway(1, 4);
    g.addPathway(2, 5);
    g.addPathway(5, 6);

    cout << "Hospital Department BFS Order: ";

    g.bfs(0); // Start from Reception

    return 0;
}
