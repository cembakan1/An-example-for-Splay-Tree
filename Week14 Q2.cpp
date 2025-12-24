#include <iostream>
#include <string>

using namespace std;

struct Package {
    int trackingNumber;
    int priorityScore;
    string customerName;
};

struct SplayNode {
    Package data;
    SplayNode* left, * right;
    SplayNode(Package p) : data(p), left(nullptr), right(nullptr) {}
};

class SplayTree {
public:
    SplayNode* root;
    SplayTree() : root(nullptr) {}

    SplayNode* rightRotate(SplayNode* x) {
        SplayNode* y = x->left;
        x->left = y->right;
        y->right = x;
        return y;
    }

    SplayNode* leftRotate(SplayNode* x) {
        SplayNode* y = x->right;
        x->right = y->left;
        y->left = x;
        return y;
    }

    SplayNode* splay(SplayNode* root, int key) {
        if (!root || root->data.trackingNumber == key)
            return root;

        if (key < root->data.trackingNumber) {
            if (!root->left) return root;

            if (key < root->left->data.trackingNumber) {
                root->left->left = splay(root->left->left, key);
                root = rightRotate(root);
            }
            else if (key > root->left->data.trackingNumber) {
                root->left->right = splay(root->left->right, key);
                if (root->left->right)
                    root->left = leftRotate(root->left);
            }

            if (root->left)
                return rightRotate(root);
            else
                return root;
        }
        else {
            if (!root->right) return root;
            if (key > root->right->data.trackingNumber) {
                root->right->right = splay(root->right->right, key);
                root = leftRotate(root);
            }
            else if (key < root->right->data.trackingNumber) {
                root->right->left = splay(root->right->left, key);
                if (root->right->left)
                    root->right = rightRotate(root->right);
            }

            if (root->right)
                return leftRotate(root);
            else
                return root;
        }
    }

    void insert(Package p) {
        if (!root) {
            root = new SplayNode(p);
            return;
        }

        root = splay(root, p.trackingNumber);

        if (root->data.trackingNumber == p.trackingNumber) return;

        SplayNode* newNode = new SplayNode(p);
        if (p.trackingNumber < root->data.trackingNumber) {
            newNode->right = root;
            newNode->left = root->left;
            root->left = nullptr;
        }
        else {
            newNode->left = root;
            newNode->right = root->right;
            root->right = nullptr;
        }
        root = newNode;
    }

    SplayNode* search(int key) {
        root = splay(root, key);
        if (root && root->data.trackingNumber == key) {
            cout << "Found: " << root->data.customerName << endl;
            return root;
        }
        cout << "Not Found" << endl;
        return nullptr;
    }

    void preOrder(SplayNode* root) {
        if (!root) return;
        cout << root->data.trackingNumber << " ";
        preOrder(root->left);
        preOrder(root->right);
    }

    void inOrder(SplayNode* root) {
        if (!root) return;
        inOrder(root->left);
        cout << root->data.trackingNumber << " ";
        inOrder(root->right);
    }

    void postOrder(SplayNode* root) {
        if (!root) return;
        postOrder(root->left);
        postOrder(root->right);
        cout << root->data.trackingNumber << " ";
    }
};

int main() {
    SplayTree st;
    Package inputs[] = {
        {1203, 90, "Ayse"}, {1401, 30, "Mehmet"}, {1100, 70, "Elif"},
        {1802, 95, "Can"}, {1250, 70, "Zeynep"}, {1500, 10, "Ali"}, {1350, 85, "Deniz"}
    };
    cout << "Inserting elements" << endl;
    for (auto p : inputs) {
        st.insert(p);
    }
    cout << "Root after insertions: " << st.root->data.trackingNumber << endl;
    cout << "\nPreOrder: "; st.preOrder(st.root); cout << endl;
    cout << "InOrder:  "; st.inOrder(st.root); cout << endl;
    cout << "PostOrder: "; st.postOrder(st.root); cout << endl;
    cout << "\nSearching for 1100(Elif)" << endl;
    st.search(1100);
    cout << "New Root after search: " << st.root->data.trackingNumber << endl;

    return 0;
}