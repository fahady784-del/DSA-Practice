
#include <iostream>
using namespace std;

int heap[100];
int size = 0;

// Swap Two Values
void swapValues(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

// Insert in Min Heap
void insertMinHeap(int value)
{
    if (size == 100)
    {
        cout << "Heap is full.\n";
        return;
    }

    size++;
    int i = size;

    heap[i] = value;

    while (i > 1 && heap[i] < heap[i / 2])
    {
        swapValues(heap[i], heap[i / 2]);
        i = i / 2;
    }
}

// Insert in Max Heap
void insertMaxHeap(int value)
{
    if (size == 100)
    {
        cout << "Heap is full.\n";
        return;
    }

    size++;
    int i = size;

    heap[i] = value;

    while (i > 1 && heap[i] > heap[i / 2])
    {
        swapValues(heap[i], heap[i / 2]);
        i = i / 2;
    }
}

// Delete from Min Heap
void deleteMinHeap()
{
    if (size == 0)
    {
        cout << "Heap is empty.\n";
        return;
    }

    cout << "Deleted value: " << heap[1] << endl;

    heap[1] = heap[size];
    size--;

    int i = 1;

    while (i * 2 <= size)
    {
        int smallest = i;
        int left = i * 2;
        int right = i * 2 + 1;

        if (left <= size && heap[left] < heap[smallest])
        {
            smallest = left;
        }

        if (right <= size && heap[right] < heap[smallest])
        {
            smallest = right;
        }

        if (smallest == i)
        {
            break;
        }

        swapValues(heap[i], heap[smallest]);
        i = smallest;
    }
}

// Delete from Max Heap
void deleteMaxHeap()
{
    if (size == 0)
    {
        cout << "Heap is empty.\n";
        return;
    }

    cout << "Deleted value: " << heap[1] << endl;

    heap[1] = heap[size];
    size--;

    int i = 1;

    while (i * 2 <= size)
    {
        int largest = i;
        int left = i * 2;
        int right = i * 2 + 1;

        if (left <= size && heap[left] > heap[largest])
        {
            largest = left;
        }

        if (right <= size && heap[right] > heap[largest])
        {
            largest = right;
        }

        if (largest == i)
        {
            break;
        }

        swapValues(heap[i], heap[largest]);
        i = largest;
    }
}

// Display Heap
void displayHeap()
{
    if (size == 0)
    {
        cout << "Heap is empty.\n";
        return;
    }

    cout << "Heap elements: ";

    for (int i = 1; i <= size; i++)
    {
        cout << heap[i] << " ";
    }

    cout << endl;
}

int main()
{
    int choice, value, heapType = 0;

    do
    {
        cout << "\n===== HEAP TREE =====\n";
        cout << "1. Select Min Heap\n";
        cout << "2. Select Max Heap\n";
        cout << "3. Insert Node\n";
        cout << "4. Delete Root Node\n";
        cout << "5. Display Heap\n";
        cout << "6. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                heapType = 1;
                size = 0;
                cout << "Min Heap selected.\n";
                break;

            case 2:
                heapType = 2;
                size = 0;
                cout << "Max Heap selected.\n";
                break;

            case 3:
                if (heapType == 0)
                {
                    cout << "Select a heap first.\n";
                }
                else
                {
                    cout << "Enter value: ";
                    cin >> value;

                    if (heapType == 1)
                    {
                        insertMinHeap(value);
                    }
                    else
                    {
                        insertMaxHeap(value);
                    }
                }
                break;

            case 4:
                if (heapType == 1)
                {
                    deleteMinHeap();
                }
                else if (heapType == 2)
                {
                    deleteMaxHeap();
                }
                else
                {
                    cout << "Select a heap first.\n";
                }
                break;

            case 5:
                displayHeap();
                break;

            case 6:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 6);

    return 0;
}
