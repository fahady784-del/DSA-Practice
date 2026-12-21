
#include <iostream>
using namespace std;

int graph[10][10];
int adjList[10][10];
int degree[10];

int vertices = 0;
int edges = 0;

// ==========================================
// 1. CREATE GRAPH
// ==========================================

void createGraph()
{
    cout << "Enter number of vertices: ";
    cin >> vertices;

    cout << "Enter number of edges: ";
    cin >> edges;

    for (int i = 0; i < 10; i++)
    {
        degree[i] = 0;

        for (int j = 0; j < 10; j++)
        {
            graph[i][j] = 0;
            adjList[i][j] = 0;
        }
    }

    for (int i = 0; i < edges; i++)
    {
        int u, v, weight;

        cout << "Enter starting vertex: ";
        cin >> u;

        cout << "Enter ending vertex: ";
        cin >> v;

        cout << "Enter weight: ";
        cin >> weight;

        if (u < 0 || u >= vertices || v < 0 || v >= vertices || weight <= 0)
        {
            cout << "Invalid input. Enter this edge again.\n";
            i--;
            continue;
        }

        graph[u][v] = weight;
        graph[v][u] = weight;

        adjList[u][degree[u]] = v;
        degree[u]++;

        adjList[v][degree[v]] = u;
        degree[v]++;
    }

    cout << "Graph created successfully!\n";
}

// ==========================================
// 2. DISPLAY ADJACENCY MATRIX
// ==========================================

void displayMatrix()
{
    cout << "\nAdjacency Matrix:\n";

    for (int i = 0; i < vertices; i++)
    {
        for (int j = 0; j < vertices; j++)
        {
            cout << graph[i][j] << " ";
        }

        cout << endl;
    }
}

// ==========================================
// 3. DISPLAY ADJACENCY LIST
// ==========================================

void displayList()
{
    cout << "\nAdjacency List:\n";

    for (int i = 0; i < vertices; i++)
    {
        cout << i << " -> ";

        for (int j = 0; j < degree[i]; j++)
        {
            cout << adjList[i][j] << " ";
        }

        cout << endl;
    }
}

// ==========================================
// 4. BFS TRAVERSAL
// ==========================================

void BFS(int start)
{
    int visited[10] = {0};
    int queue[10];

    int front = 0;
    int rear = 0;

    visited[start] = 1;
    queue[rear] = start;
    rear++;

    cout << "BFS Traversal: ";

    while (front < rear)
    {
        int current = queue[front];
        front++;

        cout << current << " ";

        for (int i = 0; i < vertices; i++)
        {
            if (graph[current][i] != 0 && visited[i] == 0)
            {
                visited[i] = 1;
                queue[rear] = i;
                rear++;
            }
        }
    }

    cout << endl;
}

// ==========================================
// 5. DFS TRAVERSAL
// ==========================================

int visited[10];

void DFS(int current)
{
    visited[current] = 1;

    cout << current << " ";

    for (int i = 0; i < vertices; i++)
    {
        if (graph[current][i] != 0 && visited[i] == 0)
        {
            DFS(i);
        }
    }
}

void startDFS(int start)
{
    for (int i = 0; i < 10; i++)
    {
        visited[i] = 0;
    }

    cout << "DFS Traversal: ";

    DFS(start);

    cout << endl;
}

// ==========================================
// 6. DIJKSTRA ALGORITHM
// ==========================================

void dijkstra(int start)
{
    int distance[10];
    int visited[10] = {0};

    for (int i = 0; i < vertices; i++)
    {
        distance[i] = 999999;
    }

    distance[start] = 0;

    for (int i = 0; i < vertices; i++)
    {
        int minDistance = 999999;
        int current = -1;

        for (int j = 0; j < vertices; j++)
        {
            if (visited[j] == 0 && distance[j] < minDistance)
            {
                minDistance = distance[j];
                current = j;
            }
        }

        if (current == -1)
        {
            break;
        }

        visited[current] = 1;

        for (int j = 0; j < vertices; j++)
        {
            if (graph[current][j] != 0 && visited[j] == 0)
            {
                int newDistance = distance[current] + graph[current][j];

                if (newDistance < distance[j])
                {
                    distance[j] = newDistance;
                }
            }
        }
    }

    cout << "\nShortest distances from vertex " << start << ":\n";

    for (int i = 0; i < vertices; i++)
    {
        cout << start << " to " << i << " = ";

        if (distance[i] == 999999)
        {
            cout << "Not reachable";
        }
        else
        {
            cout << distance[i];
        }

        cout << endl;
    }
}

// ==========================================
// MAIN MENU
// ==========================================

int main()
{
    int choice;
    int start;

    do
    {
        cout << "\n========== GRAPH MENU ==========\n";
        cout << "1. Create Graph\n";
        cout << "2. Display Adjacency Matrix\n";
        cout << "3. Display Adjacency List\n";
        cout << "4. BFS Traversal\n";
        cout << "5. DFS Traversal\n";
        cout << "6. Dijkstra Algorithm\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                createGraph();
                break;

            case 2:
                displayMatrix();
                break;

            case 3:
                displayList();
                break;

            case 4:
                cout << "Enter starting vertex: ";
                cin >> start;

                if (start >= 0 && start < vertices)
                    BFS(start);
                else
                    cout << "Invalid starting vertex!\n";

                break;

            case 5:
                cout << "Enter starting vertex: ";
                cin >> start;

                if (start >= 0 && start < vertices)
                    startDFS(start);
                else
                    cout << "Invalid starting vertex!\n";

                break;

            case 6:
                cout << "Enter starting vertex: ";
                cin >> start;

                if (start >= 0 && start < vertices)
                    dijkstra(start);
                else
                    cout << "Invalid starting vertex!\n";

                break;

            case 0:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
