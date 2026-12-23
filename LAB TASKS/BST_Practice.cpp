#include <iostream>
using namespace std;

struct bst
{
    int data;
    bst* left = NULL;
    bst* right = NULL;
};

bst* root = NULL;

int count = 0;
int add = 0;

// Activity 1: Iterative Insertion
void insert(int value){
    bst* current = new bst;
    current->data = value;

    if(root == NULL){
        root = current;
    }else{
        bst* p = root;
        bst* q = NULL;

        while(p != NULL){
            q = p;

            if(current->data > p->data){
                p = p->right;
            }else if(current->data < p->data){
                p = p->left;
            }else{
                cout << "Duplicate value not allowed.\n";
                delete current;
                return;
            }
        }

        if(current->data > q->data){
            q->right = current;
        }else if(current->data < q->data){
            q->left = current;
        }
        
    }
}

//Activity:02 Inorder Traversal
void Inorder(bst* root){
    if(root != NULL){
        Inorder(root->left);
        cout<<root->data<<" ";
        Inorder(root->right);
    }
}

// Pre-Order Traversal
void Preorder(bst* root){
    if(root != NULL){
        cout<<root->data<<" ";
        Preorder(root->left);
        Preorder(root->right);
    }
}

// Post-Order Traversal
void Postorder(bst* root){
    if(root != NULL){
        Postorder(root->left);
        Postorder(root->right);
        cout<<root->data<<" ";
    }
} 




int main()
{
    return 0;
}
