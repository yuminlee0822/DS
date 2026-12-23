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

    bool isEmpty() const { return top == -1; }
    T& getTop() const;
    void push(const T& item);
    void pop();
    void split(Stack& sBottom, Stack& sTop);  // split the stack in half and store them to separate stacks

    template <class U> friend ostream& operator <<(ostream& os, const Stack<U>& s); // declaration of friend function inside a class with template T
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
T& Stack<T>::getTop() const {
    if(isEmpty()) { cout << "GETTOP FAILED: Stack is empty\n"; exit(1); }
    return p[top];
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
    if(isEmpty()) { cout << "POP FAILED: Stack is empty\n"; return; }
    top--;
}
template <class T>
void Stack<T>::split(Stack& sBottom, Stack& sTop) {
    if(top < 1) { cout << "SPLIT FAILED: Source stack has less than 2 items\n"; return; }
    int half = (top+1) / 2;

    delete[] sBottom.p;
    delete[] sTop.p;

    sBottom.capacity = half;
    sBottom.top = half - 1;
    sTop.capacity = top - half + 1;
    sTop.top = top - half;

    sBottom.p = new T[sBottom.capacity];
    sTop.p = new T[sTop.capacity];

    for(int i = 0; i < half; i++) sBottom.p[i] = p[i];
    for(int i = half; i <= top; i++) sTop.p[i-half] = p[i];
}

template <class T>
ostream& operator <<(ostream& os, const Stack<T>& s) {
    if(s.isEmpty()) { os << "Stack: [EMPTY]\n"; return os; }

    os << "Stack: [";
    for(int i = 0; i <= s.top-1; i++) os << s.p[i] << ' ';
    os << s.p[s.top] << "(top)]\n";
    return os;
}

int main() {
    // Test constructors
    cout << "=== Constructor Test ===\n";
    Stack<int> s1;
    Stack<int> s2(3);

    // Test isEmpty()
    cout << "\n=== isEmpty Test ===\n";
    cout << boolalpha;
    cout << "s2 is empty: " << s2.isEmpty() << '\n';

    // Test push() and capacity expansion
    cout << "\n=== Push Test ===\n";
    for(int i = 1; i <= 5; i++) {
        cout << "Push: " << i * 10 << '\n';
        s2.push(i * 10);
        cout << s2;
    }
    cout << "s2 is empty: " << s2.isEmpty() << '\n';

    // Test getTop()
    cout << "\n=== getTop Test ===\n";
    cout << "Top element: " << s2.getTop() << '\n';

    // Test copy constructor
    cout << "\n=== Copy Constructor Test ===\n";
    Stack<int> s3(s2);
    cout << "Original: " << s2;
    cout << "Copy:     " << s3;

    s3.push(60);
    cout << "After modifying the copied stack:\n";
    cout << "Original: " << s2;
    cout << "Copy:     " << s3;

    // Test pop()
    cout << "\n=== Pop Test ===\n";
    s3.pop();
    cout << s3;
    s3.pop();
    cout << s3;

    // Test pop() on an empty stack
    cout << "\n=== Empty Stack Pop Test ===\n";
    s1.pop();

    // Test split() with an odd number of elements
    cout << "\n=== Odd Split Test ===\n";
    Stack<int> bottom1, top1;

    cout << "Source: " << s2;
    s2.split(bottom1, top1);
    cout << "Bottom: " << bottom1;
    cout << "Top:    " << top1;

    // Test split() with an even number of elements
    cout << "\n=== Even Split Test ===\n";
    Stack<int> s4;
    Stack<int> bottom2, top2;

    for(int i = 1; i <= 6; i++) s4.push(i);

    cout << "Source: " << s4;
    s4.split(bottom2, top2);
    cout << "Bottom: " << bottom2;
    cout << "Top:    " << top2;

    // Test split() with fewer than two elements
    cout << "\n=== Invalid Split Test ===\n";
    s1.split(bottom1, top1);
    s1.push(100);
    s1.split(bottom1, top1);

    // Test stack with a different data type
    cout << "\n=== Template Test ===\n";
    Stack<double> s5;
    s5.push(1.5);
    s5.push(2.7);
    s5.push(3.9);
    cout << s5;

    return 0;
}