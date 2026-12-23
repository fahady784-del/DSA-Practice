
#include <iostream>
using namespace std;

struct bst
{
    int data;
    bst *left = NULL;
    bst *right = NULL;
};

bst *root = NULL;

int count = 0;
int add = 0;

// Activity 1: Iterative Insertion
void insert(int value)
{
    bst *curr = new bst;
    curr->data = value;

    if (root == NULL)
    {
        root = curr;
    }
    else
    {
        bst *p = root;
        bst *q = NULL;

        while (p != NULL)
        {
            q = p;

            if (curr->data > p->data)
            {
                p = p->right;
            }
            else if (curr->data < p->data)
            {
                p = p->left;
            }
            else
            {
                cout << "Duplicate value not allowed.\n";
                delete curr;
                return;
            }
        }

        if (curr->data > q->data)
        {
            q->right = curr;
        }
        else
        {
            q->left = curr;
        }
    }
}

// Activity 2: Inorder Traversal
void Inorder(bst *root)
{
    if (root != NULL)
    {
        Inorder(root->left);
        cout << root->data << " ";
        Inorder(root->right);
    }
}

// Activity 2: Preorder Traversal
void Preorder(bst *root)
{
    if (root != NULL)
    {
        cout << root->data << " ";
        Preorder(root->left);
        Preorder(root->right);
    }
}

// Activity 2: Postorder Traversal
void Postorder(bst *root)
{
    if (root != NULL)
    {
        Postorder(root->left);
        Postorder(root->right);
        cout << root->data << " ";
    }
}

// Activity 3: Recursive Insertion
void insertroot(bst *curr)
{
    root = curr;
}

void recursive_insert(bst *r, bst *curr)
{
    if (r == NULL)
    {
        insertroot(curr);
    }
    else
    {
        if (r->data < curr->data)
        {
            if (r->right == NULL)
            {
                r->right = curr;
            }
            else
            {
                recursive_insert(r->right, curr);
            }
        }
        else if (r->data > curr->data)
        {
            if (r->left == NULL)
            {
                r->left = curr;
            }
            else
            {
                recursive_insert(r->left, curr);
            }
        }
        else
        {
            cout << "Duplicate value not allowed.\n";
            delete curr;
        }
    }
}

// Activity 4: Search in BST
bst *search(int key)
{
    bst *p = root;

    while (p != NULL && p->data != key)
    {
        if (key > p->data)
        {
            p = p->right;
        }
        else
        {
            p = p->left;
        }
    }

    return p;
}

// Activity 5: Find Minimum Value
bst *min()
{
    bst *p = root;
    bst *p2 = NULL;

    while (p != NULL)
    {
        p2 = p;
        p = p->left;
    }

    return p2;
}

// Activity 5: Find Maximum Value
bst *max()
{
    bst *p = root;
    bst *p2 = NULL;

    while (p != NULL)
    {
        p2 = p;
        p = p->right;
    }

    return p2;
}

// Activity 6: Count Nodes and Calculate Sum
void sum(bst *s)
{
    if (s != NULL)
    {
        count = count + 1;
        add = add + s->data;

        sum(s->left);
        sum(s->right);
    }
}

// Activity 7: Delete Node from BST
bst* deleteNode(bst *r, int key)
{
    if (r == NULL)
    {
        return NULL;
    }

    if (key < r->data)
    {
        r->left = deleteNode(r->left, key);
    }
    else if (key > r->data)
    {
        r->right = deleteNode(r->right, key);
    }
    else
    {
        // Case 1: Node has no child
        if (r->left == NULL && r->right == NULL)
        {
            delete r;
            return NULL;
        }

        // Case 2: Node has only right child
        else if (r->left == NULL)
        {
            bst *temp = r->right;
            delete r;
            return temp;
        }

        // Case 2: Node has only left child
        else if (r->right == NULL)
        {
            bst *temp = r->left;
            delete r;
            return temp;
        }

        // Case 3: Node has two children
        else
        {
            bst *temp = r->right;

            // Find minimum value in right subtree
            while (temp->left != NULL)
            {
                temp = temp->left;
            }

            r->data = temp->data;

            r->right = deleteNode(r->right, temp->data);
        }
    }

    return r;
}

// Main Function
int main()
{
    int choice, value;
    bst *result;

    do
    {
        cout << "\n===== BINARY SEARCH TREE =====\n";

        cout << "1. Iterative Insertion\n";
        cout << "2. Inorder Traversal\n";
        cout << "3. Preorder Traversal\n";
        cout << "4. Postorder Traversal\n";
        cout << "5. Recursive Insertion\n";
        cout << "6. Search\n";
        cout << "7. Find Minimum\n";
        cout << "8. Find Maximum\n";
        cout << "9. Count Nodes and Sum\n";
        cout << "10. Delete Node\n";
        cout << "11. Display All Traversals\n";
        cout << "12. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter value: ";
                cin >> value;

                insert(value);
                break;

            case 2:
                cout << "Inorder: ";
                Inorder(root);
                cout << endl;
                break;

            case 3:
                cout << "Preorder: ";
                Preorder(root);
                cout << endl;
                break;

            case 4:
                cout << "Postorder: ";
                Postorder(root);
                cout << endl;
                break;

            case 5:
            {
                cout << "Enter value: ";
                cin >> value;

                bst *curr = new bst;
                curr->data = value;

                recursive_insert(root, curr);
                break;
            }

            case 6:
                cout << "Enter value to search: ";
                cin >> value;

                result = search(value);

                if (result != NULL)
                {
                    cout << "Value found: "
                         << result->data << endl;
                }
                else
                {
                    cout << "Value not found.\n";
                }
                break;

            case 7:
                result = min();

                if (result != NULL)
                {
                    cout << "Minimum value: "
                         << result->data << endl;
                }
                else
                {
                    cout << "Tree is empty.\n";
                }
                break;

            case 8:
                result = max();

                if (result != NULL)
                {
                    cout << "Maximum value: "
                         << result->data << endl;
                }
                else
                {
                    cout << "Tree is empty.\n";
                }
                break;

            case 9:
                count = 0;
                add = 0;

                sum(root);

                cout << "Total Nodes: " << count << endl;
                cout << "Sum of Nodes: " << add << endl;
                break;

            case 10:
                cout << "Enter value to delete: ";
                cin >> value;

                if (search(value) == NULL)
                {
                    cout << "Value not found.\n";
                }
                else
                {
                    root = deleteNode(root, value);

                    cout << "Node deleted successfully.\n";
                }
                break;

            case 11:
                cout << "\nInorder: ";
                Inorder(root);

                cout << "\nPreorder: ";
                Preorder(root);

                cout << "\nPostorder: ";
                Postorder(root);

                cout << endl;
                break;

            case 12:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 12);

    return 0;
}
