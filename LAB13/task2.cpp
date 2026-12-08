#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

struct Student {
    string name;
    int marks;
};

struct Result {
    int comparisons;
    int swaps;
};

void swapStudents(Student& a, Student& b) {
    Student t = a;
    a = b;
    b = t;
}

void display(Student s[], int n) {
    for (int i = 0; i < n; i++)
        cout << i + 1 << ". " << s[i].name << " - " << s[i].marks << endl;
}

void copyList(Student from[], Student to[], int n) {
    for (int i = 0; i < n; i++) to[i] = from[i];
}

Result bubbleSort(Student s[], int n) {
    Result r;
    r.comparisons = 0;
    r.swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            r.comparisons++;
            if (s[j].marks < s[j + 1].marks) {
                swapStudents(s[j], s[j + 1]);
                r.swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    return r;
}

Result selectionSort(Student s[], int n) {
    Result r;
    r.comparisons = 0;
    r.swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;
        for (int j = i + 1; j < n; j++) {
            r.comparisons++;
            if (s[j].marks > s[maxIndex].marks) maxIndex = j;
        }
        if (maxIndex != i) {
            swapStudents(s[i], s[maxIndex]);
            r.swaps++;
        }
    }
    return r;
}

Result insertionSort(Student s[], int n) {
    Result r;
    r.comparisons = 0;
    r.swaps = 0;
    for (int i = 1; i < n; i++) {
        int j = i;
        while (j > 0) {
            r.comparisons++;
            if (s[j].marks > s[j - 1].marks) {
                swapStudents(s[j], s[j - 1]);
                r.swaps++;
                j--;
            } else {
                break;
            }
        }
    }
    return r;
}

void report(const char* title, Student s[], int n, Result r) {
    cout << endl << title << " (descending order)" << endl;
    display(s, n);
    cout << "Comparisons: " << r.comparisons << endl;
    cout << "Swaps: " << r.swaps << endl;
}

int main() {
    Student original[MAX];
    int n;
    cout << "Enter number of students: ";
    cin >> n;
    if (n < 1 || n > MAX) {
        cout << "Invalid number of students." << endl;
        return 1;
    }

    for (int i = 0; i < n; i++) {
        cout << "Enter name and marks of student " << i + 1 << ": ";
        cin >> original[i].name >> original[i].marks;
    }

    cout << endl << "Original list" << endl;
    display(original, n);

    Student a[MAX], b[MAX], c[MAX];
    copyList(original, a, n);
    copyList(original, b, n);
    copyList(original, c, n);

    Result rb = bubbleSort(a, n);
    Result rs = selectionSort(b, n);
    Result ri = insertionSort(c, n);

    report("Bubble Sort", a, n, rb);
    report("Selection Sort", b, n, rs);
    report("Insertion Sort", c, n, ri);

    cout << endl << "Conclusion" << endl;

    const char* names[3] = {"Bubble Sort", "Selection Sort", "Insertion Sort"};
    int swaps[3] = {rb.swaps, rs.swaps, ri.swaps};
    int comps[3] = {rb.comparisons, rs.comparisons, ri.comparisons};

    int minSwap = swaps[0], maxComp = comps[0];
    for (int i = 1; i < 3; i++) {
        if (swaps[i] < minSwap) minSwap = swaps[i];
        if (comps[i] > maxComp) maxComp = comps[i];
    }

    cout << "Least swaps (" << minSwap << "): ";
    for (int i = 0; i < 3; i++)
        if (swaps[i] == minSwap) cout << names[i] << "  ";
    cout << endl;

    cout << "Most comparisons (" << maxComp << "): ";
    for (int i = 0; i < 3; i++)
        if (comps[i] == maxComp) cout << names[i] << "  ";
    cout << endl;
    cout << "For small N, Insertion Sort is preferred: it is simple, in-place, and does few comparisons on nearly sorted data." << endl;

    return 0;
}