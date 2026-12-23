
#include <iostream>
using namespace std;

int graph[5][5];

// Add Edge
void addEdge(int u, int v)
{
    graph[u][v] = 1;
    graph[v][u] = 1;
}

// Display Graph
void displayGraph()
{
    cout << "\nAdjacency Matrix:\n";

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            cout << graph[i][j] << " ";
        }

        cout << endl;
    }
}

int main()
{
    // Add Edges
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 2);
    addEdge(1, 3);
    addEdge(2, 4);

    displayGraph();

    return 0;
}
