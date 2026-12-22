#include <iostream>
using namespace std;

class Polynomial;   // Term 내부에 friend로 선언되었으므로 전방선언 해줘야함

class Term {
private:
    float coef;
    int exp;
public:
    friend class Polynomial;
    friend ostream& operator <<(ostream& os, const Polynomial& p);  // friend 키워드는 전이되지 않는다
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
            delete[] termArr;
            capacity *= 2;
            termArr = new Term[capacity];
            for(int i = 0; i < capacity/2; i++) termArr[i] = temp[i];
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
    // Polynomial operator *(const Polynomial& src) {
    //     Polynomial c;
    // }
    Polynomial& operator =(const Polynomial& src) {
        delete[] termArr;
        capacity = src.capacity;
        termArr = new Term[capacity];
        for(int i = 0; i < capacity; i++) termArr[i] = src.termArr[i];
        free = src.free;
        return *this;
    }
    friend ostream& operator <<(ostream& os, const Polynomial& p);
};

ostream& operator <<(ostream& os, const Polynomial& p) {
    for(int i = 0; i < p.free-1; i++) os << p.termArr[i].coef << "x^" << p.termArr[i].exp << " + ";
    if(p.termArr[p.free-1].exp != 0) os << p.termArr[p.free-1].coef << "x^" << p.termArr[p.free-1].exp << '\n';
    else os << p.termArr[p.free-1].coef << '\n';
    return os;
}

int main() {
    // 1. 생성자 및 newTerm() 테스트
    cout << "===== 1. 생성자 및 newTerm() =====\n";
    Polynomial a;
    a.newTerm(3, 3);
    a.newTerm(2, 1);
    a.newTerm(5, 0);

    Polynomial b;
    b.newTerm(4, 4);
    b.newTerm(2, 3);
    b.newTerm(7, 2);
    b.newTerm(1, 0);

    // 2. 출력 연산자 테스트
    cout << "\n===== 2. operator << =====\n";
    cout << "a = " << a;  // 3x^3 + 2x^1 + 5
    cout << "b = " << b;  // 4x^4 + 2x^3 + 7x^2 + 1

    // 3. eval() 테스트
    cout << "\n===== 3. eval() =====\n";
    cout << "a(0) = " << a.eval(0) << endl;   // 5
    cout << "a(1) = " << a.eval(1) << endl;   // 10
    cout << "a(2) = " << a.eval(2) << endl;   // 33
    cout << "b(2) = " << b.eval(2) << endl;   // 109
    cout << "a(-1) = " << a.eval(-1) << endl; // 0

    // 4. 복사 생성자 테스트
    cout << "\n===== 4. 복사 생성자 =====\n";
    Polynomial c(a);
    cout << "a = " << a;
    cout << "c = " << c;

    // 5. 덧셈 연산자 테스트
    cout << "\n===== 5. operator + =====\n";
    Polynomial d = a + b;
    cout << "a + b = " << d;
    // 4x^4 + 5x^3 + 7x^2 + 2x^1 + 6

    cout << "(a + b)(2) = " << d.eval(2) << endl; // 142

    // 6. 대입 연산자 테스트
    cout << "\n===== 6. operator = =====\n";
    Polynomial e;
    e = b;
    cout << "b = " << b;
    cout << "e = " << e;

    // 7. 깊은 복사 테스트
    cout << "\n===== 7. 깊은 복사 =====\n";
    a = b;
    cout << "변경된 a = " << a;
    cout << "복사했던 c = " << c;
    // c는 기존 a의 값을 유지해야 함

    // 8. 연속 대입 테스트
    cout << "\n===== 8. 연속 대입 =====\n";
    a = b = c;
    cout << "a = " << a;
    cout << "b = " << b;
    cout << "c = " << c;

    // 9. 동적 배열 크기 확장 테스트
    cout << "\n===== 9. capacity 확장 =====\n";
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