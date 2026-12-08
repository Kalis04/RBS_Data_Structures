export const guided=[
  [
    "Shared suffix allocation",
    [
      "car"
    ],
    "insert",
    "cart",
    "Predict how many nodes are allocated."
  ],
  [
    "Mark existing internal node",
    [
      "cart"
    ],
    "insert",
    "car",
    "Will insertion allocate any nodes?"
  ],
  [
    "Duplicate insertion",
    [
      "car"
    ],
    "insert",
    "car",
    "Will size change?"
  ],
  [
    "Nonterminal path",
    [
      "car",
      "cart"
    ],
    "contains",
    "ca",
    "Does an existing path imply membership?"
  ],
  [
    "Early miss",
    [
      "car"
    ],
    "contains",
    "zebra",
    "How many child lookups?"
  ],
  [
    "Late miss",
    [
      "car",
      "cart"
    ],
    "contains",
    "carpet",
    "Where does traversal stop?"
  ],
  [
    "Complete subtree",
    [
      "car",
      "cart",
      "cat",
      "dog"
    ],
    "complete",
    "ca",
    "Predict sorted output and visited nodes."
  ],
  [
    "Complete empty prefix",
    [
      "car",
      "cat",
      "dog"
    ],
    "complete",
    "",
    "How much of the tree is visited?"
  ],
  [
    "Delete internal terminal",
    [
      "car",
      "cart"
    ],
    "erase",
    "car",
    "Which nodes remain?"
  ],
  [
    "Delete final key",
    [
      "cat"
    ],
    "erase",
    "cat",
    "Will the root remain?"
  ],
  [
    "Reject invalid input",
    [
      "dog"
    ],
    "insert",
    "ca7",
    "Predict whether a partial path is created."
  ]
];
