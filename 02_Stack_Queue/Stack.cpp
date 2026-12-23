#include <iostream>
using namespace std;

template <class T>
class Stack {
private:
    int capacity;
    T* p;
    int top;
public:
    Stack(int capacity = 10) {
        this->capacity = capacity;
        p = new T[capacity];
        top = -1;
    }
    Stack(const Stack& src) {
        capacity = src.capacity;
        p = new T[capacity];
        top = src.top;
        for(int i = 0; i <= top; i++) p[i] = src.p[i];
    }
    ~Stack() { delete[] p; }

    bool isEmpty() { return top == -1; }
    T& top() const { return p[top]; }
    void push(const T& item) {
        if(top == capacity-1) {
            T* temp = p;
            capacity *= 2;
            p = new T[capacity];
            for(int i = 0; i <= top; i++) p[i] = temp[i];
            delete[] temp;
        }
        p[++top] = item;
    }
    void pop() {
        if(isEmpty()) { cout << "POP FAILED: Stack is empty\n" return; }
        top--;
    }
};

// int main() {

// }