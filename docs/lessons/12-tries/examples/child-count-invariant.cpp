#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>

struct Metadata {
    std::array<bool, 4> occupied{};
    unsigned count = 0;
};

int main() {
    Metadata node{{true, false, true, false}, 2};
    auto actual = std::count(node.occupied.begin(), node.occupied.end(), true);
    assert(actual == node.count);
    node.occupied[0] = false;
    --node.count;
    assert(std::count(node.occupied.begin(), node.occupied.end(), true) == node.count);
    std::cout << "Cached count agrees with actual occupancy\n";
}
