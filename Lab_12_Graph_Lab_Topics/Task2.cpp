#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Graph class for campus buildings
class Graph {
    string buildings[5] = {
        "Library", "Lab", "Cafeteria", "Hostel", "Admin"
    };

    vector<int> adj[5];

public:
    // Add road between buildings
    void addRoad(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Display connected buildings
    void display() {
        for (int i = 0; i < 5; i++) {
            cout << buildings[i] << " is connected to: ";

            for (int j : adj[i]) {
                cout << buildings[j] << " ";
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    // Adding roads
    g.addRoad(0, 1);
    g.addRoad(0, 2);
    g.addRoad(1, 3);
    g.addRoad(2, 4);

    g.display();

    return 0;
}
