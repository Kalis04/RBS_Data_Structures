#include "int_circular_queue.hpp"

#include <cassert>
#include <stdexcept>

namespace {
[[noreturn]] void todo(const char* operation) {
    throw std::logic_error(operation);
}
}  // namespace

IntCircularQueue::IntCircularQueue(std::size_t capacity)
    : data_(capacity) {
    assert(capacity > 0);
    check_invariant();
}

bool IntCircularQueue::empty() const {
    return size_ == 0;
}

bool IntCircularQueue::full() const {
    return size_ == data_.size();
}

std::size_t IntCircularQueue::size() const {
    return size_;
}

std::size_t IntCircularQueue::capacity() const {
    return data_.size();
}

int& IntCircularQueue::front() {
    if (empty()) throw std::out_of_range("front() on empty queue");
    return data_[physical_index(0)];
}

const int& IntCircularQueue::front() const {
    if (empty()) throw std::out_of_range("front() on empty queue");
    return data_[physical_index(0)];
}

int& IntCircularQueue::back() {
    if (empty()) throw std::out_of_range("back() on empty queue");
    return data_[physical_index(size_ - 1)];
}

const int& IntCircularQueue::back() const {
    if (empty()) throw std::out_of_range("back() on empty queue");
    return data_[physical_index(size_ - 1)];
}

void IntCircularQueue::enqueue(int value) {
    if (full()) throw std::length_error("enqueue() on full queue");
    data_[physical_index(size_)] = value;
    ++size_;
    check_invariant();
}

void IntCircularQueue::dequeue() {
    if (empty()) throw std::out_of_range("dequeue() on empty queue");
    front_ = (front_ + 1) % capacity();
    --size_;
    check_invariant();
}

void IntCircularQueue::clear() {
    front_ = 0;
    size_ = 0;
    check_invariant();
}

std::size_t IntCircularQueue::physical_index(std::size_t logical_index) const {
    return (front_ + logical_index) % capacity();
}

void IntCircularQueue::check_invariant() const {
    if (data_.empty()) throw std::logic_error("invariant: capacity must be positive");
    if (size_ > data_.size()) throw std::logic_error("invariant: size exceeds capacity");
    if (front_ >= data_.size()) throw std::logic_error("invariant: front out of range");
}
