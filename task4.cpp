#include <iostream>
#include <string>
using namespace std;

// BST Node
struct BSTNode {
    int isbn;
    string title;
    BSTNode* left;
    BSTNode* right;

    BSTNode(int i, string t) {
        isbn = i;
        title = t;
        left = right = nullptr;
    }
};

// Linked List Node
struct ListNode {
    int isbn;
    string title;
    ListNode* next;

    ListNode(int i, string t) {
        isbn = i;
        title = t;
        next = nullptr;
    }
};

// Insert book into BST
BSTNode* insertBST(BSTNode* root, int isbn, string title) {
    if (root == nullptr)
        return new BSTNode(isbn, title);

    if (isbn < root->isbn)
        root->left = insertBST(root->left, isbn, title);
    else if (isbn > root->isbn)
        root->right = insertBST(root->right, isbn, title);

    return root;
}

// Recursive conversion using inorder traversal
void bstToLinkedList(BSTNode* root, ListNode*& head, ListNode*& tail) {
    if (root == nullptr)
        return;

    // Left subtree
    bstToLinkedList(root->left, head, tail);

    // Create new list node
    ListNode* newNode = new ListNode(root->isbn, root->title);

    if (head == nullptr) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        tail = newNode;
    }

    // Right subtree
    bstToLinkedList(root->right, head, tail);
}

// Print linked list
void printList(ListNode* head) {
    cout << "\nSorted Book Catalog:\n";
    while (head != nullptr) {
        cout << "ISBN: " << head->isbn
            << ", Title: " << head->title << endl;
        head = head->next;
    }
}

int main() {
    BSTNode* root = nullptr;

    int n;
    cout << "Enter number of books: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++) {
        int isbn;
        string title;

        cout << "\nEnter ISBN: ";
        cin >> isbn;
        cin.ignore();

        cout << "Enter Title: ";
        getline(cin, title);

        root = insertBST(root, isbn, title);
    }

    ListNode* head = nullptr;
    ListNode* tail = nullptr;

    // Convert BST to Linked List
    bstToLinkedList(root, head, tail);

    // Display catalog
    printList(head);

    return 0;
}