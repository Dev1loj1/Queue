#pragma once

#include <cstddef>
#include <vector>

class Queue {
public:
    Queue() = default;
    Queue(const Queue&) = default;
    Queue& operator=(const Queue&) = default;

    void push(int value);
    void pop();
    int front() const;
    bool empty() const;
    std::size_t size() const;

private:
    void grow();

    std::vector<int> data_ = std::vector<int>(4);
    std::size_t head_ = 0;
    std::size_t size_ = 0;
};
