
#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int data;
    int height;
    Node* left;
    Node* right;
};

// Tao node
Node* createNode(int x) {
    Node* p = new Node;
    p->data = x;
    p->height = 1;
    p->left = NULL;
    p->right = NULL;
    return p;
}

// Lay chieu cao
int height(Node* p) {
    if (p == NULL)
        return 0;
    return p->height;
}

// Tinh he so can bang
int getBalance(Node* p) {
    if (p == NULL)
        return 0;
    return height(p->left) - height(p->right);
}

// Xoay phai
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));

    return x;
}

// Xoay trai
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));

    return y;
}

// THEM NODE
Node* insertNode(Node* root, int x) {
    if (root == NULL)
        return createNode(x);

    if (x < root->data)
        root->left = insertNode(root->left, x);
    else if (x > root->data)
        root->right = insertNode(root->right, x);
    else
        return root;

    root->height = 1 + max(height(root->left), height(root->right));

    int balance = getBalance(root);

    // LL
    if (balance > 1 && x < root->left->data)
        return rotateRight(root);

    // RR
    if (balance < -1 && x > root->right->data)
        return rotateLeft(root);

    // LR
    if (balance > 1 && x > root->left->data) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    // RL
    if (balance < -1 && x < root->right->data) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

// Tim node nho nhat ben phai
Node* minValueNode(Node* root) {
    Node* p = root;
    while (p->left != NULL)
        p = p->left;
    return p;
}

// XOA NODE
Node* deleteNode(Node* root, int x) {
    if (root == NULL)
        return root;

    if (x < root->data)
        root->left = deleteNode(root->left, x);

    else if (x > root->data)
        root->right = deleteNode(root->right, x);

    else {
        // Node co 0 hoac 1 con
        if (root->left == NULL || root->right == NULL) {
            Node* temp = root->left ? root->left : root->right;

            if (temp == NULL) {
                delete root;
                return NULL;
            }
            else {
                Node* old = root;
                root = temp;
                delete old;
            }
        }
        // Node co 2 con
        else {
            Node* temp = minValueNode(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }
    }

    if (root == NULL)
        return root;

    root->height = 1 + max(height(root->left), height(root->right));

    int balance = getBalance(root);

    // LL
    if (balance > 1 && getBalance(root->left) >= 0)
        return rotateRight(root);

    // LR
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    // RR
    if (balance < -1 && getBalance(root->right) <= 0)
        return rotateLeft(root);

    // RL
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

// Duyet LNR de kiem tra
void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

// Giai phong bo nho
void freeTree(Node* root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        delete root;
    }
}

int main() {
    Node* root = NULL;
    int choice, x;

    do {
        cout << "\n===== CAY AVL =====\n";
        cout << "1. Them node\n";
        cout << "2. Xoa node\n";
        cout << "3. Hien thi cay (LNR)\n";
        cout << "0. Thoat\n";
        cout << "Nhap lua chon: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Nhap gia tri can them: ";
                cin >> x;
                root = insertNode(root, x);
                break;

            case 2:
                cout << "Nhap gia tri can xoa: ";
                cin >> x;
                root = deleteNode(root, x);
                break;

            case 3:
                cout << "Cay AVL: ";
                inorder(root);
                cout << endl;
                break;

            case 0:
                cout << "Thoat chuong trinh!";
                break;

            default:
                cout << "Lua chon khong hop le!";
        }

    } while (choice != 0);

    freeTree(root);
    return 0;
}

