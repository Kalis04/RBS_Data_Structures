# Week 9 Reflection — BST

1. **Global invariant:** Give one tree that passes immediate parent/child ordering checks but violates the BST invariant.
Root 50, left child 30, and 30's right child 60. Each parent/child
pair looks ordered (30 < 50, 60 > 30), but 60 lies in 50's left subtree, where every
key must be smaller than 50.

2. **Pointer semantics:** Explain why Node*& is useful when inserting into an empty tree or deleting the root.
Node*& refers to the actual link (root_ or a parent's left/right),
so assigning to it changes the tree directly. Inserting into an empty tree sets root_,
and deleting the root replaces root_, with no special cases or parent pointers.

3. **Deletion trace:** Start with 50,30,70,20,40,60,80. Delete 50 using the inorder successor. Identify exactly which node is freed.
50 has two children. Its inorder successor is the minimum of the
right subtree: 70 → left → 60. Copy 60 into the root, then delete 60 from the right
subtree. The node freed is the original leaf holding 60 (70's left child); the root
node stays and now holds 60. Result inorder: 20, 30, 40, 60, 70, 80.

4. **Complexity:** State contains, insert and erase costs in h and in n for a well-shaped versus degenerate BST. Distinguish iterative search space from recursive operation space.
contains, insert and erase are all O(h). Well-shaped: h = Θ(log n), so
Θ(log n). Degenerate chain: h = n, so Θ(n). Iterative search uses O(1) extra space;
recursive insert/erase use O(h) call-stack space: O(log n) vs O(n).

5. **Height:** Compare insertion orders [4,2,6,1,3,5,7] and [1,2,3,4,5,6,7]; why does a plain BST not guarantee logarithmic time?
[4,2,6,1,3,5,7] gives height 3; [1,2,3,4,5,6,7] gives a right chain of height 7.
A plain BST's shape depends on insertion order and it never rebalances, so sorted
input produces a linear-height tree and linear-time operations.

6. **Ownership and production:** Why is this raw-pointer tree noncopyable? Explain one benefit of std::set<int> in production C++.
The default copy would copy only the root_ pointer, so two
trees would share nodes and both destructors would delete them (double free). Copying
is deleted to keep exclusive ownership. std::set<int> is a balanced (red-black) tree with
guaranteed O(log n) operations, automatic memory management, iterators, and thorough testing.
