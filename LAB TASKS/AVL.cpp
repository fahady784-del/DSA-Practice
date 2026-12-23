
#include <iostream>
using namespace std;

struct Node
{
    int data;
    int height;
    Node *left;
    Node *right;
};

Node *root = NULL;

// Get Height of Node
int getHeight(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }

    return root->height;
}

// Find Maximum
int maxValue(int a, int b)
{
    if (a > b)
    {
        return a;
    }

    return b;
}

// Get Balance Factor
int getBalance(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }

    return getHeight(root->left) - getHeight(root->right);
}

// Right Rotation (LL Case)
Node* rightRotate(Node *y)
{
    Node *x = y->left;
    Node *temp = x->right;

    x->right = y;
    y->left = temp;

    y->height = 1 + maxValue(getHeight(y->left), getHeight(y->right));

    x->height = 1 + maxValue(getHeight(x->left), getHeight(x->right));

    return x;
}

// Left Rotation (RR Case)
Node* leftRotate(Node *x)
{
    Node *y = x->right;
    Node *temp = y->left;

    y->left = x;
    x->right = temp;

    x->height = 1 + maxValue(getHeight(x->left), getHeight(x->right));

    y->height = 1 + maxValue(getHeight(y->left), getHeight(y->right));

    return y;
}

// Insert Node in AVL Tree
Node* insert(Node *root, int value)
{
    // Normal BST Insertion
    if (root == NULL)
    {
        Node *newNode = new Node;

        newNode->data = value;
        newNode->height = 1;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if (value < root->data)
    {
        root->left = insert(root->left, value);
    }
    else if (value > root->data)
    {
        root->right = insert(root->right, value);
    }
    else
    {
        cout << "Duplicate value not allowed.\n";
        return root;
    }

    // Update Height
    root->height = 1 + maxValue(getHeight(root->left), getHeight(root->right));

    // Get Balance Factor
    int balance = getBalance(root);

    // LL Case
    if (balance > 1 && value < root->left->data)
    {
        return rightRotate(root);
    }

    // RR Case
    if (balance < -1 && value > root->right->data)
    {
        return leftRotate(root);
    }

    // LR Case
    if (balance > 1 && value > root->left->data)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if (balance < -1 && value < root->right->data)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Delete Node from AVL Tree
Node* deleteNode(Node *root, int value)
{
    // Normal BST Deletion
    if (root == NULL)
    {
        return root;
    }

    if (value < root->data)
    {
        root->left = deleteNode(root->left, value);
    }
    else if (value > root->data)
    {
        root->right = deleteNode(root->right, value);
    }
    else
    {
        // Case 1 and Case 2: Zero or One Child
        if (root->left == NULL || root->right == NULL)
        {
            Node *temp;

            if (root->left != NULL)
            {
                temp = root->left;
            }
            else
            {
                temp = root->right;
            }

            // No Child
            if (temp == NULL)
            {
                delete root;
                return NULL;
            }
            // One Child
            else
            {
                Node *oldRoot = root;
                root = temp;
                delete oldRoot;
            }
        }

        // Case 3: Two Children
        else
        {
            Node *temp = root->right;

            // Find Inorder Successor
            while (temp->left != NULL)
            {
                temp = temp->left;
            }

            root->data = temp->data;

            root->right = deleteNode(root->right, temp->data);
        }
    }

    // Update Height
    root->height = 1 + maxValue(getHeight(root->left), getHeight(root->right));

    // Get Balance Factor
    int balance = getBalance(root);

    // LL Case
    if (balance > 1 && getBalance(root->left) >= 0)
    {
        return rightRotate(root);
    }

    // LR Case
    if (balance > 1 && getBalance(root->left) < 0)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR Case
    if (balance < -1 && getBalance(root->right) <= 0)
    {
        return leftRotate(root);
    }

    // RL Case
    if (balance < -1 && getBalance(root->right) > 0)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Inorder Traversal
void inorder(Node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

// Preorder Traversal
void preorder(Node *root)
{
    if (root != NULL)
    {
        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

// Postorder Traversal
void postorder(Node *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        cout << root->data << " ";
    }
}

// Display Balance Factors
void displayBalance(Node *root)
{
    if (root != NULL)
    {
        displayBalance(root->left);

        cout << "Node: " << root->data;
        cout << " | Balance Factor: " << getBalance(root) << endl;

        displayBalance(root->right);
    }
}

int main()
{
    int choice, value;

    do
    {
        cout << "\n===== AVL TREE =====\n";
        cout << "1. Insert Node\n";
        cout << "2. Delete Node\n";
        cout << "3. Inorder Traversal\n";
        cout << "4. Preorder Traversal\n";
        cout << "5. Postorder Traversal\n";
        cout << "6. Display Balance Factors\n";
        cout << "7. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter value: ";
                cin >> value;

                root = insert(root, value);
                break;

            case 2:
                cout << "Enter value to delete: ";
                cin >> value;

                root = deleteNode(root, value);
                cout << "Deletion operation completed.\n";
                break;

            case 3:
                cout << "Inorder: ";
                inorder(root);
                cout << endl;
                break;

            case 4:
                cout << "Preorder: ";
                preorder(root);
                cout << endl;
                break;

            case 5:
                cout << "Postorder: ";
                postorder(root);
                cout << endl;
                break;

            case 6:
                cout << "\nBalance Factors:\n";
                displayBalance(root);
                break;

            case 7:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 7);

    return 0;
}
