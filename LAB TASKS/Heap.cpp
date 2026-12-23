
#include <iostream>
using namespace std;

int H[50];
int size = -1;

// Return Parent Index
int parent(int i)
{
    return (i - 1) / 2;
}

// Return Left Child Index
int leftChild(int i)
{
    return (2 * i) + 1;
}

// Return Right Child Index
int rightChild(int i)
{
    return (2 * i) + 2;
}

//Swap Function 
void swapValues(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

// Shift Up
void shiftUp(int i)
{
    while (i > 0 && H[parent(i)] < H[i])
    {
        swap(H[parent(i)], H[i]);

        i = parent(i);
    }
}

// Insert Element
void insert(int p)
{
    if (size == 49)
    {
        cout << "Heap is full.\n";
        return;
    }

    size = size + 1;

    H[size] = p;

    shiftUp(size);
}

// Shift Down
void shiftDown(int i)
{
    int maxIndex = i;

    int l = leftChild(i);

    if (l <= size && H[l] > H[maxIndex])
    {
        maxIndex = l;
    }

    int r = rightChild(i);

    if (r <= size && H[r] > H[maxIndex])
    {
        maxIndex = r;
    }

    if (i != maxIndex)
    {
        swap(H[i], H[maxIndex]);

        shiftDown(maxIndex);
    }
}

// Extract Maximum Element
int extractMax()
{
    if (size == -1)
    {
        cout << "Heap is empty.\n";
        return -1;
    }

    int result = H[0];

    H[0] = H[size];

    size = size - 1;

    if (size >= 0)
    {
        shiftDown(0);
    }

    return result;
}

// Display Heap
void display()
{
    if (size == -1)
    {
        cout << "Heap is empty.\n";
        return;
    }

    cout << "Heap elements: ";

    for (int i = 0; i <= size; i++)
    {
        cout << H[i] << " ";
    }

    cout << endl;
}

// Main Function
int main()
{
    int choice, value;

    do
    {
        cout << "\n===== PRIORITY QUEUE =====\n";
        cout << "1. Insert Element\n";
        cout << "2. Delete Maximum Element\n";
        cout << "3. Display Heap\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter value: ";
                cin >> value;

                insert(value);
                break;

            case 2:
                if (size == -1)
                {
                    cout << "Heap is empty.\n";
                }
                else
                {
                    cout << "Deleted element: "
                         << extractMax() << endl;
                }
                break;

            case 3:
                display();
                break;

            case 4:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 4);

    return 0;
}
