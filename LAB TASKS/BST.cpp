#include <iostream>

struct bst{
    int data;
    bst* left = NULL;
    bst* right = NULL;
};

bst* root = NULL;

// Activity 1
void insert(int value) {
    bst* curr = new bst;
    curr->data = value;

    if (root == NULL) {
        root = curr;
    }
    else {
        bst* p = root;
        bst* q = NULL;

        while (p != NULL) {
            q = p;

            if (value > p->data) {
                p = p->right;
            }
            else {
                p = p->left;
            }
        }

        if (value > q->data) {
            q->right = curr;
        }
        else {
            q->left = curr;
        }
    }
}

//Activity 2
//Inorder Traversal
void Inorder(bst* root) {
    if (root != NULL) {
        Inorder(root->left);
        std::cout << root->data << " ";
        Inorder(root->right);
    }
}

//Activity 2
//Preorder Traversal
void Preorder(bst* root) {
    if (root != NULL) {
        std::cout << root->data << " ";
        Preorder(root->left);
        Preorder(root->right);
    }
}

//Activity 2
//Postorder Traversal
void Postorder(bst* root) {
    if (root != NULL) {
        Postorder(root->left);
        Postorder(root->right);
        std::cout << root->data << " ";
    }
}

//Activity 3
bst* recursive_insert(bst* root, int value) {
    if (root == NULL) {
        bst* curr = new bst;
        curr->data = value;
        return curr;
    }

    if (value > root->data) {
        root->right = recursive_insert(root->right, value);
    }
    else {
        root->left = recursive_insert(root->left, value);
    }

    return root;
}

//Activity 4
bst* search(int key) {
    bst* p = root;

    while (p != NULL && p->data != key) {
        if (key > p->data) {
            p = p->right;
        }
        else {
            p = p->left;
        }
    }

    return p;
}

//Activity 5
//Find Minimum
bst* min() {
    bst* p = root;

    if (p == NULL) {
        return NULL;
    }

    while (p->left != NULL) {
        p = p->left;
    }

    return p;
}

//Activity 5
//Find Maximum
bst* max() {
    bst* p = root;

    if (p == NULL) {
        return NULL;
    }

    while (p->right != NULL) {
        p = p->right;
    }

    return p;
}

//Activity 6
//Count and Sum Nodes
int count = 0;
int add = 0;

void sum(bst* s) {
    if (s != NULL) {
        count++;
        add = add + s->data;

        sum(s->left);
        sum(s->right);
    }
}

//Graded Lab Task 1
//Preorder
void PreorderRight(bst* root) {
    if (root != NULL) {
        std::cout << root->data << " ";
        PreorderRight(root->right);
        PreorderRight(root->left);
    }
}

//Postorder
void PostorderRight(bst* root) {
    if (root != NULL) {
        PostorderRight(root->right);
        PostorderRight(root->left);
        std::cout << root->data << " ";
    }
}

//Inorder
void InorderRight(bst* root) {
    if (root != NULL) {
        InorderRight(root->right);
        std::cout << root->data << " ";
        InorderRight(root->left);
    }
}

// Graded Lab Task 2
int leafCount = 0;

void LeafNodes(bst* root) {
    if (root != NULL) {
        if (root->left == NULL && root->right == NULL) {
            std::cout << root->data << " ";
            leafCount++;
        }

        LeafNodes(root->left);
        LeafNodes(root->right);
    }
}

// Graded Lab Task 3
bst* deleteNode(bst* root, int key) {
    if (root == NULL) {
        return root;
    }

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    }
    else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    }
    else {
        if (root->left == NULL && root->right == NULL) {
            return NULL;
        }
        else if (root->left == NULL) {
            return root->right;
        }
        else if (root->right == NULL) {
            return root->left;
        }
        bst* p = root->right;

        while (p->left != NULL) {
            p = p->left;
        }

        root->data = p->data;

        root->right = deleteNode(root->right, p->data);
    }

    return root;
}

int main() {
    insert(50);
    insert(30);
    insert(70);
    insert(20);
    insert(40);
    insert(60);
    insert(80);

    std::cout << "Inorder: ";
    Inorder(root);

    std::cout << "\nPreorder: ";
    Preorder(root);

    std::cout << "\nPostorder: ";
    Postorder(root);

    std::cout << "\n\nRight Priority Preorder (NRL): ";
    PreorderRight(root);

    std::cout << "\nRight Priority Postorder (RLN): ";
    PostorderRight(root);

    std::cout << "\nRight Priority Inorder (RNL): ";
    InorderRight(root);

    std::cout << "\n\nSearching 40: ";
    if (search(40) != NULL) {
        std::cout << "Value Found!";
    }
    else {
        std::cout << "Value Not Found!";
    }

    std::cout << "\nMinimum Value: ";
    if (min() != NULL) {
        std::cout << min()->data;
    }

    std::cout << "\nMaximum Value: ";
    if (max() != NULL) {
        std::cout << max()->data;
    }

    count = 0;
    add = 0;

    sum(root);

    std::cout << "\n\nTotal Nodes: " << count;
    std::cout << "\nSum of Nodes: " << add;

    std::cout << "\n\nLeaf Nodes: ";
    leafCount = 0;
    LeafNodes(root);

    std::cout << "\nTotal Leaf Nodes: " << leafCount;

    std::cout << "\n\nDeleting Node 70...";
    root = deleteNode(root, 70);

    std::cout << "\nInorder After Deletion: ";
    Inorder(root);

    std::cout << "\n\nRecursive Insertion: ";
    root = recursive_insert(root, 90);

    std::cout << "\nInorder After Recursive Insertion: ";
    Inorder(root);

    return 0;
}

