#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <vector>
#include <stdexcept>

template <typename T>
class Stack {
private:
    std::vector<T> data;  // underlying container

public:
    // Default constructor
    Stack() = default;

    // Push element onto stack
    void push(const T& item) {
        data.push_back(item);
    }

    // Pop element from stack
    T pop() {
        if (isEmpty()) {
            throw std::underflow_error("Stack underflow");
        }
        T item = data.back();
        data.pop_back();
        return item;
    }

    // Peek at the top element
    T& top() {
        if (isEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data.back();
    }

    const T& top() const {
        if (isEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data.back();
    }

    // Check if empty
    bool isEmpty() const noexcept{
        return data.empty();
    }

    // Get current size
    std::size_t size() const noexcept{
        return data.size();
    }

    // Clear all elements
    void clear() const noexcept{
        data.clear();
    }
};

#endif // STACK_H

