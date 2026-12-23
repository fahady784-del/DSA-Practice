
#include <iostream>
#include <string>
using namespace std;

struct Patient
{
    int id;
    string name;
    int priority;
};

Patient H[50];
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

// Shift Up
void shiftUp(int i)
{
    while (i > 0 &&
           H[parent(i)].priority < H[i].priority)
    {
        swap(H[parent(i)], H[i]);

        i = parent(i);
    }
}

// Register Patient
void insertPatient(int id, string name, int priority)
{
    if (size == 49)
    {
        cout << "Registration is full.\n";
        return;
    }

    size++;

    H[size].id = id;
    H[size].name = name;
    H[size].priority = priority;

    shiftUp(size);

    cout << "Patient registered successfully.\n";
}

// Shift Down
void shiftDown(int i)
{
    int maxIndex = i;

    int l = leftChild(i);

    if (l <= size &&
        H[l].priority > H[maxIndex].priority)
    {
        maxIndex = l;
    }

    int r = rightChild(i);

    if (r <= size &&
        H[r].priority > H[maxIndex].priority)
    {
        maxIndex = r;
    }

    if (i != maxIndex)
    {
        swap(H[i], H[maxIndex]);

        shiftDown(maxIndex);
    }
}

// Serve Highest Priority Patient
void servePatient()
{
    if (size == -1)
    {
        cout << "No patients registered.\n";
        return;
    }

    cout << "\nPatient being served:\n";
    cout << "ID: " << H[0].id << endl;
    cout << "Name: " << H[0].name << endl;

    H[0] = H[size];

    size--;

    if (size >= 0)
    {
        shiftDown(0);
    }
}

// Display Patients
void displayPatients()
{
    if (size == -1)
    {
        cout << "No patients registered.\n";
        return;
    }

    cout << "\nRegistered Patients:\n";

    for (int i = 0; i <= size; i++)
    {
        cout << "\nID: " << H[i].id;
        cout << "\nName: " << H[i].name;
        cout << "\nPriority: " << H[i].priority << endl;
    }
}

// Main Function
int main()
{
    int choice, id, priority;
    string name;

    do
    {
        cout << "\n===== HOSPITAL REGISTRATION =====\n";
        cout << "1. Register Patient\n";
        cout << "2. Serve Patient\n";
        cout << "3. Display Patients\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter Patient ID: ";
                cin >> id;

                cout << "Enter Patient Name: ";
                cin >> name;

                cout << "\nSelect Patient Condition:\n";
                cout << "1. Normal\n";
                cout << "2. Serious\n";
                cout << "3. Critical\n";

                cout << "Enter priority: ";
                cin >> priority;

                if (priority >= 1 && priority <= 3)
                {
                    insertPatient(id, name, priority);
                }
                else
                {
                    cout << "Invalid priority.\n";
                }
                break;

            case 2:
                servePatient();
                break;

            case 3:
                displayPatients();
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
