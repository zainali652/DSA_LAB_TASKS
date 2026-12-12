
#include <iostream>
#include <vector>
using namespace std;

// Graph class for six routers
class Graph {
    vector<int> adj[6];

    // DFS traversal
    void dfs(int current, bool visited[]) {
        visited[current] = true;

        for (int next : adj[current]) {
            if (!visited[next]) {
                dfs(next, visited);
            }
        }
    }

public:
    // Add communication link
    void addLink(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Check router connectivity
    bool isConnected() {
        bool visited[6] = {false};

        dfs(0, visited);

        for (int i = 0; i < 6; i++) {
            if (!visited[i]) {
                return false;
            }
        }

        return true;
    }
};

int main() {
    Graph g;

    g.addLink(0, 1);
    g.addLink(1, 2);
    g.addLink(2, 3);
    g.addLink(3, 4);
    g.addLink(4, 5);

    if (g.isConnected()) {
        cout << "All routers are connected.";
    }
    else {
        cout << "Network is disconnected.";
    }

    return 0;
}
