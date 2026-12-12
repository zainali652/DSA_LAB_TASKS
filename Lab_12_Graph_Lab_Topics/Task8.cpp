#include <iostream>
#include <vector>
using namespace std;

// Graph class for seven cities
class Graph {
    vector<int> adj[7];

    // DFS to visit connected cities
    void dfs(int city, bool visited[]) {
        visited[city] = true;

        cout << "City" << city + 1 << " ";

        for (int next : adj[city]) {
            if (!visited[next]) {
                dfs(next, visited);
            }
        }
    }

public:
    // Add road
    void addRoad(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Display separate networks
    void showNetworks() {
        bool visited[7] = {false};
        int count = 0;

        for (int i = 0; i < 7; i++) {
            if (!visited[i]) {
                count++;

                cout << "Network " << count << ": ";

                dfs(i, visited);

                cout << endl;
            }
        }

        cout << "Total separate networks: " << count;
    }
};

int main() {
    Graph g;

    // First network
    g.addRoad(0, 1);
    g.addRoad(1, 2);

    // Second network
    g.addRoad(3, 4);

    // Third network
    g.addRoad(5, 6);

    g.showNetworks();

    return 0;
}
