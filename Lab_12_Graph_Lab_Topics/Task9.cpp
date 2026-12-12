#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Graph class for seven buildings
class Graph {
    string buildings[7] = {
        "Library", "Lab", "Hostel",
        "Cafeteria", "Admin", "Auditorium", "Gate"
    };

    vector<int> adj[7];
    bool visited[7] = {false};

    // Recursive DFS
    void dfs(int current) {
        visited[current] = true;

        cout << buildings[current] << " ";

        for (int next : adj[current]) {
            if (!visited[next]) {
                dfs(next);
            }
        }
    }

public:
    // Add connection
    void addPath(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Start DFS from selected building
    void startDFS(int start) {
        dfs(start);
    }
};

int main() {
    Graph g;

    g.addPath(0, 1);
    g.addPath(0, 2);
    g.addPath(1, 3);
    g.addPath(2, 4);
    g.addPath(3, 5);
    g.addPath(4, 6);

    cout << "DFS Visiting Order: ";

    g.startDFS(0); // Start from Library

    return 0;
}
