#include <iostream>
#include <cstdlib>
using namespace std;

class SparseMatrix;

class Term {
    friend class SparseMatrix;
    friend istream& operator >>(istream& is, SparseMatrix& sm);
    friend ostream& operator <<(ostream& os, SparseMatrix& sm);
private:
    int r, c, val;
};

class SparseMatrix {
private:
    int rows, cols, terms;  // terms : number of nonzero terms
    // int capacity;        // capacity : size of termArr
    Term* termArr;
public:
    SparseMatrix(int r, int c, int t) {
        rows = r;
        cols = c;
        terms = t;
        termArr = new Term[terms];
    }
    SparseMatrix(SparseMatrix& src) {
        rows = src.rows;
        cols = src.cols;
        terms = src.terms;
        termArr = new Term[terms];
        for(int i = 0; i < terms; i++) termArr[i] = src.termArr[i];
    }
    ~SparseMatrix() { delete[] termArr; }

    // void newTerm(int r, int c, int val) {
        
    // }
    // SparseMatrix transpose() {

    // }
    // SparseMatrix fastTranspose() {

    // }

    SparseMatrix operator +(const SparseMatrix& src) {
        if(rows != src.rows || cols != src.cols) { cout << "ERROR: Cannot Add Two Matrices With Different Sizes\n"; exit(1); }

        SparseMatrix c(rows, cols, terms);

    }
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
        is >> sm.termArr[i].r >> sm.termArr[i].c >> sm.termArr[i].val;
    }
    return is;
}
ostream& operator <<(ostream& os, SparseMatrix& sm) {
    int** tempArr = new int*[sm.rows];
    for(int i = 0; i < sm.rows; i++) tempArr[i] = new int[sm.cols];

    for(int i = 0; i < sm.rows; i++) for(int j = 0; j < sm.cols; j++) tempArr[i][j] = 0;
    for(int i = 0; i < sm.terms; i++) tempArr[sm.termArr[i].r][sm.termArr[i].c] = sm.termArr[i].val;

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