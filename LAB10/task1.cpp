#include <iostream>
#include <vector>
using namespace std;

// ---------- Singly Linked List of containers (the loading dock) ----------
struct Container {
    int id;
    int weight;
    Container *next;

    Container(int i, int w) : id(i), weight(w), next(NULL) {}
};

class Dock {
    Container *head;
    Container *tail;

public:
    Dock() : head(NULL), tail(NULL) {}

    ~Dock() {
        while (head != NULL) {
            Container *temp = head;
            head = head->next;
            delete temp;
        }
    }

    void addContainer(int id, int weight) {
        Container *c = new Container(id, weight);
        if (head == NULL) {
            head = tail = c;
        } else {
            tail->next = c;
            tail = c;
        }
    }

    Container *getHead() const { return head; }

    int totalWeight() const {
        int sum = 0;
        for (Container *c = head; c != NULL; c = c->next) sum += c->weight;
        return sum;
    }

    void print() const {
        for (Container *c = head; c != NULL; c = c->next) {
            cout << "[C" << c->id << ": " << c->weight << "t]";
            if (c->next != NULL) cout << " -> ";
        }
        cout << endl;
    }
};

// ---------- Truck and a linked Queue of trucks ----------
struct Truck {
    int id;
    int capacity;
    int remaining;
    vector<int> loaded; // container ids currently on this truck

    Truck(int i, int c) : id(i), capacity(c), remaining(c) {}
};

class TruckQueue {
    struct QNode {
        Truck *truck;
        QNode *next;
        QNode(Truck *t) : truck(t), next(NULL) {}
    };

    QNode *frontNode;
    QNode *rearNode;
    int count;

public:
    TruckQueue() : frontNode(NULL), rearNode(NULL), count(0) {}

    ~TruckQueue() {
        while (!isEmpty()) delete dequeue();
    }

    bool isEmpty() const { return frontNode == NULL; }
    int size() const { return count; }

    void enqueue(Truck *t) {
        QNode *n = new QNode(t);
        if (rearNode == NULL) {
            frontNode = rearNode = n;
        } else {
            rearNode->next = n;
            rearNode = n;
        }
        count++;
    }

    Truck *dequeue() {
        if (isEmpty()) return NULL;
        QNode *n = frontNode;
        Truck *t = n->truck;
        frontNode = frontNode->next;
        if (frontNode == NULL) rearNode = NULL;
        delete n;
        count--;
        return t;
    }
};

// ---------- Backtracking ----------
// current         : container (list node) we are trying to place now
// remainingWeight : weight of current + everything after it in the list
// remainingCap    : free capacity summed over all trucks in the queue
//
// Every truck is looked at by dequeuing it from the front and enqueuing it
// at the back, so after a full rotation the queue is in its original order.
bool loadContainers(Container *current, TruckQueue &trucks, int remainingWeight, int remainingCap) {
    if (current == NULL) return true; // every container has a truck

    // Pruning 2: what is left on the dock can never fit in what is left on the trucks
    if (remainingWeight > remainingCap) return false;

    bool found = false;
    bool triedEmptyTruck = false;
    int n = trucks.size();

    for (int i = 0; i < n; i++) {
        Truck *t = trucks.dequeue();
        trucks.enqueue(t);

        if (found) continue; // just finish the rotation to restore queue order

        // Pruning 1: this truck cannot fit the current container
        if (t->remaining < current->weight) continue;

        // Trucks are identical, so trying a second empty truck repeats the same branch
        if (t->loaded.empty()) {
            if (triedEmptyTruck) continue;
            triedEmptyTruck = true;
        }

        // choose
        t->loaded.push_back(current->id);
        t->remaining -= current->weight;

        if (loadContainers(current->next, trucks,
                           remainingWeight - current->weight,
                           remainingCap - current->weight)) {
            found = true;
        } else {
            // backtrack: take the container off this truck again
            t->remaining += current->weight;
            t->loaded.pop_back();
        }
    }
    return found;
}

void runScenario(const char *title, int ids[], int weights[], int numContainers, int numTrucks, int capacity) {
    cout << "===== " << title << " =====" << endl;

    Dock dock;
    for (int i = 0; i < numContainers; i++) dock.addContainer(ids[i], weights[i]);

    TruckQueue trucks;
    for (int i = 1; i <= numTrucks; i++) trucks.enqueue(new Truck(i, capacity));

    cout << "Dock: ";
    dock.print();
    cout << "Trucks in queue: " << numTrucks << ", capacity C = " << capacity << "t each" << endl;

    int totalWeight = dock.totalWeight();
    if (loadContainers(dock.getHead(), trucks, totalWeight, numTrucks * capacity)) {
        cout << "All containers loaded:" << endl;
        int n = trucks.size();
        for (int i = 0; i < n; i++) {
            Truck *t = trucks.dequeue();
            cout << "  Truck " << t->id << " (" << t->capacity - t->remaining << "/" << t->capacity << "t): ";
            if (t->loaded.empty()) cout << "empty";
            for (size_t j = 0; j < t->loaded.size(); j++) {
                cout << "C" << t->loaded[j];
                if (j + 1 < t->loaded.size()) cout << ", ";
            }
            cout << endl;
            trucks.enqueue(t);
        }
    } else {
        cout << "Insufficient truck capacity." << endl;
    }
    cout << endl;
}

int main() {
    // Scenario 1: fits, but only if the search backtracks
    // (putting C101 and C102 on the same truck leads to a dead end)
    int ids1[] = {101, 102, 103, 104, 105, 106};
    int weights1[] = {4, 5, 6, 5, 6, 4};
    runScenario("Scenario 1", ids1, weights1, 6, 3, 10);

    // Scenario 2: total weight (28t) is more than total capacity (20t) -> pruned at once
    int ids2[] = {201, 202, 203, 204};
    int weights2[] = {7, 7, 7, 7};
    runScenario("Scenario 2", ids2, weights2, 4, 2, 10);

    // Scenario 3: total weight (18t) fits in total capacity (20t),
    // but no arrangement of 6t containers works with 10t trucks
    int ids3[] = {301, 302, 303};
    int weights3[] = {6, 6, 6};
    runScenario("Scenario 3", ids3, weights3, 3, 2, 10);

    // Scenario 4: a single container heavier than any truck
    int ids4[] = {401, 402};
    int weights4[] = {3, 12};
    runScenario("Scenario 4", ids4, weights4, 2, 3, 10);

    return 0;
}
