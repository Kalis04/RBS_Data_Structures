#include <cassert>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::vector<int>> children{{1, 2}, {3}, {}, {}};
    std::vector<int> stack{0}, visited;
    while (!stack.empty()) {
        const int node = stack.back();
        stack.pop_back();
        visited.push_back(node);
        for (auto it = children[node].rbegin(); it != children[node].rend(); ++it)
            stack.push_back(*it);
    }
    assert((visited == std::vector<int>{0, 1, 3, 2}));
    std::cout << "Preorder: 0 1 3 2\n";
}
