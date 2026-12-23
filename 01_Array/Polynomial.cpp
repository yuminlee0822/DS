#include <iostream>
using namespace std;

class Polynomial;   // Declaration in advance for class Term

class Term {
private:
    float coef;
    int exp;
public:
    friend class Polynomial;
    friend ostream& operator <<(ostream& os, const Polynomial& p);  // friend is not transitive
};

class Polynomial {
private:
    Term* termArr;
    int capacity;
    int free;       // index of free Term slot(=number of nonzero terms)
public:
    Polynomial(int capacity = 5) {
        this->capacity = capacity;
        termArr = new Term[capacity];
        free = 0;
    }
    Polynomial(const Polynomial& src) {
        capacity = src.capacity;
        termArr = new Term[capacity];
        for(int i = 0; i < capacity; i++) termArr[i] = src.termArr[i];
        free = src.free;
    }
    ~Polynomial() { delete[] termArr; }

    void newTerm(float c, int e) {
        if(free == capacity) {
            Term* temp = termArr;
            capacity *= 2;
            termArr = new Term[capacity];
            for(int i = 0; i < capacity/2; i++) termArr[i] = temp[i];
            delete[] temp;
        }
        termArr[free].coef = c;
        termArr[free].exp = e;
        free++;
    }
    float eval(float x) {
        float sum = 0.0;
        for(int i = 0; i < free; i++) {
            float termVal = termArr[i].coef;
            for(int j = 0; j < termArr[i].exp; j++) termVal *= x;
            sum += termVal;
        }
        return sum;
    }

    Polynomial operator +(const Polynomial& src) {
        Polynomial c;
        int aPos = 0, bPos = 0;
        while(aPos < free && bPos < src.free) {
            if(termArr[aPos].exp == src.termArr[bPos].exp) {
                c.newTerm(termArr[aPos].coef + src.termArr[bPos].coef, termArr[aPos].exp);
                aPos++; bPos++;
            }
            else if(termArr[aPos].exp > src.termArr[bPos].exp) {
                c.newTerm(termArr[aPos].coef, termArr[aPos].exp);
                aPos++;
            }
            else {
                c.newTerm(src.termArr[bPos].coef, src.termArr[bPos].exp);
                bPos++;
            }
        }
        for(; aPos < free; aPos++) c.newTerm(termArr[aPos].coef, termArr[aPos].exp);
        for(; bPos < src.free; bPos++) c.newTerm(src.termArr[bPos].coef, src.termArr[bPos].exp);
        return c;
    }
    Polynomial& operator =(const Polynomial& src) {
        if(this == &src) return *this;  // Prevents assigning itself
        delete[] termArr;
        capacity = src.capacity;
        termArr = new Term[capacity];
        for(int i = 0; i < capacity; i++) termArr[i] = src.termArr[i];
        free = src.free;
        return *this;
    }
    Polynomial operator *(const Polynomial& src) {
        Polynomial c;
        for(int i = 0; i < free; i++) {
            Polynomial temp;
            for(int j = 0; j < src.free; j++) {
                temp.newTerm(termArr[i].coef * src.termArr[j].coef, termArr[i].exp + src.termArr[j].exp);
            }
            c = c + temp;
        }
        return c;
    }
    friend ostream& operator <<(ostream& os, const Polynomial& p);
};

ostream& operator <<(ostream& os, const Polynomial& p) {
    if(p.free == 0) return os << "0\n"; // prevents out-of-border exception
    for(int i = 0; i < p.free-1; i++) os << p.termArr[i].coef << "x^" << p.termArr[i].exp << " + ";
    if(p.termArr[p.free-1].exp != 0) os << p.termArr[p.free-1].coef << "x^" << p.termArr[p.free-1].exp << '\n';
    else os << p.termArr[p.free-1].coef << '\n';
    return os;
}

int main() {
    // 1. Test the constructor and newTerm()
    cout << "===== 1. Constructor and newTerm() =====\n";
    Polynomial a;
    a.newTerm(3, 3);
    a.newTerm(2, 1);
    a.newTerm(5, 0);

    Polynomial b;
    b.newTerm(4, 4);
    b.newTerm(2, 3);
    b.newTerm(7, 2);
    b.newTerm(1, 0);

    // 2. Test the output operator
    cout << "\n===== 2. operator << =====\n";
    cout << "a = " << a;  // 3x^3 + 2x^1 + 5
    cout << "b = " << b;  // 4x^4 + 2x^3 + 7x^2 + 1

    // 3. Test eval()
    cout << "\n===== 3. eval() =====\n";
    cout << "a(0) = " << a.eval(0) << endl;   // 5
    cout << "a(1) = " << a.eval(1) << endl;   // 10
    cout << "a(2) = " << a.eval(2) << endl;   // 33
    cout << "b(2) = " << b.eval(2) << endl;   // 109
    cout << "a(-1) = " << a.eval(-1) << endl; // 0

    // 4. Test the copy constructor
    cout << "\n===== 4. Copy Constructor =====\n";
    Polynomial c(a);
    cout << "a = " << a;
    cout << "c = " << c;

    // 5. Test the addition operator
    cout << "\n===== 5. operator + =====\n";
    Polynomial d = a + b;
    cout << "a + b = " << d;
    // 4x^4 + 5x^3 + 7x^2 + 2x^1 + 6

    cout << "(a + b)(2) = " << d.eval(2) << endl; // 142

    // 5-1. Test the multiplication operator
    cout << "\n===== 5-1. operator * =====\n";
    Polynomial g = a * b;
    cout << "a * b = " << g;
    // 12x^7 + 6x^6 + 29x^5 + 24x^4 + 27x^3 + 35x^2 + 2x^1 + 5

    cout << "(a * b)(2) = " << g.eval(2) << endl; // 3597

    // 6. Test the assignment operator
    cout << "\n===== 6. operator = =====\n";
    Polynomial e;
    e = b;
    cout << "b = " << b;
    cout << "e = " << e;

    // 7. Test deep copying
    cout << "\n===== 7. Deep Copy =====\n";
    a = b;
    cout << "Modified a = " << a;
    cout << "Copy of original a (c) = " << c;
    // c should retain the original value of a.

    // 8. Test chained assignment
    cout << "\n===== 8. Chained Assignment =====\n";
    a = b = c;
    cout << "a = " << a;
    cout << "b = " << b;
    cout << "c = " << c;

    // 9. Test dynamic array resizing
    cout << "\n===== 9. Capacity Expansion =====\n";
    Polynomial f(2);
    f.newTerm(5, 4);
    f.newTerm(4, 3);
    f.newTerm(3, 2);  // capacity 2 -> 4
    f.newTerm(2, 1);
    f.newTerm(1, 0);  // capacity 4 -> 8

    cout << "f = " << f;
    // 5x^4 + 4x^3 + 3x^2 + 2x^1 + 1

    cout << "f(1) = " << f.eval(1) << endl; // 15

    return 0;
}