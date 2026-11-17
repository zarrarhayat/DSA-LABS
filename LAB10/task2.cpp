#include <iostream>
using namespace std;

const int MAX = 100;

// One atomic operation, e.g. +3, *2, -5, /2
struct Operation {
    char symbol;
    int operand;

    Operation() : symbol('+'), operand(0) {}
    Operation(char s, int v) : symbol(s), operand(v) {}

    // Applies the operation to x. Division is integer division.
    int apply(int x) const {
        if (symbol == '+') return x + operand;
        if (symbol == '-') return x - operand;
        if (symbol == '*') return x * operand;
        return x / operand;
    }
};

// ---------- Explicit Operation Stack ----------
class OperationStack {
    Operation arr[MAX];
    int topIndex;

public:
    OperationStack() : topIndex(-1) {}

    bool isEmpty() const { return topIndex == -1; }
    bool isFull() const { return topIndex == MAX - 1; }
    int size() const { return topIndex + 1; }

    void push(Operation op) {
        if (isFull()) {
            cout << "Stack overflow" << endl;
            return;
        }
        arr[++topIndex] = op;
    }

    Operation pop() {
        if (isEmpty()) {
            cout << "Stack underflow" << endl;
            return Operation();
        }
        return arr[topIndex--];
    }

    // Prints the macro from the first operation (bottom) to the last one (top),
    // replaying the value after each step.
    void printSequence(int start) const {
        int value = start;
        cout << value;
        for (int i = 0; i <= topIndex; i++) {
            value = arr[i].apply(value);
            cout << " --(" << arr[i].symbol << arr[i].operand << ")--> " << value;
        }
        cout << endl;
    }
};

// ---------- Backtracking ----------
// current : value after applying everything on the stack to S
// Explores every sequence of at most K operations and prints the ones ending on T.
void synthesize(int current, int S, int T, int K, int L,
                const Operation ops[], int numOps,
                OperationStack &history, int &solutions) {
    if (current == T) {
        solutions++;
        cout << "  " << solutions << ". [" << history.size() << " ops] ";
        history.printSequence(S);
    }

    if (history.size() == K) return; // operation budget used up

    for (int i = 0; i < numOps; i++) {
        if (ops[i].symbol == '/' && ops[i].operand == 0) continue; // never divide by zero

        int next = ops[i].apply(current);

        // Pruning: the intermediate value may not go negative or past the overflow bound
        if (next < 0 || next > L) continue;

        history.push(ops[i]);                                         // do
        synthesize(next, S, T, K, L, ops, numOps, history, solutions); // explore
        history.pop();                                                // undo
    }
}

void runScenario(const char *title, int S, int T, int K, int L, const Operation ops[], int numOps) {
    cout << "===== " << title << " =====" << endl;
    cout << "S = " << S << ", T = " << T << ", K = " << K << ", L = " << L << endl;
    cout << "Allowed operations: ";
    for (int i = 0; i < numOps; i++) cout << ops[i].symbol << ops[i].operand << " ";
    cout << endl;

    OperationStack history;
    int solutions = 0;
    cout << "Valid sequences:" << endl;
    synthesize(S, S, T, K, L, ops, numOps, history, solutions);

    if (solutions == 0)
        cout << "  No sequence of at most " << K << " operations transforms " << S << " into " << T << "." << endl;
    else
        cout << "Total sequences found: " << solutions << endl;
    cout << endl;
}

int main() {
    Operation ops[] = {Operation('+', 3), Operation('*', 2), Operation('-', 5), Operation('/', 2)};
    int numOps = 4;

    // Scenario 1: several macros reach the target
    runScenario("Scenario 1", 2, 20, 4, 50, ops, numOps);

    // Scenario 2: a wide overflow bound lets macros overshoot the target and come back
    runScenario("Scenario 2", 4, 11, 4, 50, ops, numOps);

    // Scenario 3: same problem with a tight overflow bound, which cuts off the overshooting macros
    runScenario("Scenario 3", 4, 11, 4, 12, ops, numOps);

    // Scenario 4: target cannot be reached within the budget
    runScenario("Scenario 4", 1, 100, 3, 200, ops, numOps);

    return 0;
}
