#include <iostream>
#include "linked_list/linked_list.h"

using namespace std;
// ---------------------------------------------------------------
// Linked List DEMO
// ---------------------------------------------------------------
int ll_test_function() {

    cout << "\n=== Linked Stack (LIFO, node-based) ===\n";
    LinkedStack<int> ls;
    ls.push(1); ls.push(2); ls.push(3);
    ls.print();
    cout << "pop: " << ls.pop() << "\n";    // 3
    cout << "peek: " << ls.peek() << "\n";  // 2
    ls.print();

    cout << "\n=== Queue (FIFO) ===\n";
    LinkedQueue<int> q;
    q.enqueue(10); q.enqueue(20); q.enqueue(30);
    q.print();
    cout << "dequeue: " << q.dequeue() << "\n";  // 10
    q.print();

    cout << "\n=== Singly Linked List ===\n";
    SinglyLinkedList<int> sll;
    sll.append(10); sll.append(20); sll.append(30);
    sll.prepend(5);
    sll.print();
    sll.remove(20);
    cout << "after remove(20): "; sll.print();
    sll.reverse();
    cout << "after reverse:    "; sll.print();
    cout << "find(30): " << (sll.find(30) ? "true" : "false") << "\n";

    cout << "\n=== Doubly Linked List ===\n";
    DoublyLinkedList<int> dll;
    for (int x : {1, 2, 3, 4}) dll.append(x);
    dll.prepend(0);
    dll.printForward();
    dll.printBackward();
    dll.remove(2);
    cout << "after remove(2): "; dll.printForward();

    cout << "\n=== Deque (double-ended queue) ===\n";
    Dequeue<int> d;
    d.addRear(2); d.addRear(3); d.addFront(1);
    d.print();
    cout << "removeFront: " << d.removeFront() << "\n";  // 1
    cout << "Hello" << endl;
    cout << "removeRear: " << d.removeRear() << "\n";    // 3
    d.print();

    cout << "\n=== Circular Queue (FIFO) ===\n";
    CircularLinkedQueue<int> cq;
    cq.enqueue(11); cq.enqueue(12); cq.enqueue(13);
    cq.print();
    cout << "dequeue: " << cq.dequeue() << "\n";  // 10
    cq.print();


    return 0;
}

