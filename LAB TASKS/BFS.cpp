
#include <iostream>
using namespace std;

#define MAX 5

char vertices[MAX];
bool visited[MAX];
int adjMatrix[MAX][MAX];
int vertexCount = 0;

// Queue
int queue[MAX];
int front = 0;
int rear = -1;

// Add Vertex
void addVertex(char label)
{
    vertices[vertexCount] = label;
    visited[vertexCount] = false;
    vertexCount++;
}

// Add Edge
void addEdge(int start, int end)
{
    adjMatrix[start][end] = 1;
    adjMatrix[end][start] = 1;
}

// Insert in Queue
void enqueue(int value)
{
    if (rear < MAX - 1)
    {
        rear++;
        queue[rear] = value;
    }
}

// Remove from Queue
int dequeue()
{
    int value = queue[front];
    front++;
    return value;
}

// BFS Algorithm
void BFS(int start)
{
    visited[start] = true;
    enqueue(start);

    while (front <= rear)
    {
        int current = dequeue();

        cout << vertices[current] << " ";

        for (int i = 0; i < vertexCount; i++)
        {
            if (adjMatrix[current][i] == 1 && visited[i] == false)
            {
                visited[i] = true;
                enqueue(i);
            }
        }
    }
}

int main()
{
    // Initialize Adjacency Matrix
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            adjMatrix[i][j] = 0;
        }
    }

    // Add Vertices
    addVertex('S');
    addVertex('A');
    addVertex('B');
    addVertex('C');
    addVertex('D');

    // Add Edges
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(0, 3);
    addEdge(1, 4);
    addEdge(2, 4);
    addEdge(3, 4);

    // Start BFS from S
    cout << "Breadth First Search: ";
    BFS(0);

    return 0;
}
