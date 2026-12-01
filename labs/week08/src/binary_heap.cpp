#include "binary_heap.hpp"

#include <stdexcept>
#include <utility>

BinaryHeap::BinaryHeap(std::vector<int> values)
    : data_(std::move(values)) {
    heapify();
}

const int& BinaryHeap::top() const {
    if (data_.empty()) throw std::out_of_range("top() on empty heap");
    return data_[0];
}

void BinaryHeap::push(int value) {
    data_.push_back(value);
    sift_up(data_.size() - 1);
}

void BinaryHeap::pop() {
    if (data_.empty()) throw std::out_of_range("pop() on empty heap");
    data_[0] = data_.back();
    data_.pop_back();
    if (!data_.empty()) sift_down(0);
}

bool BinaryHeap::check_invariant() const {
    for (std::size_t i = 1; i < data_.size(); ++i) {
        if (data_[parent(i)] < data_[i]) return false;
    }
    return true;
}

std::size_t BinaryHeap::parent(std::size_t i) {
    return (i - 1) / 2;
}

std::size_t BinaryHeap::left(std::size_t i) {
    return 2 * i + 1;
}

std::size_t BinaryHeap::right(std::size_t i) {
    return 2 * i + 2;
}

void BinaryHeap::sift_up(std::size_t i) {
    while (i > 0 && data_[parent(i)] < data_[i]) {
        std::swap(data_[parent(i)], data_[i]);
        i = parent(i);
    }
}

void BinaryHeap::sift_down(std::size_t i) {
    const std::size_t n = data_.size();
    while (true) {
        std::size_t l = left(i);
        if (l >= n) break;
        std::size_t larger = l;
        std::size_t r = right(i);
        if (r < n && data_[r] > data_[l]) larger = r;
        if (data_[i] >= data_[larger]) break;
        std::swap(data_[i], data_[larger]);
        i = larger;
    }
}

void BinaryHeap::heapify() {
    for (std::size_t i = data_.size() / 2; i-- > 0;) {
        sift_down(i);
    }
}