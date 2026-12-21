#include <iostream>
#define V 5

// ACTIVITY 1

class Graph{

private:

    int adjMatrix[V][V];
    int weight[V][V];
    char labels[V] = {'S', 'A', 'B', 'C', 'D'};


    void displayVertex(int i){
        std::cout << labels[i] << " ";
    }


    int getAdjUnvisitedVertex(int vertex, bool visited[]){

        for(int i = 0; i < V; i++){

            if(adjMatrix[vertex][i] == 1 && visited[i] == false){
                return i;
            }
        }

        return -1;
    }


    void recursiveDFS(int vertex, bool visited[]){

        visited[vertex] = true;

        displayVertex(vertex);

        for(int i = 0; i < V; i++){

            if(adjMatrix[vertex][i] == 1 && visited[i] == false){
                recursiveDFS(i, visited);
            }
        }
    }

public:

    Graph(){

        for(int i = 0; i < V; i++){

            for(int j = 0; j < V; j++){

                adjMatrix[i][j] = 0;
                weight[i][j] = 99999;
            }
        }
    }


    void addEdge(int i, int j){

        adjMatrix[i][j] = 1;
        adjMatrix[j][i] = 1;

        weight[i][j] = 1;
        weight[j][i] = 1;
    }


    void addWeightedEdge(int i, int j, int w){

        adjMatrix[i][j] = 1;
        adjMatrix[j][i] = 1;

        weight[i][j] = w;
        weight[j][i] = w;
    }


    void displayMatrix(){

        std::cout << "\nAdjacency Matrix:\n";

        for(int i = 0; i < V; i++){

            for(int j = 0; j < V; j++){
                std::cout << adjMatrix[i][j] << " ";
            }

            std::cout << "\n";
        }
    }

    // ACTIVITY 3 - ITERATIVE DFS

    void DFS(){

        int stack[V];
        int top = -1;

        bool visited[V] = {false};

        visited[0] = true;

        displayVertex(0);

        stack[++top] = 0;

        while(top != -1){


            int vertex = getAdjUnvisitedVertex(stack[top], visited);

            if(vertex == -1){

                top--;
            }
            else{

                visited[vertex] = true;

                displayVertex(vertex);

                stack[++top] = vertex;
            }
        }
    }
    // GRADED TASK 1
    void DFSRecursive(){

        bool visited[V] = {false};

        recursiveDFS(0, visited);
    }
    // GRADED TASK 2 - BFS
    void BFS(){

        int queue[V];

        int front = 0;
        int rear = -1;

        bool visited[V] = {false};

        visited[0] = true;

        queue[++rear] = 0;

        while(front <= rear){

            int vertex = queue[front++];

            displayVertex(vertex);

            for(int i = 0; i < V; i++){

                if(adjMatrix[vertex][i] == 1 && visited[i] == false){

                    visited[i] = true;

                    queue[++rear] = i;
                }
            }
        }
    }
    // DIJKSTRA'S ALGORITHM

    int minimumDistance(int distance[], bool visited[]){

        int minimum = 99999;
        int minIndex = -1;

        for(int i = 0; i < V; i++){

            if(visited[i] == false && distance[i] <= minimum){

                minimum = distance[i];

                minIndex = i;
            }
        }

        return minIndex;
    }

    void Dijkstra(int source){

        int distance[V];

        bool visited[V] = {false};

        for(int i = 0; i < V; i++){
            distance[i] = 99999;
        }

        distance[source] = 0;

        for(int count = 0; count < V - 1; count++){

            int u = minimumDistance(distance, visited);

            if(u == -1){
                break;
            }

            visited[u] = true;

            for(int v = 0; v < V; v++){

                if(!visited[v] &&
                   weight[u][v] != 99999 &&
                   distance[u] != 99999 &&
                   distance[u] + weight[u][v] < distance[v]){

                    distance[v] = distance[u] + weight[u][v];
                }
            }
        }

        std::cout << "\nShortest Distances from "
                  << labels[source] << ":\n";

        for(int i = 0; i < V; i++){

            std::cout << labels[i] << " : ";

            if(distance[i] == 99999){
                std::cout << "Unreachable";
            }
            else{
                std::cout << distance[i];
            }

            std::cout << "\n";
        }
    }
};


// ACTIVITY 2
struct Edge{

    int data;

    Edge *next;
};

class AdjacencyList{

private:

    Edge *head[V];

