#include <array>
#include <cstddef>
#include <iostream>
#include <memory>
#include <map>

struct DenseNode {
    bool terminal = false;
    std::array<std::unique_ptr<DenseNode>, 26> children{};
};

struct SparseNode {
    bool terminal = false;
    std::map<char, std::unique_ptr<SparseNode>> children;
};

int main() {
    std::cout << "Dense inline object: " << sizeof(DenseNode) << " bytes\n";
    std::cout << "Sparse inline object: " << sizeof(SparseNode) << " bytes\n";
    std::cout << "Pointer wrapper: " << sizeof(std::unique_ptr<DenseNode>) << " bytes\n";
    std::cout << "Descendants and map allocations excluded\n";
}
