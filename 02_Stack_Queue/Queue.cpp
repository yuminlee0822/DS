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

int main() {
    Queue<int> q(5);

    // Test 1: Empty queue
    cout << "=== Test 1: Empty Queue ===\n";
    cout << boolalpha;
    cout << "isEmpty: " << q.isEmpty() << endl;
    cout << "isFull: " << q.isFull() << endl;

    // Test 2: Push elements
    cout << "\n=== Test 2: Push Elements ===\n";
    for(int i = 1; i <= 4; i++) {
        q.push_back(i * 10);
        cout << "Pushed: " << i * 10 << endl;
    }
    cout << "Front: " << q.getFront() << endl;
    cout << "Rear: " << q.getRear() << endl;
    cout << "isFull: " << q.isFull() << endl;

    // Test 3: Pop elements
    cout << "\n=== Test 3: Pop Elements ===\n";
    for(int i = 0; i < 2; i++) {
        cout << "Popped: " << q.getFront() << endl;
        q.pop_front();
    }

    // Test 4: Circular behavior
    cout << "\n=== Test 4: Circular Behavior ===\n";
    q.push_back(50);
    q.push_back(60);
    cout << "Pushed: 50, 60\n";
    cout << "Front: " << q.getFront() << endl;
    cout << "Rear: " << q.getRear() << endl;
    cout << "isFull: " << q.isFull() << endl;

    // Test 5: Automatic capacity expansion
    cout << "\n=== Test 5: Capacity Expansion ===\n";
    q.push_back(70);
    q.push_back(80);
    cout << "Pushed: 70, 80\n";
    cout << "Front: " << q.getFront() << endl;
    cout << "Rear: " << q.getRear() << endl;
    cout << "isFull: " << q.isFull() << endl;

    // Test 6: Copy constructor
    cout << "\n=== Test 6: Copy Constructor ===\n";
    Queue<int> copy(q);

    cout << "Copied queue: ";
    while(!copy.isEmpty()) {
        cout << copy.getFront() << " ";
        copy.pop_front();
    }
    cout << endl;

    // Test 7: Verify FIFO order and deep copy
    cout << "\n=== Test 7: Original Queue ===\n";
    cout << "Original queue: ";
    while(!q.isEmpty()) {
        cout << q.getFront() << " ";
        q.pop_front();
    }
    cout << endl;

    // Test 8: Pop from an empty queue
    cout << "\n=== Test 8: Empty Queue Pop ===\n";
    cout << "isEmpty: " << q.isEmpty() << endl;
    q.pop_front();

    return 0;
}