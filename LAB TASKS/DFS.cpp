
#include <iostream>
using namespace std;

#define MAX 5

// Vertex Structure
struct Vertex
{
    char label;
    bool visited;
};

// Stack Variables
int stack[MAX];
int top = -1;

// Graph Variables
Vertex *lstVertices[MAX];
int adjMatrix[MAX][MAX];
int vertexCount = 0;

// Push Function
void push(int item)
{
    stack[++top] = item;
}

// Pop Function
int pop()
{
    return stack[top--];
}

// Peek Function
int peek()
{
    return stack[top];
}

// Check Stack
bool isStackEmpty()
{
    return top == -1;
}

// Add Vertex
void addVertex(char label)
{
    Vertex *vertex = new Vertex;

    vertex->label = label;
    vertex->visited = false;

    lstVertices[vertexCount] = vertex;
    vertexCount++;
}

// Add Edge
void addEdge(int start, int end)
{
    adjMatrix[start][end] = 1;
    adjMatrix[end][start] = 1;
}

// Display Vertex
void displayVertex(int vertexIndex)
{
    cout << lstVertices[vertexIndex]->label << " ";
}

// Get Adjacent Unvisited Vertex
int getAdjUnvisitedVertex(int vertexIndex)
{
    for (int i = 0; i < vertexCount; i++)
    {
        if (adjMatrix[vertexIndex][i] == 1 &&
            lstVertices[i]->visited == false)
        {
            return i;
        }
    }

    return -1;
}

// Depth First Search
void depthFirstSearch()
{
    lstVertices[0]->visited = true;

    displayVertex(0);

    push(0);

    while (!isStackEmpty())
    {
        int unvisitedVertex =
            getAdjUnvisitedVertex(peek());

        if (unvisitedVertex == -1)
        {
            pop();
        }
        else
        {
            lstVertices[unvisitedVertex]->visited = true;

            displayVertex(unvisitedVertex);

            push(unvisitedVertex);
        }
    }

    // Reset Visited Flags
    for (int i = 0; i < vertexCount; i++)
    {
        lstVertices[i]->visited = false;
    }
}

// Main Function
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

    cout << "Depth First Search: ";

    depthFirstSearch();

    return 0;
}
