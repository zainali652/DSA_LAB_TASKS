#include <iostream>
#include <vector>
using namespace std;

// Graph class for six computers
class Graph {
    vector<int> adj[6];
    bool visited[6] = {false};

    // Recursive DFS function
    void dfs(int computer) {
        visited[computer] = true;

        cout << "Computer" << computer + 1 << " ";

        for (int next : adj[computer]) {
            if (!visited[next]) {
                dfs(next);
            }
        }
    }

public:
    // Add network connection
    void addConnection(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Start DFS
    void startDFS(int start) {
        dfs(start);
    }
};

int main() {
    Graph g;

    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);
    g.addConnection(2, 4);
    g.addConnection(4, 5);

    cout << "DFS Traversal: ";

    g.startDFS(0);

    return 0;
}
