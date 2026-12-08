#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::vector<std::string> keys{"car", "cart", "cat", "dog"};
    const std::string prefix = "ca";
    auto it = std::lower_bound(keys.begin(), keys.end(), prefix);
    unsigned count = 0;
    for (; it != keys.end() && it->starts_with(prefix); ++it) {
        std::cout << *it << '\n';
        ++count;
    }
    assert(count == 3);
}
