# Week 10 Reflection

1. Draw a left rotation when the pivot has a **nonempty left subtree** B. Why must B become the old root's right subtree?
Before: A is the root, its right child is P, and P's left subtree is B
(A < keys in B < P). After rotate_left: P is the root, A is P's left child, and B
becomes A's right subtree. B's keys are greater than A and smaller than P; P's left slot
is now taken by A, so A's right is the only place that keeps BST order.

2. Why must the old root's cached height be refreshed before the promoted pivot's height?
After the rotation the old root is a child of the pivot. The pivot's height is
1 + max(child heights), so it must be computed from the old root's new height.

3. Give one LR and one RL insertion sequence; identify each individual rotation.
LR: 30, 10, 20. Rotate left at 10, then rotate right at 30.
RL: 10, 30, 20. Rotate right at 30, then rotate left at 10.

4. Why is checking only the root's balance factor not enough?
The root's balance factor compares only its two subtree heights. An internal node can
be badly unbalanced (e.g., both children of the root are 3-node chains: root BF = 0,
but each child has BF ±2). The AVL property must hold at every node.

5. State worst-case time and auxiliary space for AVL search and recursive insert. Why does a constant-time rotation not make insertion constant-time?
Search: O(log n) time, O(1) space (iterative). Recursive insert: O(log n) time,
O(log n) stack space. A rotation is O(1), but insertion still descends a path of height
Θ(log n) and refreshes heights on the way back up.

6. Why can AVL deletion require more than one ancestor to be rebalanced?
After an insertion, one single or double rotation restores the subtree to its original
height, so ancestors are unaffected. A deletion rotation can leave the subtree one level
shorter, which can unbalance the next ancestor; this can cascade up to the root
(O(log n) rotations).

**Two additional tests implemented:**

- Test A: LR sequence 50,20,80,10,30,25 and RR sequence 10,5,30,20,40,50. Each rotation
  moves a nonempty middle subtree; inorder, height 3 and the invariant are checked after
  every insert.
- Test B: 1000 keys inserted in descending order; checks the invariant, size, height ≤ 14
  (AVL bound for 1000 nodes) and that duplicate inserts are rejected without changing size.
