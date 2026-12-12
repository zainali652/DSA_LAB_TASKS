#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Graph class
class Graph {
    string buildings[5] = {
        "Library", "Lab", "Hostel",
        "Cafeteria", "Admin"
    };

    vector<int> adj[5];

    // DFS function
    void dfs(int current, bool visited[]) {
        visited[current] = true;

        for (int next : adj[current]) {
            if (!visited[next]) {
                dfs(next, visited);
            }
        }
    }

public:
    // Add walkway
    void addWalkway(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Check whether graph is connected
    bool isConnected() {
        bool visited[5] = {false};

        dfs(0, visited);

        for (int i = 0; i < 5; i++) {
            if (!visited[i]) {
                return false;
            }
        }

        return true;
    }
};

int main() {
    Graph g;

    g.addWalkway(0, 1);
    g.addWalkway(1, 2);
    g.addWalkway(2, 3);
    g.addWalkway(3, 4);

    if (g.isConnected()) {
        cout << "Graph is CONNECTED.";
    }
    else {
        cout << "Graph is DISCONNECTED.";
    }

    return 0;
}
