#include <iostream>
#include <sstream>
using namespace std;
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = nullptr;
    }
};

Node* insert(Node* root, int value) {
    if (root == nullptr)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

void inorder(Node* root) {
    if (root != nullptr) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}
bool isIdentical(Node* root1, Node* root2) {
    if (root1 == nullptr && root2 == nullptr)
        return true;
    if (root1 == nullptr || root2 == nullptr)
        return false;
    return (root1->data == root2->data) &&
        isIdentical(root1->left, root2->left) &&
        isIdentical(root1->right, root2->right);
}

int main() {

    Node* root1 = nullptr;
    Node* root2 = nullptr;

    string input;
    int num;

    cout << "Enter elements for BST 1 (space-separated): ";
    getline(cin, input);

    stringstream ss1(input);
    while (ss1 >> num)
        root1 = insert(root1, num);

    cout << "Enter elements for BST 2 (space-separated): ";
    getline(cin, input);

    stringstream ss2(input);
    while (ss2 >> num)
        root2 = insert(root2, num);

    cout << "\nBST 1 (Inorder): ";
    inorder(root1);

    cout << "\nBST 2 (Inorder): ";
    inorder(root2);
    cout << "\n\nResult: ";
    if (isIdentical(root1, root2))
        cout << "The two BSTs are identical." << endl;
    else
        cout << "The two BSTs are NOT identical." << endl;

    return 0;
}