#include<iostream>
using namespace std;
class Node {
public:
    int data;
    Node* right;
    Node* left;
    Node(int data) {
        this->data = data;
        this->right = nullptr;
        this->left = nullptr;
    }
};
class Tree {
private:
    Node* root;
public:
    Tree() {
        root = nullptr;  
    }
    Node* insert(Node* root, int data) {
        if (root == nullptr) {
            return new Node(data);
        }
        if (data > root->data) {
            root->right = insert(root->right, data);
        }
        else {
            root->left = insert(root->left, data);
        }
        return root;
    }
    void inorder(Node* root) {
        if (root == nullptr) return;
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
    void preorder(Node* root) {
        if (root == nullptr) return;
        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    }
    void postorder(Node* root) {
        if (root == nullptr) return;
        postorder(root->left);
        postorder(root->right);
        cout << root->data << " ";
    }
    Node* min_nod(Node* root) {
        if (root == nullptr) return nullptr;
        while (root->left != nullptr) {
            root = root->left;
        }
        return root;
    }
    Node* max_nod(Node* root) {
        if (root == nullptr) return nullptr;
        while (root->right != nullptr) {
            root = root->right;
        }
        return root;
    }
    bool search(Node* root, int key) {
        if (root == nullptr) {
            return false;   
        }
        if (root->data == key) {
            return true;
        }
        if (key < root->data) {
            return search(root->left, key);
        }
        else {
            return search(root->right, key);
        }
    }
    Node* deletenode(Node* root, int key) {
        if (root == nullptr) {
            return nullptr;   
        }
        if (key < root->data) {
            root->left = deletenode(root->left, key);
        }
        else if (key > root->data) {
            root->right = deletenode(root->right, key);
        }
        else {
            if (root->left == nullptr) {
                Node* temp = root->right;
                delete root;
                return temp;
            }
            else if (root->right == nullptr) {
                Node* temp = root->left;
                delete root;
                return temp;
            }
            Node* temp = min_nod(root->right);
            root->data = temp->data;
            root->right = deletenode(root->right, temp->data);
        }
        return root;
    }
    void insert(int data) {
        root = insert(root, data);
    }

    void showInorder() {
        inorder(root);
        cout << endl;
    }

    void showPreorder() {
        preorder(root);
        cout << endl;
    }

    void showPostorder() {
        postorder(root);
        cout << endl;
    }

    bool search(int key) {
        return search(root, key);
    }

    void deleteValue(int key) {
        root = deletenode(root, key);
    }

    int minValue() {
        Node* temp = min_nod(root);
        return temp ? temp->data : -1;
    }

    int maxValue() {
        Node* temp = max_nod(root);
        return temp ? temp->data : -1;
    }
};
int main() {
    Tree t;
    t.insert(50);
    t.insert(25);
    t.insert(16);
    t.insert(30);
    t.insert(60);
    cout << "Inorder: ";
    t.showInorder();
    cout << "Preorder: ";
    t.showPreorder();
    cout << "Postorder: ";
    t.showPostorder();
    cout << "Min: " << t.minValue() << endl;
    cout << "Max: " << t.maxValue() << endl;
    cout << "Search 25: " << t.search(25) << endl;
    t.deleteValue(25);
    cout << "After delete: ";
    t.showInorder();
    return 0;
}