#include <iostream>
using namespace std;

#define MAX 100

// Node Structure for Adjacency List
struct Node
{
    int vertex;
    Node *next;
};

// Global Variables
Node *adjList[MAX];
int vertices;

// Initialize Graph
void initializeGraph()
{
    for (int i = 1; i <= vertices; i++)
    {
        adjList[i] = NULL;
    }
}

// Insert Vertex in Sorted Order
void insertEdge(int u, int v)
{
    Node *newNode = new Node;
    newNode->vertex = v;
    newNode->next = NULL;

    // Insert at Beginning
    if (adjList[u] == NULL || adjList[u]->vertex > v)
    {
        newNode->next = adjList[u];
        adjList[u] = newNode;
    }
    else
    {
        Node *temp = adjList[u];

        while (temp->next != NULL && temp->next->vertex < v)
        {
            temp = temp->next;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }
}

// Construct Undirected Graph
void createGraph()
{
    int edges, u, v;

    cout << "Enter number of vertices: ";
    cin >> vertices;

    initializeGraph();

    cout << "Enter number of edges: ";
    cin >> edges;

    for (int i = 0; i < edges; i++)
    {
        cout << "Enter edge (u v): ";
        cin >> u >> v;

        // Undirected Graph
        insertEdge(u, v);
        insertEdge(v, u);
    }
}

// Display Adjacency List
void displayGraph()
{
    cout << "\nADJACENCY LIST:\n";

    for (int i = 1; i <= vertices; i++)
    {
        cout << i << ": ";

        Node *temp = adjList[i];

        if (temp == NULL)
        {
            cout << "NONE";
        }

        while (temp != NULL)
        {
            cout << temp->vertex << " ";
            temp = temp->next;
        }

        cout << endl;
    }
}

// Breadth First Search Using Queue
int BFS(int start)
{
    int queue[MAX];
    int front = 0, rear = 0;

    bool visited[MAX] = {false};

    int count = 0;

    // Mark Starting Vertex
    visited[start] = true;

    // Insert Starting Vertex
    queue[rear++] = start;

    cout << "\nBFS Traversal: ";

    while (front < rear)
    {
        int current = queue[front++];

        cout << current << " ";
        count++;

        Node *temp = adjList[current];

        while (temp != NULL)
        {
            int neighbor = temp->vertex;

            if (visited[neighbor] == false)
            {
                visited[neighbor] = true;
                queue[rear++] = neighbor;
            }

            temp = temp->next;
        }
    }

    cout << "\nTotal Reachable Locations: " << count << endl;

    return count;
}

// Depth First Search Using Recursion
void DFS(int vertex, bool visited[], int &count)
{
    // Mark Vertex Visited
    visited[vertex] = true;

    cout << vertex << " ";
    count++;

    Node *temp = adjList[vertex];

    while (temp != NULL)
    {
        int neighbor = temp->vertex;

        if (visited[neighbor] == false)
        {
            DFS(neighbor, visited, count);
        }

        temp = temp->next;
    }
}

// DFS Starting Function
void startDFS(int start)
{
    bool visited[MAX] = {false};

    int count = 0;

    cout << "\nDFS Traversal: ";

    DFS(start, visited, count);

    cout << endl;
}

// Check Network Connectivity
void checkConnectivity(int reachable)
{
    cout << "\nCAMPUS NETWORK CONNECTIVITY\n";

    cout << "Total Locations: " << vertices << endl;

    cout << "Reachable Locations: " << reachable << endl;

    if (reachable == vertices)
    {
        cout << "Network Status: CONNECTED" << endl;
    }
    else
    {
        cout << "Network Status: NOT CONNECTED" << endl;
    }
}

// Main Function
int main()
{
    int start;

    cout << "==== CAMPUS ROAD NETWORK ====\n";

    // Graph Construction
    createGraph();

    // Display Graph
    displayGraph();

    // Read Starting Vertex
    cout << "\nEnter starting vertex: ";
    cin >> start;

    // BFS
    cout << "\nBREADTH-FIRST SEARCH (BFS)\n";
    cout << "Starting Vertex: " << start << endl;

    int reachable = BFS(start);

    // DFS
    cout << "\nDEPTH-FIRST SEARCH (DFS)\n";
    cout << "Starting Vertex: " << start << endl;

    startDFS(start);

    // Connectivity
    checkConnectivity(reachable);

    cout << "=============================\n";

    return 0;
}
