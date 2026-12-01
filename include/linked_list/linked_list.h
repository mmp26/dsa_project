#pragma once

#include <iostream>
#include <memory>
#include <stdexcept>

using namespace std;
int ll_test_function();

// ---------------------------------------------------------------
// 1. LINKED STACK (same LIFO idea, built with nodes instead of a vector)
// push = insert at the head, pop = remove the head. Both are O(1).
// ---------------------------------------------------------------

template <typename T>
class LinkedStack {
    struct Node {
        T data;
        Node* next = nullptr;
        Node (T d, Node* n) : data(d), next(n) {}
    };
    Node* top = nullptr; 
  public:
    ~LinkedStack () {
        while(top) pop();
    }

    void push (const T& data) {
        top = new Node{data, top};
    }
    
    T pop() {
        if (!top) throw runtime_error("pop from empty stack");
        T data = top->data;
        Node* old = top;
        top = top->next;
        delete old;
        return data;
    }

    T peek() const {
        if (!top) throw runtime_error("pop from empty stack");
        return top->data;
    }

    bool isEmpty() const { return top == nullptr; }

    void print() const {
        if (!top) throw runtime_error("pop from empty stack");
        Node* temp = top;
        while (temp) {
            cout << temp->data << endl;
            temp = temp->next;
        }
    }    
};

// ---------------------------------------------------------------
// 2. QUEUE (FIFO: First In, First Out)
// Like a line at a ticket counter: join at the back, leave from the front.
// Built on linked nodes so enqueue and dequeue are both O(1).
// ---------------------------------------------------------------

template <typename T>
class LinkedQueue {
    struct Node {
        T data;
        Node* next = nullptr;
        Node(T val ): data(val), next(nullptr) {}
    };
    Node* front = nullptr;
    Node* rear = nullptr;
    size_t count = 0;
  public:
    ~LinkedQueue() {
        while (!isEmpty()) dequeue();
    }

    void enqueue (const T& data) {
        Node* temp = new Node(data) ;
        if (!rear) rear = front = temp;
        else {
            rear->next = temp;
            rear = temp;
        }
        count++; 
    }
    T dequeue () {
        if (isEmpty()) throw runtime_error("dequeue from empty queue");
        Node* temp = front;
        T data = front->data;
        front = front->next;
        delete temp;
        if (front == nullptr) rear = nullptr;
        count--;
        return data;
    }

    bool isEmpty() const { return (count == 0); }
    size_t size() const { return count; }
    
    T peek() const {
        if (isEmpty()) throw runtime_error("peek from empty queue");
        return front->data;
    }
    void print() const {
        if (isEmpty()) throw runtime_error("dequeue from empty queue");
        Node* temp = front;
        while (temp) {
            cout << temp->data << endl; 
            temp = temp->next;
        }
    }
};

// ---------------------------------------------------------------
// 3. Circular QUEUE (FIFO: First In, First Out) Last position joined to first position
// Like a line at a ticket counter: join at the back, leave from the front.
// Built on linked nodes so enqueue and dequeue are both O(1).
// ---------------------------------------------------------------

template <typename T>
class CircularLinkedQueue {
    struct Node {
        T data;
        Node* next = nullptr;
        Node(T val): data(val), next(nullptr) {}
    };
    Node* front = nullptr;
    Node* rear = nullptr;
    size_t count = 0;
  public:
    ~CircularLinkedQueue() {
        while (!isEmpty()) dequeue();
    }

    void enqueue (const T& data) {
        Node* temp = new Node(data) ;
        if (!rear) {
            rear = front = temp;
            rear->next = front;
        }
        else {
            rear->next = temp;
            rear = temp;
            rear->next = front;
        }
        count++;
    }
    T dequeue () {
        if (isEmpty()) throw runtime_error("dequeue from empty queue");
        Node* temp = front;
        T data = front->data;
        if (front == rear) rear = front = nullptr;
        else {
            front = front->next;
            rear->next = front;
        }
        delete temp;
        count--;
        return data;
    }

    int isEmpty() const {return (count == 0);}
    size_t size() const {return count;}

    T peek() const {
        if (isEmpty()) throw runtime_error("peek from empty queue");
        return front->data;
    }
    void print() const {
        if (isEmpty()) throw runtime_error("dequeue from empty queue");
        Node* temp = front;
        do{
            cout << temp->data << endl;
            temp = temp->next;
        } while (temp != front);
    }
};



