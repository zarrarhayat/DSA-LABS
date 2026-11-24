
#include <iostream>
using namespace std;

struct ListNode {
    int data;
    ListNode *next;
    ListNode(int d) : data(d), next(NULL) {}
};


const int CAP = 100;
ListNode *heap[CAP];     
int n = 0;                

void insert(ListNode *item) {
    int i = n++;                                         
    heap[i] = item;
    while (i > 0 && heap[(i - 1) / 2]->data > heap[i]->data) {
        swap(heap[i], heap[(i - 1) / 2]);                // rise
        i = (i - 1) / 2;
    }
}

ListNode *deleteRoot() {                                
    ListNode *root = heap[0];
    heap[0] = heap[--n];                              
    int i = 0;
    while (true) {
        int l = 2 * i + 1, r = 2 * i + 2;
        int small = i;
        if (l < n && heap[l]->data < heap[small]->data) small = l;
        if (r < n && heap[r]->data < heap[small]->data) small = r;
        if (small == i) break;                           // in place
        swap(heap[i], heap[small]);                      // sink
        i = small;
    }
    return root;
}

// ---------- Merge k sorted lists ----------
ListNode *mergeKLists(ListNode *lists[], int k) {
    for (int i = 0; i < k; i++)
        if (lists[i] != NULL)
            insert(lists[i]);                            // the head of every non-empty list

    ListNode dummy(0);                                   // start of the result
    ListNode *tail = &dummy;

    while (n > 0) {
        ListNode *smallest = deleteRoot();               // smallest of the current heads
        tail->next = smallest;                           // attach it to the result
        tail = smallest;
        if (smallest->next != NULL)
            insert(smallest->next);                      // that list's next node takes its place
    }
    tail->next = NULL;
    return dummy.next;
}

// ---------- Helpers ----------
ListNode *buildList(int values[], int size) {
    ListNode *head = NULL, *tail = NULL;
    for (int i = 0; i < size; i++) {
        ListNode *node = new ListNode(values[i]);
        if (head == NULL) head = tail = node;
        else { tail->next = node; tail = node; }
    }
    return head;
}

void printList(ListNode *head) {
    while (head != NULL) {
        cout << head->data;
        if (head->next != NULL) cout << " -> ";
        head = head->next;
    }
    cout << endl;
}

void destroyList(ListNode *head) {
    while (head != NULL) {
        ListNode *t = head;
        head = head->next;
        delete t;
    }
}

int main() {
    int a[] = {1, 4, 5};
    int b[] = {1, 3, 4};
    int c[] = {2, 6};

    const int k = 3;
    ListNode *lists[k];
    lists[0] = buildList(a, 3);
    lists[1] = buildList(b, 3);
    lists[2] = buildList(c, 2);

    cout << "Input lists:" << endl;
    for (int i = 0; i < k; i++) printList(lists[i]);

    ListNode *merged = mergeKLists(lists, k);
    cout << "Merged list:" << endl;
    printList(merged);

    destroyList(merged);
    return 0;
}