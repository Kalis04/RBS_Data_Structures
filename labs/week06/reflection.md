# Week 6 Reflection — Linear-Probing Hash Map

Answer briefly after your implementation works.

1. Under suitable hashing and controlled load, why are lookup, insertion, and deletion described as **expected Θ(1)** rather than worst-case Θ(1)?
   The cost depends on how many slots are probed, and that depends on the keys and how
   they collide. With a good hash and a bounded load factor, the average probe length is
   a constant, so operations are Θ(1) in expectation. A bad key set can still make every
   key collide, and then one operation probes Θ(n) slots. That is why Θ(1) is not a
   worst-case guarantee.
2. Give a set of integer keys that all collide when the table capacity is 7. What happens to their probe lengths?
   Keys 10, 17, 24 (all ≡ 3 mod 7) all prefer bucket 3. Linear probing places them in
   slots 3, 4, 5, so finding them takes 1, 2 and 3 probes. Each extra colliding key adds
   one more probe, so k colliding keys give Θ(k) probe lengths. A missing key with the
   same bucket (e.g. 31) must probe 3, 4, 5, 6 until it hits Empty: 4 probes.
3. Why must lookup continue through a Deleted slot but may stop at an Empty slot?
   An Empty slot has never held an entry, so no key's probe sequence could have passed
   it. If the key existed, it would be before this slot. A Deleted slot once held an
   entry, and keys inserted after it may sit further along the same probe sequence, so
   stopping there could miss a live key.
4. Why must insert_or_assign continue probing after finding a tombstone before deciding to insert there?
   The key might already exist later in the probe sequence, past the tombstone. Inserting
   into the tombstone immediately would create a duplicate key. The insert must keep
   probing until it finds the key (then update), reaches an Empty slot, or completes a
   full cycle. Only then is the key known to be absent, and the first tombstone can be
   reused.
5. Why does increasing the load factor usually increase successful and unsuccessful probe lengths?
   Higher load means fewer Empty slots and longer clusters of occupied slots. Successful
   lookups travel further through clusters to reach their key. Unsuccessful lookups must
   reach an Empty slot to stop, and those become rare. Clusters also tend to merge and
   grow (primary clustering), so probe lengths rise sharply as the load factor
   approaches 1.
6. Why can changing the table capacity require reinserting or rehashing every live key?
   The preferred bucket is key % capacity, so a new capacity gives most keys a different
   bucket. Each key's position also depends on which slots were occupied when it was
   inserted. Copying slots by index would break the probe sequences, so every live key
   must be reinserted into the new table. Tombstones are dropped in the process.
7. How is **expected Θ(1)** hash-table lookup different from **amortized Θ(1)** dynamic-array append?
   Expected Θ(1) is an average over the hash and key distribution. A single lookup can
   still be Θ(n) if keys collide badly, and repeating the operation does not fix that.
   Amortized Θ(1) is a guarantee over any sequence of operations: an occasional append
   costs Θ(n) for reallocation, but the total for n appends is Θ(n). This holds for
   every input, with no probability involved.
8. Give one tradeoff between separate chaining and open addressing.
   Separate chaining handles load factors above 1 and makes deletion simple (no
   tombstones), but it needs a node allocation per entry and follows pointers, which
   gives poor cache locality. Open addressing keeps everything in one contiguous array
   for better locality and no per-entry allocation, but it degrades sharply at high load
   and needs tombstones for deletion.