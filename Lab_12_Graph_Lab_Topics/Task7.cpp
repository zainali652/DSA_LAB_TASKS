#include <iostream>
#include <vector>
using namespace std;

// Graph class for eight users
class Graph {
    vector<int> adj[8];

    // DFS to display one group
    void dfs(int current, bool visited[]) {
        visited[current] = true;

        cout << "User" << current + 1 << " ";

        for (int next : adj[current]) {
            if (!visited[next]) {
                dfs(next, visited);
            }
        }
    }

public:
    // Add friendship
    void addFriendship(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Find all connected components
    void showComponents() {
        bool visited[8] = {false};
        int count = 0;

        for (int i = 0; i < 8; i++) {
            if (!visited[i]) {
                count++;

                cout << "Group " << count << ": ";

                dfs(i, visited);

                cout << endl;
            }
        }

        cout << "Total separate groups: " << count;
    }
};

int main() {
    Graph g;

    // Group 1
    g.addFriendship(0, 1);
    g.addFriendship(1, 2);

    // Group 2
    g.addFriendship(3, 4);

    // Group 3
    g.addFriendship(5, 6);

    // User8 is alone

    g.showComponents();

    return 0;
}
