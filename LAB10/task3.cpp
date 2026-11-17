#include <iostream>
#include <vector>
using namespace std;

// One microservice in the cost tree. The BST is ordered by monthlyCost.
struct Service {
    int serviceID;
    int monthlyCost;
    Service *left;
    Service *right;

    Service(int id, int cost) : serviceID(id), monthlyCost(cost), left(NULL), right(NULL) {}
};

class CostTree {
    Service *root;

    Service *insert(Service *node, int id, int cost);
    void destroy(Service *node);
    void inorder(Service *node) const;
    void printTree(Service *node, int depth) const;

    void printSelection(const vector<Service *> &nodes, const char *separator) const;

    // Part A helpers
    void extendPath(Service *node, int sum, int B, vector<Service *> &path, int &count) const;
    void startPaths(Service *node, int B, vector<Service *> &path, int &count) const;

    // Part B helper
    void pickNext(Service *node, int lastCost, int sum, int B, vector<Service *> &chosen, int &count) const;

public:
    CostTree() : root(NULL) {}
    ~CostTree() { destroy(root); }

    void insert(int id, int cost) { root = insert(root, id, cost); }
    void display() const;

    int findPaths(int B) const;   // Part A
    int findSubsets(int B) const; // Part B
};

Service *CostTree::insert(Service *node, int id, int cost) {
    if (node == NULL) return new Service(id, cost);
    if (cost < node->monthlyCost)
        node->left = insert(node->left, id, cost);
    else if (cost > node->monthlyCost)
        node->right = insert(node->right, id, cost);
    else
        cout << "Cost " << cost << " already exists, service " << id << " not inserted." << endl;
    return node;
}

void CostTree::destroy(Service *node) {
    if (node == NULL) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void CostTree::inorder(Service *node) const {
    if (node == NULL) return;
    inorder(node->left);
    cout << "S" << node->serviceID << "($" << node->monthlyCost << ") ";
    inorder(node->right);
}

// Prints the tree sideways: right subtree on top, root on the left edge
void CostTree::printTree(Service *node, int depth) const {
    if (node == NULL) return;
    printTree(node->right, depth + 1);
    for (int i = 0; i < depth; i++) cout << "        ";
    cout << "S" << node->serviceID << "($" << node->monthlyCost << ")" << endl;
    printTree(node->left, depth + 1);
}

void CostTree::display() const {
    cout << "Tree (rotated, root on the left):" << endl;
    printTree(root, 0);
    cout << "In-order: ";
    inorder(root);
    cout << endl;
}

void CostTree::printSelection(const vector<Service *> &nodes, const char *separator) const {
    for (size_t i = 0; i < nodes.size(); i++) {
        cout << "S" << nodes[i]->serviceID << "($" << nodes[i]->monthlyCost << ")";
        if (i + 1 < nodes.size()) cout << separator;
    }
    cout << endl;
}

// ---------- Part A: downward paths whose costs sum to B ----------
// Extends the current path with `node`, then tries both children.
void CostTree::extendPath(Service *node, int sum, int B, vector<Service *> &path, int &count) const {
    if (node == NULL) return;

    sum += node->monthlyCost;
    // Costs are positive, so once the path is over budget going deeper cannot help
    if (sum > B) return;

    path.push_back(node); // descend

    if (sum == B) {
        count++;
        cout << "  " << count << ". ";
        printSelection(path, " -> ");
    }

    extendPath(node->left, sum, B, path, count);
    extendPath(node->right, sum, B, path, count);

    path.pop_back(); // backtrack
}

// A path may start at any node, so every node gets a turn as the starting point.
void CostTree::startPaths(Service *node, int B, vector<Service *> &path, int &count) const {
    if (node == NULL) return;
    extendPath(node, 0, B, path, count);
    startPaths(node->left, B, path, count);
    startPaths(node->right, B, path, count);
}

int CostTree::findPaths(int B) const {
    vector<Service *> path;
    int count = 0;
    startPaths(root, B, path, count);
    return count;
}

// ---------- Part B: subsets of nodes (anywhere in the BST) that sum to B ----------
// Subsets are built in increasing order of cost so each one is generated once.
// This walk looks through the subtree at `node` for the next member, which must
// cost more than lastCost (the most recently chosen member).
void CostTree::pickNext(Service *node, int lastCost, int sum, int B, vector<Service *> &chosen, int &count) const {
    if (node == NULL) return;

    // BST property: this node and its whole left subtree are <= lastCost,
    // so the only possible candidates are on the right
    if (node->monthlyCost <= lastCost) {
        pickNext(node->right, lastCost, sum, B, chosen, count);
        return;
    }

    // Smaller candidates first
    pickNext(node->left, lastCost, sum, B, chosen, count);

    // Required pruning: everything in the right subtree costs more than this node,
    // so if this node already breaks the budget, nothing on the right can fit either
    if (sum + node->monthlyCost > B) return;

    chosen.push_back(node); // choose
    int newSum = sum + node->monthlyCost;
    if (newSum == B) {
        count++;
        cout << "  " << count << ". { ";
        for (size_t i = 0; i < chosen.size(); i++) {
            cout << "S" << chosen[i]->serviceID << "($" << chosen[i]->monthlyCost << ")";
            if (i + 1 < chosen.size()) cout << ", ";
        }
        cout << " }" << endl;
    } else {
        // look for further members that cost more than this one
        pickNext(root, node->monthlyCost, newSum, B, chosen, count);
    }
    chosen.pop_back(); // backtrack

    // Larger candidates
    pickNext(node->right, lastCost, sum, B, chosen, count);
}

int CostTree::findSubsets(int B) const {
    vector<Service *> chosen;
    int count = 0;
    pickNext(root, 0, 0, B, chosen, count);
    return count;
}

void audit(const CostTree &tree, int B) {
    cout << "\n===== Target budget B = $" << B << " =====" << endl;

    cout << "Part A - downward paths summing to " << B << ":" << endl;
    int paths = tree.findPaths(B);
    if (paths == 0) cout << "  No path found." << endl;
    cout << "  Total paths: " << paths << endl;

    cout << "Part B - subsets of services summing to " << B << ":" << endl;
    int subsets = tree.findSubsets(B);
    if (subsets == 0) cout << "  No subset found." << endl;
    cout << "  Total subsets: " << subsets << endl;
}

int main() {
    CostTree tree;

    int ids[] = {101, 102, 103, 104, 105, 106, 107, 108, 109};
    int costs[] = {50, 30, 70, 20, 40, 60, 80, 10, 90};
    for (int i = 0; i < 9; i++) tree.insert(ids[i], costs[i]);

    tree.display();

    audit(tree, 120); // paths from the root and from inner nodes
    audit(tree, 60);  // includes single-node and short paths
    audit(tree, 5);   // smaller than every service cost: nothing matches

    return 0;
}