    bool checkVertex(int vertex){

        return vertex >= 0 && vertex < V;
    }
    void removeSingleEdge(int source, int destination){

        Edge *temp = head[source];

        Edge *previous = NULL;

        while(temp != NULL){

            if(temp->data == destination){

                if(previous == NULL){
                    head[source] = temp->next;
                }
                else{
                    previous->next = temp->next;
                }

                delete temp;

                return;
            }

            previous = temp;

            temp = temp->next;
        }
    }

public:

    AdjacencyList(){

        for(int i = 0; i < V; i++){
            head[i] = NULL;
        }
    }

    void addEdge(int source, int destination){

        if(!checkVertex(source) || !checkVertex(destination)){
            std::cout << "\nInvalid Vertex";
            return;
        }
        Edge *temp = new Edge;

        temp->data = destination;
        temp->next = head[source];

        head[source] = temp;
        Edge *temp2 = new Edge;

        temp2->data = source;
        temp2->next = head[destination];

        head[destination] = temp2;
    }
    void deleteEdge(int source, int destination){

        if(!checkVertex(source) || !checkVertex(destination)){
            std::cout << "\nInvalid Vertex";
            return;
        }

        removeSingleEdge(source, destination);

        removeSingleEdge(destination, source);
    }

    void display(){

        std::cout << "\nAdjacency List:\n";

        for(int i = 0; i < V; i++){

            std::cout << i << " -> ";

            Edge *temp = head[i];

            while(temp != NULL){

                std::cout << temp->data << " ";

                temp = temp->next;
            }

            std::cout << "\n";
        }
    }
};


// MAIN FUNCTION

int main(){

    // ACTIVITY 1
    std::cout << "\n========== ACTIVITY 1 ==========\n";

    Graph g1;

    g1.addEdge(0, 1);
    g1.addEdge(0, 2);
    g1.addEdge(0, 3);
    g1.addEdge(1, 4);
    g1.addEdge(2, 4);
    g1.addEdge(3, 4);

    g1.displayMatrix();


    // ACTIVITY 2
    std::cout << "\n========== ACTIVITY 2 ==========\n";

    AdjacencyList g2;

    g2.addEdge(0, 1);
    g2.addEdge(0, 2);
    g2.addEdge(0, 3);
    g2.addEdge(1, 4);
    g2.addEdge(2, 4);
    g2.addEdge(3, 4);

    std::cout << "\nBefore Deletion";

    g2.display();

    g2.deleteEdge(0, 1);

    std::cout << "\nAfter Deletion";

    g2.display();


    // ACTIVITY 3
    std::cout << "\n========== ACTIVITY 3 ==========\n";

    std::cout << "\nDepth First Search: ";

    g1.DFS();

    std::cout << "\n";



    // GRADED TASK 1
    std::cout << "\n========== GRADED TASK 1 ==========\n";

    std::cout << "\nRecursive DFS: ";

    g1.DFSRecursive();

    std::cout << "\n";

    // GRADED TASK 2

    std::cout << "\n========== GRADED TASK 2 ==========\n";

    std::cout << "\nBreadth First Search: ";

    g1.BFS();

    std::cout << "\n";

    // DIJKSTRA'S ALGORITHM

    std::cout << "\n========== DIJKSTRA'S ALGORITHM ==========\n";

    Graph g3;

    g3.addWeightedEdge(0, 1, 10);
    g3.addWeightedEdge(0, 2, 3);
    g3.addWeightedEdge(1, 2, 1);
    g3.addWeightedEdge(1, 3, 2);
    g3.addWeightedEdge(2, 3, 8);
    g3.addWeightedEdge(2, 4, 2);
    g3.addWeightedEdge(3, 4, 7);

    g3.Dijkstra(0);

    // GRADED TASK 3 - PROJECT GRAPH

    std::cout << "\n========== GRADED TASK 3 ==========\n";

    std::cout << "\nSportSpace Facility Connection Graph";

    Graph projectGraph;

    projectGraph.addWeightedEdge(0, 1, 5);
    projectGraph.addWeightedEdge(0, 2, 8);
    projectGraph.addWeightedEdge(1, 3, 4);
    projectGraph.addWeightedEdge(2, 3, 3);
    projectGraph.addWeightedEdge(3, 4, 6);

    std::cout << "\n\nFacility Connection Matrix:";

    projectGraph.displayMatrix();

    std::cout << "\nShortest Routes from Facility S:\n";

    projectGraph.Dijkstra(0);

    return 0;
}
