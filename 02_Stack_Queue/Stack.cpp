#include <iostream>
using namespace std;

template <class T>
class Stack {
private:
    int capacity;
    T* p;
    int top;
public:
    Stack(int capacity = 10);
    Stack(const Stack& src);
    ~Stack() { delete[] p; }

    bool isEmpty() { return top == -1; }
    T& top() const { return p[top]; }
    void push(const T& item);
    void pop();
    void split(const Stack<T>& src, Stack<T>& s1, Stack<T>& s2);

    friend ostream& operator <<(ostream& os, const Stack<T>& s);
};

template <class T> Stack<T>::Stack(int capacity) {
    this->capacity = capacity;
    p = new T[capacity];
    top = -1;
}
template <class T> Stack<T>::Stack(const Stack& src) {
    capacity = src.capacity;
    p = new T[capacity];
    top = src.top;
    for(int i = 0; i <= top; i++) p[i] = src.p[i];
}

template <class T>
void Stack<T>::push(const T& item) {
    if(top == capacity-1) {
        T* temp = p;
        capacity *= 2;
        p = new T[capacity];
        for(int i = 0; i <= top; i++) p[i] = temp[i];
        delete[] temp;
    }
    p[++top] = item;
}
template <class T>
void Stack<T>::pop() {
    if(isEmpty()) { cout << "POP FAILED: Stack is empty\n" return; }
    top--;
}
// template <class T>
// void Stack<T>::split(const Stack<T>& src, Stack<T>& s1, Stack<T>& s2) {

// }

template <class T>
ostream& operator <<(ostream& os, const Stack<T>& s) {
    os << "Stack: [";
    for(int i = 0; i <= s.top-1; i++) os << s.p[i] << '\t';
    os << s.p[s.top] << "]\n";
    return os;
}

// int main() {

// }