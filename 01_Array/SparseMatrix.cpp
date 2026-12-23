#include <iostream>
#include <cstdlib>
using namespace std;

class SparseMatrix;

class Term {
    friend class SparseMatrix;
    friend istream& operator >>(istream& is, SparseMatrix& sm);
    friend ostream& operator <<(ostream& os, SparseMatrix& sm);
private:
    int row, col, val;
};

class SparseMatrix {
private:
    int rows, cols, terms;        // terms : number of nonzero terms
    long long capacity;           // capacity : maximum size of termArr
    Term* termArr;
public:
    SparseMatrix(int r, int c, int t) {
        rows = r;
        cols = c;
        terms = t;
        capacity = terms;
        termArr = new Term[terms];
    }
    SparseMatrix(SparseMatrix& src) {   // copy constructor
        rows = src.rows;
        cols = src.cols;
        terms = src.terms;
        termArr = new Term[terms];
        for(int i = 0; i < terms; i++) termArr[i] = src.termArr[i];
    }
    ~SparseMatrix() { delete[] termArr; }

    // void newTerm(int r, int c, int n) {
    //     if(terms == rows * cols) { cout << "ERROR: The number of nonzero terms is already full\n"; exit(1); }

    //     if(terms == capacity) {
    //         Term* temp = termArr;
    //         if(2*capacity > rows * cols) capacity = rows * cols;    // capacity is limited to the size of the matrix
    //         else capacity *= 2;
    //         termArr = new Term[capacity];

    //         for(int i = 0; i < terms; i++) termArr[i] = temp[i];
    //         delete[] temp;
    //     }

    //     termArr[terms].row = r;
    //     termArr[terms].col = c;
    //     termArr[terms++].val = n;
    // }
    SparseMatrix transpose() {  // Time Complexity : O(mn)
        SparseMatrix a(rows, cols, terms);
        if(terms > 0) {
            int cur = 0;
            for(int c = 0; c < cols; c++) { // termArr should be sorted by row
                for(int i = 0; i < terms; i++) {
                    if(termArr[i].col == c) {
                        a.termArr[cur].row = c;
                        a.termArr[cur].col = termArr[i].row;
                        a.termArr[cur++].val = termArr[i].val;
                    }
                }
            }
        }
        return a;
    }
    // SparseMatrix fastTranspose() {   // Time Complexity : O(m+n)

    // }

    // SparseMatrix operator +(const SparseMatrix& src) {
    //     if(rows != src.rows || cols != src.cols) { cout << "ERROR: Cannot add two matrices with different sizes\n"; exit(1); }
    //     SparseMatrix c(rows, cols, 0);
    //     int aPos = 0, bPos = 0;

    //     while(aPos < terms && bPos < terms) {
    //         if(termArr[aPos].row == src.termArr[bPos].row) {
    //             if(termArr[aPos].col == src.termArr[bPos].col) {

    //             }
    //             else if(termArr[aPos].col > src.termArr[bPos].col) {

    //             }
    //             else {

    //             }
    //         }
    //         else if(termArr[aPos].row > src.termArr[bPos].row) {

    //         }
    //         else {

    //         }
    //     }

    //     return c;
    // }
    SparseMatrix& operator =(const SparseMatrix& src) {
        delete[] termArr;

        rows = src.rows;
        cols = src.cols;
        terms = src.terms;
        termArr = new Term[terms];
        for(int i = 0; i < terms; i++) termArr[i] = src.termArr[i];

        return *this;
    }
    // SparseMatrix operator *(const SparseMatrix& src) {

    // }

    friend istream& operator >>(istream& is, SparseMatrix& sm);
    friend ostream& operator <<(ostream& os, SparseMatrix& sm);
};

istream& operator >>(istream& is, SparseMatrix& sm) {
    for(int i = 0; i < sm.terms; i++) {
        cout << "Enter a Term (row colum value) : ";
        is >> sm.termArr[i].row >> sm.termArr[i].col >> sm.termArr[i].val;
    }
    return is;
}
ostream& operator <<(ostream& os, SparseMatrix& sm) {
    int** tempArr = new int*[sm.rows];
    for(int i = 0; i < sm.rows; i++) tempArr[i] = new int[sm.cols];

    for(int i = 0; i < sm.rows; i++) for(int j = 0; j < sm.cols; j++) tempArr[i][j] = 0;
    for(int i = 0; i < sm.terms; i++) tempArr[sm.termArr[i].row][sm.termArr[i].col] = sm.termArr[i].val;

    for(int i = 0; i < sm.rows; i++) {
        for(int j = 0; j < sm.cols; j++) {
            os << tempArr[i][j] << '\t';
        }
        os << '\n';
    }

    for(int i = 0; i < sm.rows; i++) delete[] tempArr[i];
    delete[] tempArr;
    os << '\n';
    return os;
}

// int main() {

// }