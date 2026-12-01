# Week 5 Reflection — Circular Queue

Answer briefly after your implementation works.

1. Why is `enqueue` Θ(1) **worst case** in this fixed-capacity queue?
   `enqueue` computes the slot `(front_ + size_) % capacity()`, writes one value, and
   increments `size_`. That is a fixed number of steps no matter how many elements are
   stored. Capacity is fixed, so no reallocation or copying ever happens.
2. Why is `dequeue` Θ(1) worst case?
   `dequeue` only advances `front_` by one (mod capacity) and decrements `size_`.
   No elements are shifted, so the cost does not depend on n.
3. Why would a dynamically growing circular queue normally describe enqueue as **amortized Θ(1)** instead?
   When a growing queue is full, it must allocate a larger array and copy all n elements
   into it in logical order (unwrapping them). That single enqueue costs Θ(n). Because
   capacity grows geometrically (e.g., doubling), these copies are rare, and their total
   cost averages out to Θ(1) per enqueue over a sequence of operations.
4. In the expression `(front_ + i) % capacity()`, what does `i` mean: a physical index or a logical position?
   `i` is a logical position: the i-th element in queue order, counting from the front
   (0 = front). The expression converts it into a physical array index.
5. Why can the physical array still contain an old integer after `dequeue()` without that value remaining part of the logical queue?
   The queue's contents are defined by `front_` and `size_`, not by what is in the array.
   Only indices `(front_ + i) % capacity` for `0 <= i < size_` belong to the queue.
   After `dequeue`, the old slot is outside that range, so its value is ignored and
   will be overwritten by a later `enqueue`.
6. Give one practical advantage of a circular array over a linked queue.
   All elements sit in one contiguous block: no per-node allocation, no pointer
   overhead, and good cache locality.
7. Give one practical limitation of this fixed-capacity circular queue.
   Capacity is fixed at construction. Once the queue is full, `enqueue` fails, even if
   more elements are needed. Space for the full capacity is also reserved even when the
   queue is nearly empty.
8. Which of these statements belongs to the **queue ADT**, and which belongs only to our **representation**?
   - first inserted remaining element is removed first;
   - storage is a `std::vector<int>`;  **representation**
   - elements may wrap around index 0;  **representation**
   - `front()` returns the next element to be removed. **queue ADT**
