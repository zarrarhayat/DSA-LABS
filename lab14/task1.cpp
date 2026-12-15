#include <iostream>
using namespace std;

bool better(int a, int b, bool isMin) {
    return isMin ? a < b : a > b;
}

void heapifyDown(int arr[], int n, int i, bool isMin) {
    while (true) {
        int target = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n && better(arr[left], arr[target], isMin)) target = left;
        if (right < n && better(arr[right], arr[target], isMin)) target = right;
        if (target == i) break;
        int temp = arr[i];
        arr[i] = arr[target];
        arr[target] = temp;
        i = target;
    }
}

void buildHeap(int arr[], int n, bool isMin) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapifyDown(arr, n, i, isMin);
}

bool isHeap(int arr[], int n, bool isMin) {
    for (int i = 1; i < n; i++)
        if (better(arr[i], arr[(i - 1) / 2], isMin)) return false;
    return true;
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}

int main() {
    int n;
    cout << "Enter size of array: ";
    cin >> n;
    if (n <= 0) {
        cout << "Invalid size." << endl;
        return 1;
    }

    int* arr = new int[n];
    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    int choice;
    cout << "Choose heap type (1 = Min-Heap, 2 = Max-Heap): ";
    cin >> choice;
    while (choice != 1 && choice != 2) {
        cout << "Invalid choice, enter 1 or 2: ";
        cin >> choice;
    }
    bool isMin = (choice == 1);

    cout << "Original array: ";
    printArray(arr, n);

    buildHeap(arr, n, isMin);

    cout << (isMin ? "Min-Heap: " : "Max-Heap: ");
    printArray(arr, n);
    cout << (isHeap(arr, n, isMin) ? "Heap property verified" : "Heap property violated") << endl;

    delete[] arr;
    return 0;
}