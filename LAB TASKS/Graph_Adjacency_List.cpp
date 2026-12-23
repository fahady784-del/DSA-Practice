
#include <iostream>
using namespace std;

// Edge Node
struct edge
{
    int data;
    edge *next;
};

// Vertex Node
struct node
{
    int data;
    edge *head;
    edge *tail;
    node *next;
};

node *head = NULL;
node *tail = NULL;

// Insert Vertex
void insert_vertex(int data)
{
    node *temp = new node;

    temp->data = data;
    temp->head = NULL;
    temp->tail = NULL;
    temp->next = NULL;

    if (head == NULL)
    {
        head = tail = temp;
    }
    else
    {
        tail->next = temp;
        tail = temp;
    }
}

// Check Vertex
bool check_vertex(int data)
{
    node *temp = head;

    while (temp != NULL)
    {
        if (temp->data == data)
        {
            return true;
        }

        temp = temp->next;
    }

    return false;
}

// Add Edge
void add_edge(int vname, int uname)
{
    node *temp = head;

    while (temp != NULL && temp->data != vname)
    {
        temp = temp->next;
    }

    if (temp == NULL || !check_vertex(uname))
    {
        cout << "Vertex Not Found.\n";
        return;
    }

    edge *etemp = new edge;

    etemp->data = uname;
    etemp->next = NULL;

    if (temp->head == NULL)
    {
        temp->head = temp->tail = etemp;
    }
    else
    {
        temp->tail->next = etemp;
        temp->tail = etemp;
    }
}

// Display Graph
void display()
{
    node *temp = head;

    while (temp != NULL)
    {
        cout << temp->data << " -> ";

        edge *etem = temp->head;

        while (etem != NULL)
        {
            cout << etem->data << " ";
            etem = etem->next;
        }

        cout << endl;
        temp = temp->next;
    }
}

// Main Function
int main()
{
    insert_vertex(1);
    insert_vertex(2);
    insert_vertex(3);
    insert_vertex(4);
    insert_vertex(5);

    add_edge(1, 2);
    add_edge(1, 4);
    add_edge(2, 3);
    add_edge(3, 5);

    cout << "Adjacency List:\n";
    display();

    return 0;
}
