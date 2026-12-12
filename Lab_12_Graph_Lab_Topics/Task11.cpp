
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Graph class for seven users
class Graph {
    vector<int> adj[7];

public:
    // Add friendship
    void addFriendship(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // BFS traversal
    void bfs(int start) {
        bool visited[7] = {false};

        queue<int> q;

        // Start from selected user
        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            cout << "User" << current + 1 << " ";

            // Visit connected friends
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

    g.addFriendship(0, 1);
    g.addFriendship(0, 2);
    g.addFriendship(1, 3);
    g.addFriendship(1, 4);
    g.addFriendship(2, 5);
    g.addFriendship(5, 6);

    cout << "BFS Level Order: ";

    g.bfs(0); // Start from User1

    return 0;
}
