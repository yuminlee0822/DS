#include <iostream>
#include <cstdlib>          // for exit(1)
#define DEFAULT_SIZE 5
#define DEFAULT_VALUE 0.0

using namespace std;

class CppArray {
private:
    float* p;
    int size;
public:
    CppArray(int size=DEFAULT_SIZE, float initValue = DEFAULT_VALUE) {
        this->size = size;
        p = new float[size];
        for(int i = 0; i < size; i++) p[i] = initValue;
    }
    CppArray(const CppArray& cp2) {     // copy constructor
        this->size = cp2.size;
        p = new float[size];
        for(int i = 0; i < size; i++) p[i] = cp2.p[i];
    }
    ~CppArray() { delete[] p; }

    int getSize() { return size; }

    CppArray& operator =(const CppArray& cp2) {
        delete[] p;
        this->size = cp2.size;
        p = new float[size];
        for(int i = 0; i < size; i++) p[i] = cp2.p[i];
        return *this;
    }

    float& operator[] (int i) {
        if(i < 0 || i >= size) {
            cout << "ERROR: INDEX OUT OF RANGE!!\n";
            exit(1);
        }
        return p[i];
    }

    friend ostream& operator <<(ostream& os, CppArray& cp);
    friend istream& operator >>(istream& is, CppArray& cp);
};

ostream& operator <<(ostream& os, CppArray& cp) {           // overloading "<<" for output stream
    os << '[';
    for(int i = 0; i < cp.size; i++) os << cp.p[i] << ", ";
    os << "\b\b]\n";

    return os;
}
istream& operator >>(istream& is, CppArray& cp) {           // overloading ">>" for input stream
    cout << "Enter " << cp.size << " float numbers : ";
    for(int i = 0; i < cp.size; i++) is >> cp.p[i];

    return is;
}

int main() {
    CppArray a;
    CppArray c;

    cin >> a;
    CppArray b = a;
    cout << "First Print(b = a)\n";
    cout << a << b << c;

    c = a;
    cout << "\nSecond Print(a = c)\n";
    cout << a << b << c;

    cin >> c;
    cout << "\nThird Print(c changed)\n";
    cout << a << b << c;
    cout << "c[2] = " << c[2] << endl;
}