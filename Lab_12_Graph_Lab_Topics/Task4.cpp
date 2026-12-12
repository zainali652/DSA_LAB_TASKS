#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Graph class for five cities
class Graph {
    string cities[5] = {
        "Faisalabad", "Lahore", "Islamabad",
        "Multan", "Karachi"
    };

    vector<int> adj[5];

public:
    // Add road between cities
    void addRoad(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Display city connections
    void display() {
        for (int i = 0; i < 5; i++) {
            cout << cities[i] << ": ";

            for (int j : adj[i]) {
                cout << cities[j] << " ";
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    g.addRoad(0, 1);
    g.addRoad(0, 3);
    g.addRoad(1, 2);
    g.addRoad(2, 4);

    g.display();

    return 0;
}
