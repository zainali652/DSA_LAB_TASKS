#include <iostream>
using namespace std;

// Graph class using adjacency matrix
class Graph {
    int adj[4][4] = {0};

public:
    // Add computer connection
    void addConnection(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    // Display adjacency matrix
    void display() {
        cout << "    C1 C2 C3 C4" << endl;

        for (int i = 0; i < 4; i++) {
            cout << "C" << i + 1 << "   ";

            for (int j = 0; j < 4; j++) {
                cout << adj[i][j] << "  ";
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    // Adding connections
    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);
    g.addConnection(2, 3);

    g.display();

    return 0;
}
