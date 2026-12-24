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
    ~Queue() { delete[] p; }

    bool isEmpty() const;
    bool isFull() const;
    T& getFront() const { return p[(front+1)%capacity]; }
    T& getRear() const { return p[rear]; }
    void push_back(const T& item);
    void pop_front();
};

template <class T> Queue<T>::Queue(int capacity) {
    this->capacity = capacity;
    p = new T[capacity];
    front = 0;
    rear = 0;
}
template <class T> Queue<T>::Queue(const Queue& src) {
    capacity = src.capacity;
    p = new T[capacity];
    front = src.front;
    rear = src.rear;

    for(int i = (front+1)%capacity; i != (rear+1)%capacity; i = (i+1)%capacity) p[i] = src.p[i];
}

template <class T> bool Queue<T>::isEmpty() const {
    return rear == front;
}
template <class T> bool Queue<T>::isFull() const {
    return (rear + 1) % capacity == front;
}
template <class T> void Queue<T>::push_back(const T& item) {
    if(isFull()) {
        T* temp = p;
        int tempCap = capacity;
        capacity *= 2;
        p = new T[capacity];
        int idx = 1;
        for(int i = (front+1)%tempCap; i != front; i = (i+1)%tempCap) p[idx++] = temp[i];
        front = 0; rear = idx - 1;
        delete[] temp;
    }
    rear = (rear + 1) % capacity;
    p[rear] = item;
}
template <class T> void Queue<T>::pop_front() {
    if(isEmpty()) { cout << "POP FAILED: Queue is empty\n"; return; }
    front = (front + 1) % capacity;
}