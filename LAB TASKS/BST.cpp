#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;
};

Node *root = NULL;

// Create Binary Tree
Node* createTree()
{
    int value;

    cout << "Enter data (-1 for no node): ";
    cin >> value;

    if (value == -1)
    {
        return NULL;
    }

    Node *newNode = new Node;

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    cout << "Enter left child of " << value << endl;
    newNode->left = createTree();

    cout << "Enter right child of " << value << endl;
    newNode->right = createTree();

    return newNode;
}

// Insert Node in BST
Node* insert(Node *root, int value)
{
    if (root == NULL)
    {
        Node *newNode = new Node;

        newNode->data = value;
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
    }

    return root;
}

// Search Node in BST
void search(Node *root, int value)
{
    if (root == NULL)
    {
        cout << "Value not found.\n";
        return;
    }

    if (root->data == value)
    {
        cout << "Value found.\n";
        cout << "Value is: "<< root->data;
    }
    else if (value < root->data)
    {
        search(root->left, value);
    }
    else
    {
        search(root->right, value);
    }
}

// Find Minimum Value Node
Node* findMin(Node *root)
{
    while (root->left != NULL)
    {
        root = root->left;
    }

    return root;
}

// Find Maximum Value Node
Node* findMax(Node *root)
{
    while (root->right != NULL)
    {
        root = root->right;
    }

    return root;
}

// Delete Node from BST
Node* deleteNode(Node *root, int value)
{
    if (root == NULL)
    {
        cout << "Value not found.\n";
        return NULL;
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
        // Case 1: Node has no child
        if (root->left == NULL && root->right == NULL)
        {
            delete root;
            return NULL;
        }

        // Case 2: Node has only right child
        else if (root->left == NULL)
        {
            Node *temp = root->right;
            delete root;
            return temp;
        }

        // Case 2: Node has only left child
        else if (root->right == NULL)
        {
            Node *temp = root->left;
            delete root;
            return temp;
        }

        // Case 3: Node has two children
        else
        {
            Node *temp = findMin(root->right);

            root->data = temp->data;

            root->right = deleteNode(root->right, temp->data);
        }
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

int main()
{
    int choice, value;

    do
    {
        cout << "\n===== TREE OPERATIONS =====\n";
        cout << "1. Create Binary Tree\n";
        cout << "2. Insert Node in BST\n";
        cout << "3. Search Node in BST\n";
        cout << "4. Delete Node from BST\n";
        cout << "5. Inorder Traversal\n";
        cout << "6. Preorder Traversal\n";
        cout << "7. Postorder Traversal\n";
        cout << "8. Display All Traversals\n";
        cout << "9. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                root = createTree();
                break;

            case 2:
                cout << "Enter value: ";
                cin >> value;

                root = insert(root, value);
                break;

            case 3:
                cout << "Enter value to search: ";
                cin >> value;

                search(root, value);
                break;

            case 4:
                cout << "Enter value to delete: ";
                cin >> value;

                root = deleteNode(root, value);
                break;

            case 5:
                cout << "Inorder: ";
                inorder(root);
                cout << endl;
                break;

            case 6:
                cout << "Preorder: ";
                preorder(root);
                cout << endl;
                break;

            case 7:
                cout << "Postorder: ";
                postorder(root);
                cout << endl;
                break;

            case 8:
                cout << "Inorder: ";
                inorder(root);

                cout << "\nPreorder: ";
                preorder(root);

                cout << "\nPostorder: ";
                postorder(root);

                cout << endl;
                break;

            case 9:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 9);

    return 0;
}
