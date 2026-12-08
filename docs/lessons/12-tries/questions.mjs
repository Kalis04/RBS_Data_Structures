export const questions=[
  [
    "What does a root-to-node path spell?",
    [
      "A prefix",
      "A hash bucket",
      "A sorted integer"
    ],
    0,
    "Each edge extends the prefix by one character."
  ],
  [
    "What marks a stored key?",
    [
      "A leaf only",
      "A terminal marker",
      "A parent pointer"
    ],
    1,
    "Internal nodes can be terminal."
  ],
  [
    "Incoming edges of a nonroot node?",
    [
      "Zero",
      "One",
      "Any number"
    ],
    1,
    "A trie is a rooted tree."
  ],
  [
    "Insert cart when car exists. New nodes?",
    [
      "Four",
      "Three",
      "One"
    ],
    2,
    "Only t is missing."
  ],
  [
    "Insert an existing key. Size?",
    [
      "Increases",
      "Unchanged",
      "Decreases"
    ],
    1,
    "Size counts distinct keys."
  ],
  [
    "Insert cat when car exists. Shared prefix?",
    [
      "ca",
      "car",
      "cat"
    ],
    0,
    "Both share c and a."
  ],
  [
    "Dictionary car, cart: contains ca?",
    [
      "True",
      "False"
    ],
    1,
    "Path exists but is not terminal."
  ],
  [
    "Same dictionary: starts_with ca?",
    [
      "True",
      "False"
    ],
    0,
    "Prefix lookup ignores terminal status."
  ],
  [
    "Is empty prefix valid?",
    [
      "Yes",
      "No"
    ],
    0,
    "It identifies the permanent root."
  ],
  [
    "Which yields sorted completion?",
    [
      "DFS with ordered children, terminal first",
      "BFS",
      "Reverse alphabetical DFS"
    ],
    0,
    "Shorter matching keys precede extensions."
  ],
  [
    "complete(car) for car, cart, cat?",
    [
      "car only",
      "car, cart",
      "cart, cat"
    ],
    1,
    "Both keys begin with car."
  ],
  [
    "Why can completion be expensive?",
    [
      "It emits results",
      "Prefix always long",
      "Root always terminal"
    ],
    0,
    "Traversal and output contribute to cost."
  ],
  [
    "Delete car when cart exists. Pruned nodes?",
    [
      "Zero",
      "One",
      "Three"
    ],
    0,
    "r still owns t."
  ],
  [
    "Delete cart after car, with cat remaining. Pruned nodes?",
    [
      "Zero",
      "Two",
      "Four"
    ],
    1,
    "t and r go; ca remains."
  ],
  [
    "When can a nonroot node be pruned?",
    [
      "Whenever nonterminal",
      "Whenever childless",
      "Nonterminal and childless"
    ],
    2,
    "Both conditions are necessary."
  ],
  [
    "Delete a missing key. Size?",
    [
      "Unchanged",
      "Decreases"
    ],
    0,
    "No stored key was removed."
  ],
  [
    "Successful dense exact search costs?",
    [
      "Θ(L)",
      "Θ(N)",
      "Θ(MA)"
    ],
    0,
    "One child access per character."
  ],
  [
    "Variable-alphabet insertion worst case?",
    [
      "O(LA)",
      "O(A) regardless of L",
      "O(1)"
    ],
    0,
    "New arrays initialize A slots."
  ],
  [
    "Unsuccessful lookup always examines L characters?",
    [
      "Yes",
      "No"
    ],
    1,
    "Stop at first missing edge."
  ],
  [
    "Edges in M-node trie?",
    [
      "M",
      "M−1",
      "MA"
    ],
    1,
    "One incoming edge per nonroot."
  ],
  [
    "Dense node child slots?",
    [
      "A",
      "d",
      "L"
    ],
    0,
    "One slot for every alphabet symbol."
  ],
  [
    "Sparse ordered map lookup for d children?",
    [
      "O(log d)",
      "Guaranteed O(1)",
      "O(MA)"
    ],
    0,
    "Balanced ordered map searches by label."
  ],
  [
    "Natural choice for autocomplete?",
    [
      "Trie",
      "Unindexed hash set",
      "Stack"
    ],
    0,
    "Locate a subtree directly."
  ],
  [
    "Why is string hashing not free?",
    [
      "Hashing may process characters",
      "Hash tables always sort keys",
      "Each key needs a trie"
    ],
    0,
    "Hashing and equality depend on string length."
  ]
,
["Five keys car, cart, cat, dog, dot: nodes including root?",["9","10","11"],1,"Nine distinct nonempty prefixes plus the root."],
["Insert car after cart. Allocations?",["0","1","3"],0,"car already exists as a path; only its terminal flag changes."],
["Keys a, at, ate; delete at then ate. Nodes pruned in total?",["0","1","2"],2,"Deleting at clears a marker; deleting ate prunes e and t, retaining a."],
["Which insertion order gives fewer logical nodes for a fixed distinct key set?",["Ascending","Descending","Neither"],2,"The final canonical trie is determined by the prefix set."],
["M=10, A=26: non-null child slots?",["9","10","260"],0,"A rooted tree has M−1 edges."],
["M=10, A=26, p=8: unused pointer payload bytes?",["2008","2080","72"],0,"(260−9)×8 = 2008 bytes."],
["Valid 12-character key misses at the first edge after full validation. Traversal vs validation?",["1 and 12","12 and 1","1 and 1"],0,"Traversal stops early; validation scanned all characters."],
["Insertion allocates K dense nodes. Cost?",["Θ(L+KA)","Θ(MA) always","Θ(K) always"],0,"Validation and traversal cost Θ(L); initialization adds Θ(KA)."],
["Why does completing an empty prefix sometimes cost more than a long one?",["It can visit the whole trie","It must allocate a root","It is an invalid input"],0,"Output and visited nodes matter independently of prefix length."],
["Query car against single compressed edge cart: exact membership?",["Yes","No, but it is a prefix","No prefix either"],1,"The query ends inside an edge and is not terminal."],
["Routes ε, 10, 101; destination 10101. Selected route?",["ε","10","101"],2,"Choose the deepest stored prefix encountered."],
["Precomposed ā and a + combining macron: what can make canonical equivalents identical?",["NFC normalization","ASCII indexing","Sorting code units"],0,"Normalize keys and queries consistently; byte sequences differ before normalization."]
];
