#include <iostream>
using namespace std;

bool comesBefore(int a, int b, bool ascending) {
    return ascending ? a < b : a > b;
}

void sortColumns(int** mat, int rows, int cols, int sortRow, bool ascending) {
    int* order = new int[cols];
    for (int j = 0; j < cols; j++) order[j] = j;

    for (int i = 1; i < cols; i++) {
        int key = order[i];
        int j = i - 1;
        while (j >= 0 && comesBefore(mat[sortRow][key], mat[sortRow][order[j]], ascending)) {
            order[j + 1] = order[j];
            j--;
        }
        order[j + 1] = key;
    }

    int* temp = new int[cols];
    for (int r = 0; r < rows; r++) {
        for (int j = 0; j < cols; j++) temp[j] = mat[r][order[j]];
        for (int j = 0; j < cols; j++) mat[r][j] = temp[j];
    }

    delete[] temp;
    delete[] order;
}

void printMatrix(int** mat, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) cout << mat[i][j] << "\t";
        cout << endl;
    }
}

int main() {
    int rows, cols;
    cout << "Enter number of rows and columns: ";
    cin >> rows >> cols;
    if (rows <= 0 || cols <= 0) {
        cout << "Invalid dimensions." << endl;
        return 1;
    }

    int** mat = new int*[rows];
    for (int i = 0; i < rows; i++) mat[i] = new int[cols];

    cout << "Enter the elements:" << endl;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) cin >> mat[i][j];

    int sortRow;
    cout << "Enter row index to sort by (0 to " << rows - 1 << "): ";
    cin >> sortRow;
    while (sortRow < 0 || sortRow >= rows) {
        cout << "Invalid row index, enter again: ";
        cin >> sortRow;
    }

    int order;
    cout << "Enter sorting order (1 = Ascending, 2 = Descending): ";
    cin >> order;
    while (order != 1 && order != 2) {
        cout << "Invalid choice, enter 1 or 2: ";
        cin >> order;
    }

    cout << endl << "Original array:" << endl;
    printMatrix(mat, rows, cols);

    sortColumns(mat, rows, cols, sortRow, order == 1);

    cout << endl << "Array after sorting columns by row " << sortRow << ":" << endl;
    printMatrix(mat, rows, cols);

    for (int i = 0; i < rows; i++) delete[] mat[i];
    delete[] mat;
    return 0;
}