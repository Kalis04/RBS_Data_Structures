#include "int_hash_map.hpp"

#include <cassert>
#include <stdexcept>

IntHashMap::IntHashMap(std::size_t capacity) : slots_(capacity) {
    assert(capacity > 0);
}

double IntHashMap::load_factor() const noexcept {
    return static_cast<double>(size_) / static_cast<double>(capacity());
}

std::size_t IntHashMap::bucket(int key) const {
    assert(key >= 0);
    return static_cast<std::size_t>(key) % capacity();
}

std::size_t IntHashMap::find_index(int key) const {
    assert(key >= 0);
    std::size_t i = bucket(key);
    for (std::size_t n = 0; n < capacity(); ++n) {
        const HashSlot& s = slots_[i];
        if (s.state == SlotState::Empty) return capacity();
        if (s.state == SlotState::Occupied && s.key == key) return i;
        i = (i + 1) % capacity();
    }
    return capacity();
}

bool IntHashMap::contains(int key) const { return find(key) != nullptr; }

int* IntHashMap::find(int key) {
    if (key < 0) return nullptr;
    std::size_t i = find_index(key);
    return i == capacity() ? nullptr : &slots_[i].value;
}

const int* IntHashMap::find(int key) const {
    if (key < 0) return nullptr;
    std::size_t i = find_index(key);
    return i == capacity() ? nullptr : &slots_[i].value;
}

bool IntHashMap::insert_or_assign(int key, int value) {
    if (key < 0) throw std::invalid_argument("keys must be non-negative");

    const std::size_t none = capacity();
    std::size_t first_tombstone = none;
    std::size_t i = bucket(key);

    for (std::size_t n = 0; n < capacity(); ++n) {
        HashSlot& s = slots_[i];
        if (s.state == SlotState::Occupied) {
            if (s.key == key) {
                s.value = value;
                return false;
            }
        } else if (s.state == SlotState::Deleted) {
            if (first_tombstone == none) first_tombstone = i;
        } else {
            std::size_t target = (first_tombstone != none) ? first_tombstone : i;
            slots_[target].key = key;
            slots_[target].value = value;
            slots_[target].state = SlotState::Occupied;
            ++size_;
            assert(check_invariant());
            return true;
        }
        i = (i + 1) % capacity();
    }

    if (first_tombstone != none) {
        slots_[first_tombstone].key = key;
        slots_[first_tombstone].value = value;
        slots_[first_tombstone].state = SlotState::Occupied;
        ++size_;
        assert(check_invariant());
        return true;
    }
    throw std::overflow_error("insert_or_assign() on full table");
}

bool IntHashMap::erase(int key) {
    if (key < 0) return false;
    std::size_t i = find_index(key);
    if (i == capacity()) return false;
    slots_[i].state = SlotState::Deleted;
    --size_;
    assert(check_invariant());
    return true;
}

std::size_t IntHashMap::probe_count(int key) const {
    assert(key >= 0);
    std::size_t i = bucket(key);
    std::size_t probes = 0;
    for (std::size_t n = 0; n < capacity(); ++n) {
        ++probes;
        const HashSlot& s = slots_[i];
        if (s.state == SlotState::Empty) return probes;
        if (s.state == SlotState::Occupied && s.key == key) return probes;
        i = (i + 1) % capacity();
    }
    return probes;
}

bool IntHashMap::check_invariant() const {
    if (slots_.empty()) return false;
    std::size_t occupied = 0;
    for (std::size_t i = 0; i < slots_.size(); ++i) {
        const HashSlot& s = slots_[i];
        if (s.state != SlotState::Occupied) continue;
        ++occupied;
        if (s.key < 0) return false;
        if (find_index(s.key) != i) return false;
    }
    return occupied == size_;
}
