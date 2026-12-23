
#include <iostream>
using namespace std;

#define MAX 5
#define INF 99999

int graph[MAX][MAX];
bool visited[MAX];
int dist[MAX];

// Find Vertex with Minimum Distance
int findMinDistance()
{
    int min = INF;
    int minIndex = -1;

    for (int i = 0; i < MAX; i++)
    {
        if (visited[i] == false && dist[i] < min)
        {
            min = dist[i];
            minIndex = i;
        }
    }

    return minIndex;
}

// Dijkstra Algorithm
void dijkstra(int start)
{
    // Initialize distances and visited array
    for (int i = 0; i < MAX; i++)
    {
        dist[i] = INF;
        visited[i] = false;
    }

    dist[start] = 0;

    // Process all vertices
    for (int count = 0; count < MAX - 1; count++)
    {
        int u = findMinDistance();

        if (u == -1)
            break;

        visited[u] = true;

        // Update adjacent vertices
        for (int v = 0; v < MAX; v++)
        {
            if (graph[u][v] != 0 &&
                visited[v] == false &&
                dist[u] != INF &&
                dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    // Display shortest distances
    cout << "\nShortest distances from vertex "
         << start << ":\n";

    for (int i = 0; i < MAX; i++)
    {
        cout << start << " to " << i << " = ";

        if (dist[i] == INF)
            cout << "Unreachable";
        else
            cout << dist[i];

        cout << endl;
    }
}

int main()
{
    // Weighted Adjacency Matrix
    int temp[MAX][MAX] =
    {
        {0, 10, 0, 5, 0},
        {10, 0, 1, 2, 0},
        {0, 1, 0, 9, 4},
        {5, 2, 9, 0, 2},
        {0, 0, 4, 2, 0}
    };

    // Copy graph
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            graph[i][j] = temp[i][j];
        }
    }

    // Start from vertex 0
    dijkstra(0);

    return 0;
}
