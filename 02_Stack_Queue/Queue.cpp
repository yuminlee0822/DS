#include <iostream>
using namespace std;

template <class T>
class Queue {   // Circular Queue
private:
    int front, rear, capacity;
    T* p;
public:
    Queue(int capacity = 10);
    Queue(const Queue& src);
    ~Queue { delete[] p; }

    bool isEmpty() const;
    T& getFront() const;
    T& getRear() const;
    void push(const T& item);
    void pop();
};

template <class T> Queue<T>::Queue(int capacity) {
    this->capacity = capacity;
    p = new T[capacity];
    front = 0;
    rear = 1;
}
template <class T> Queue<T>::Queue(const Queue& src) {
    delete[] p;
    capacity = src.capacity;
    p = new T[capacity];
    front = src.front;
    rear = src.rear;
}