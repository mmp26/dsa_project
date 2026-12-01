#ifndef QUEUE_H
#define QUEUE_H

#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include <stdexcept>

template <typename T>
class Queue {
private:
    std::vector<T> data;
    int front;
    int rear;
    int capacity;
    int count;

public:
    explicit Queue(int size)
        : data(size), front(0), rear(-1), capacity(size), count(0) {}

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }

    // Works for both T and pointer types automatically
    void enqueue(const T& item) {
        if (isFull())
            throw std::overflow_error("Queue overflow");
        rear = (rear + 1) % capacity;
        data[rear] = item;
        ++count;
    }

    T dequeue() {
        if (isEmpty())
            throw std::underflow_error("Queue underflow");
        T item = data[front];
        front = (front + 1) % capacity;
        --count;
        return item;
    }

    const T& peek() const {
        if (isEmpty())
            throw std::underflow_error("Queue underflow");
        return data[front];
    }

    int size() const { return count; }
    int max_size() const { return capacity; }


};

#endif // QUEUE_H