// ---------------------------------------------------------------
// 4. SINGLY LINKED LIST
// Each node stores a value and a pointer to the NEXT node only.
// ---------------------------------------------------------------
template<typename T>
class SinglyLinkedList {
    struct Node {
        T data;
        Node* next;
        Node (T val) : data(val), next(nullptr) {}
    };
    Node* head = nullptr;
    size_t count = 0;     
  public:
    ~SinglyLinkedList() {
        Node* temp = head, *curr;
        while (temp) {
            curr = temp;
            temp = temp->next;
            delete curr;
        }
    }

    void append(T data) {
         Node* node = new Node(data);
         if(!head) head = node;
         else {
             Node* curr = head;
             while (curr->next) curr = curr->next;
             curr->next = node;
         }
         count++;
    }     
    void prepend(T data) {
         Node* node = new Node(data);
         node->next = head;
         head = node;
         count++;
    }
    bool remove(T data) {
        Node* temp = head;
        Node* prev = nullptr;
        while (temp) {
            if (temp->data == data) {
                if (prev) prev->next = temp->next ;
                else head = temp->next;
                delete temp;
                count--;
                return true;
            }
            prev = temp;
            temp = temp->next;
        }
        return false;
    }

    bool find(int value) const {
        for (Node* cur = head; cur; cur = cur->next)
            if (cur->data == value) return true;
        return false;
    }

    void reverse() {
        Node* temp = head;
        Node* prev = nullptr, *nxt;
        while (temp) {
                nxt = temp->next;
                temp->next = prev;
                prev = temp;
                temp = nxt;                
            } 
        head = prev;
     }

    size_t size() const {return count;}
    void print() const {
        for (Node* temp = head; temp; temp = temp->next)
            cout << temp->data << endl;
    }
};

// ---------------------------------------------------------------
// 5. DOUBLY LINKED LIST
// Each node points to BOTH the next and previous node, so we can walk
// either direction and unlink a node in O(1) once we hold a pointer to it.
// ---------------------------------------------------------------
template<typename T>
class DoublyLinkedList {
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(int v) : data(v), prev(nullptr), next(nullptr) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    size_t count = 0;
  public:
    ~DoublyLinkedList() {
        for(Node* cur = head; cur; cur = cur->next)
            delete cur;
    }
    Node* getHead() const { return head; }
    Node* getTail() const { return tail; }

    void prepend(T value) {
        Node* node = new Node(value);
        if(!head) head = tail = node;
        else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        count++;
    }

    void append(T value) {
        Node* node = new Node(value);
        if(!tail) head = tail = node;
        else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        count++;        
    }        

    int removeNode(Node* node) {
       if (head == node) head = node->next;
       else if (tail == node) tail = node->prev;
       else {
          node->prev->next = node->next;
          node->next->prev = node->prev;
       }
       T val = node->data;
       delete node;
       count--;
       return val;
    }

    bool remove(T value) {
        for (Node* curr = head; curr; curr = curr->next) {
             if (curr->data == value) {
                 removeNode(curr);
                 return true;
             } 
        }
        return false;
    }

    size_t size() const { return count; }

    void printForward() const {
        cout << "Forward: ";
        for (Node* cur = head; cur; cur = cur->next) cout << cur->data << " ";
        cout << endl;;
    }

    void printBackward() const {
        cout << "Backward: ";
        for (Node* cur = tail; cur; cur = cur->prev) cout << cur->data << " ";
        cout << endl;;
    }        
}; 

// ---------------------------------------------------------------
// 6. DEQUE (double-ended queue), built on the doubly linked list.
// Add and remove at BOTH ends in O(1).
// ---------------------------------------------------------------
template <typename T>
class Dequeue {
    DoublyLinkedList<T> dll;
  public:
    void addFront(T val ) {dll.prepend(val); }
    void addRear(T val) {dll.append(val); }
    int removeFront() {
        if(!dll.getHead()) throw runtime_error("Dequeue is Empty");
	cout << dll.getHead() << endl;
        return dll.removeNode(dll.getHead());
    } 
    int removeRear() {
        if(!dll.getTail()) throw runtime_error("Dequeue is Empty");
	cout << dll.getTail() << endl;
        return dll.removeNode(dll.getTail());
    }
    size_t size() const { return dll.size();}
    void print() const {
        cout << "Dequeue" << endl;
        for (auto* curr=dll.getHead(); curr; curr=curr->next)
             cout << curr->data << endl;
    
    }
};



