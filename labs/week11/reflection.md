# Week 11 — Reflection

1. State worst-case time for edge lookup, insertion and removal for both representations; justify the duplicate-check cost.
Matrix: lookup, insertion and removal are Θ(1), since each is one cell read/write
(two for undirected). List: lookup is O(deg(u)). Insertion is O(deg(u)) because
the duplicate check scans the unsorted bucket before an amortized O(1) push_back.
Removal is O(deg(u)) (directed) or O(deg(u) + deg(v)) (undirected) to find the entries;
swap-and-pop then removes each in O(1).

2. Explain why sorted `neighbors` output costs more than raw list iteration. Compare with matrix row scanning.
Sorted output copies d neighbours (O(d)) and sorts them (O(d log d)), while raw
iteration is just O(d). A matrix row scan is always Θ(V) regardless of degree, but it
produces ascending order for free.

3. For V=10,000 and E=20,000, estimate byte-matrix cell memory and directed-list adjacency entries (ignore container overhead). Which representation would you choose for frequent neighbour scans?
Matrix: V² = 10⁸ cells ≈ 100 MB at one byte each. Directed list: E = 20,000 entries
(plus 10,000 buckets). For frequent neighbour scans I would choose the list: average
degree is 2, so a scan touches ~2 entries instead of 10,000 matrix cells.

4. What invariant fails if an undirected insertion updates only one endpoint? How does a self-loop affect logical edge count?
Symmetry fails: for an undirected graph, v ∈ adj[u] ⇔ u ∈ adj[v] (matrix[u][v] ==
matrix[v][u]). Updating one endpoint makes has_edge(u,v) and has_edge(v,u) disagree.
A self-loop is one logical edge: edge_count increases by 1 and it is stored once.

5. Describe one test that distinguishes a directed graph from an undirected graph.
Add edge (0,1) and check has_edge(1,0) and neighbors(1): undirected gives true and {0};
   directed gives false and {}.
