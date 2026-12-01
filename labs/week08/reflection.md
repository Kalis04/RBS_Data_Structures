# Week 8 Reflection — Heap and Priority Queue

Answer concisely after your implementation passes the tests.

1. **Representation.** How can a `std::vector` represent a complete binary tree without storing child pointers?
The tree is stored level by level in the vector, so positions are computed instead of
stored: for index i, parent(i) = (i − 1) / 2, left(i) = 2i + 1, right(i) = 2i + 2.
An index at or beyond size() means the child does not exist. No pointers are needed.

2. **Invariant.** State the shape invariant and heap-order invariant separately. Why does satisfying the heap-order invariant not make the whole vector sorted?
Shape invariant: the live elements occupy indices 0..size−1 with no gaps, so the
logical tree is complete (every level is full except possibly the last, which is
filled left to right).
Heap-order invariant: no child is greater than its parent
(data[parent(i)] >= data[i] for every i > 0).
Heap order only relates each parent to its own children. Siblings, cousins and
different subtrees are unordered relative to each other. For example,
[90, 70, 80, 20, 40, 50, 60] is a valid heap but is not sorted: 80 comes after 70,
and 20 comes before 50.
3. **Complexity.** Explain why sift-up and sift-down inspect at most `Θ(log n)` tree levels. Also state the vector-reallocation qualification for an individual `push()`.
A complete tree with n nodes has height ⌊log₂ n⌋, and sift-up/down move one level per
swap along a single path, so at most Θ(log n) levels. Qualification: the vector append
in push() can occasionally reallocate in Θ(n), but is amortized O(1); the heap repair
stays O(log n).

4. **Heapify.** Why can bottom-up heap construction run in `Θ(n)` even though one sift-down can cost `O(log n)`?
Sift-down cost depends on a node's height, not log n. Most nodes are near the bottom
(half are leaves, a quarter have height 1, …), and only the root has height log n,
so the total work sums to Θ(n).
5. **Library comparison.** Give one reason to use `std::priority_queue` in production code and one reason implementing `BinaryHeap` is pedagogically useful.
Production: std::priority_queue is standard, tested, generic (custom comparators) and
hides storage so the invariant cannot be broken. Pedagogy: building BinaryHeap
ourselves shows the index mapping, invariants, sift operations and Θ(n) heapify directly.
