#include "queue.h"

#include <stdexcept>

void Queue::push(int value) {
    if (size_ == data_.size()) {
        grow();
    }

    const std::size_t tail = (head_ + size_) % data_.size();
    data_[tail] = value;
    ++size_;
}

void Queue::pop() {
    if (empty()) {
        throw std::out_of_range("Queue is empty");
    }

    head_ = (head_ + 1) % data_.size();
    --size_;
}

int Queue::front() const {
    if (empty()) {
        throw std::out_of_range("Queue is empty");
    }
    return data_[head_];
}

bool Queue::empty() const {
    return size_ == 0;
}

std::size_t Queue::size() const {
    return size_;
}

void Queue::grow() {
    std::vector<int> expanded(data_.size() * 2);

    // Copy in queue order, starting at the first element to be removed.
    for (std::size_t i = 0; i < size_; ++i) {
        expanded[i] = data_[(head_ + i) % data_.size()];
    }

    data_.swap(expanded);
    head_ = 0;
}
