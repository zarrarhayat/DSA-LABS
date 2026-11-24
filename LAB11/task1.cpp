// ============================================================================
// CS250 - Data Structures and Algorithms | Lab 11
// Task 1: Huffman Tree using a Binary Heap (array based)
// Name: Zarrar Hayat | CMS: 543233 | Class: BSDS-3A
// ============================================================================
#include <iostream>
#include <string>
using namespace std;

struct HuffNode {
    char myChar;
    int myFrequency;
    HuffNode *myLeft, *myRight;
    HuffNode(char c, int f, HuffNode *l, HuffNode *r)
        : myChar(c), myFrequency(f), myLeft(l), myRight(r) {}
};

// ---------- Min heap of HuffNode* stored in an array (slides 17 and 21) ----------
const int CAP = 100;
HuffNode *heap[CAP];      // heap[0] is the root (smallest frequency)
int n = 0;                // number of elements

void insert(HuffNode *item) {
    int i = n++;                                         // first free slot
    heap[i] = item;
    while (i > 0 &&
           heap[(i - 1) / 2]->myFrequency > heap[i]->myFrequency) {
        swap(heap[i], heap[(i - 1) / 2]);                // rise
        i = (i - 1) / 2;
    }
}

HuffNode *deleteRoot() {                                 // heap not empty
    HuffNode *root = heap[0];
    heap[0] = heap[--n];                                 // last to root
    int i = 0;
    while (true) {
        int l = 2 * i + 1, r = 2 * i + 2;
        int small = i;
        if (l < n && heap[l]->myFrequency < heap[small]->myFrequency) small = l;
        if (r < n && heap[r]->myFrequency < heap[small]->myFrequency) small = r;
        if (small == i) break;                           // in place
        swap(heap[i], heap[small]);                      // sink
        i = small;
    }
    return root;
}

// ---------- Huffman tree (slide 33) ----------
HuffNode *buildTree() {
    while (n > 1) {
        HuffNode *left = deleteRoot();
        HuffNode *right = deleteRoot();
        insert(new HuffNode('\0', left->myFrequency + right->myFrequency, left, right));
    }
    return heap[0];                                      // the root
}

bool isLeaf(HuffNode *node) {
    return node->myLeft == NULL && node->myRight == NULL;
}

// Preorder traversal: left adds 0, right adds 1; print the code at each leaf (slide 48)
void printCodes(HuffNode *node, string code) {
    if (node == NULL) return;
    if (isLeaf(node)) {
        if (code == "") code = "0";                      // only one character
        cout << node->myChar << ": " << code << endl;
        return;
    }
    printCodes(node->myLeft, code + "0");
    printCodes(node->myRight, code + "1");
}

void destroy(HuffNode *node) {
    if (node == NULL) return;
    destroy(node->myLeft);
    destroy(node->myRight);
    delete node;
}

int main() {
    string S = "abcdef";
    int f[] = {5, 9, 12, 13, 16, 45};
    int N = S.size();

    for (int i = 0; i < N; i++)
        insert(new HuffNode(S[i], f[i], NULL, NULL));

    HuffNode *root = buildTree();

    cout << "Huffman codes in preorder traversal:" << endl;
    printCodes(root, "");
    

    destroy(root);
    return 0;
}