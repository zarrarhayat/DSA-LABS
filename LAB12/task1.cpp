#include <iostream>
using namespace std;

struct Node {
    int key;
    int height;
    Node* left;
    Node* right;
    Node(int k) : key(k), height(1), left(NULL), right(NULL) {}
};

class AVLTree {
private:
    Node* root;

    int height(Node* n) { return n ? n->height : 0; }
    int maxOf(int a, int b) { return a > b ? a : b; }
    int balance(Node* n) { return n ? height(n->left) - height(n->right) : 0; }
    void update(Node* n) { n->height = 1 + maxOf(height(n->left), height(n->right)); }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        update(y);
        update(x);
        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        update(x);
        update(y);
        return y;
    }

    // rotate only if the node is unbalanced
    Node* rebalance(Node* n) {
        update(n);
        int b = balance(n);
        if (b > 1) {
            if (balance(n->left) < 0) {
                cout << "Rebalancing at " << n->key << ": LR rotation" << endl;
                n->left = rotateLeft(n->left);
            } else {
                cout << "Rebalancing at " << n->key << ": LL rotation" << endl;
            }
            return rotateRight(n);
        }
        if (b < -1) {
            if (balance(n->right) > 0) {
                cout << "Rebalancing at " << n->key << ": RL rotation" << endl;
                n->right = rotateRight(n->right);
            } else {
                cout << "Rebalancing at " << n->key << ": RR rotation" << endl;
            }
            return rotateLeft(n);
        }
        return n;
    }

    Node* insert(Node* n, int key) {
        if (n == NULL) return new Node(key);
        if (key < n->key) n->left = insert(n->left, key);
        else n->right = insert(n->right, key);
        return rebalance(n);
    }

    Node* remove(Node* n, int key) {
        if (n == NULL) return NULL;
        if (key < n->key) n->left = remove(n->left, key);
        else if (key > n->key) n->right = remove(n->right, key);
        else {
            if (n->left == NULL || n->right == NULL) {
                Node* child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
            Node* s = n->right;
            while (s->left) s = s->left;
            n->key = s->key;
            n->right = remove(n->right, s->key);
        }
        return rebalance(n);
    }

    void largest(Node* n, int k, int& count, int out[]) {
        if (n == NULL || count == k) return;
        largest(n->right, k, count, out);
        if (count < k) out[count++] = n->key;
        largest(n->left, k, count, out);
    }

    void smallest(Node* n, int k, int& count, int out[]) {
        if (n == NULL || count == k) return;
        smallest(n->left, k, count, out);
        if (count < k) out[count++] = n->key;
        smallest(n->right, k, count, out);
    }

    void print(Node* n, int space) {
        if (n == NULL) return;
        print(n->right, space + 6);
        for (int i = 0; i < space; i++) cout << " ";
        cout << n->key << "(h=" << n->height << ")" << endl;
        print(n->left, space + 6);
    }

    void destroy(Node* n) {
        if (n == NULL) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    AVLTree() : root(NULL) {}
    ~AVLTree() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    void remove(int key) { root = remove(root, key); }

    // criterion: 1 = maximum, 2 = minimum, 3 = sum (of k largest)
    int topK(int k, int criterion, int out[]) {
        int count = 0;
        if (criterion == 2) smallest(root, k, count, out);
        else largest(root, k, count, out);
        return count;
    }

    void printTree() {
        if (root == NULL) cout << "(empty tree)" << endl;
        else print(root, 0);
        cout << "----------------------------" << endl;
    }
};

int main() {
    AVLTree tree;
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        tree.insert(x);
        cout << "Tree after inserting " << x << ":" << endl;
        tree.printTree();
    }

    int criterion, k;
    cout << "Choose criterion (1 = Maximum, 2 = Minimum, 3 = Sum): ";
    cin >> criterion;
    cout << "Enter k: ";
    cin >> k;
    if (k < 0) k = 0;

    int* top = new int[k > 0 ? k : 1];
    int found = tree.topK(k, criterion, top);

    cout << "Top " << found << " elements: ";
    long sum = 0;
    for (int i = 0; i < found; i++) {
        cout << top[i] << " ";
        sum += top[i];
    }
    cout << endl;
    if (criterion == 3) cout << "Sum of top " << found << " elements: " << sum << endl;

    cout << endl << "Deleting top " << found << " elements" << endl;
    for (int i = 0; i < found; i++) {
        tree.remove(top[i]);
        cout << "Tree after deleting " << top[i] << ":" << endl;
        tree.printTree();
    }

    delete[] top;
    return 0;
} 