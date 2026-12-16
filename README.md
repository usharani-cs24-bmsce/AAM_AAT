
# Network Breakdown using Disjoint Set Union (DSU) with Reverse Processing

## Problem Description

Given a network containing a set of nodes and edges, along with a sequence of edge removal operations, determine the number of connected components after each removal.

Nodes that are directly or indirectly connected belong to the same connected component.

Removing an edge may or may not disconnect the network, depending on whether alternative paths exist between the connected nodes.

## Approach: Disjoint Set Union (DSU) with Reverse Processing

The problem is solved using the Disjoint Set Union (DSU) data structure, also known as Union-Find, combined with reverse processing.

DSU efficiently manages connected components through two main operations:

- **Find:** Finds the representative (root) of a connected component.
- **Union:** Merges two different connected components.

Since DSU efficiently supports edge additions but does not directly support edge deletions, the removal operations are processed in reverse order.

## Optimizations Used

- **Path Compression:** During the Find operation, each visited node is directly connected to its root, reducing the tree height.
- **Union by Size:** The smaller component is attached to the larger component to maintain balanced trees.
- **Reverse Processing:** Instead of removing edges one by one, the algorithm initially constructs the network after all removals and then adds the removed edges back in reverse order.

## Algorithm

1. Read the number of nodes, edges, and edge removal operations.
2. Store all original edges and the sequence of removed edges.
3. Identify the edges that remain after all removal operations.
4. Initialize every node as an individual connected component.
5. Set the parent of each node to itself and initialize its size to 1.
6. Initialize the connected component count to the total number of nodes.
7. Add all remaining edges to the DSU structure.
8. Process the removed edges in reverse order.
9. For each edge, find the roots of its two endpoints.
10. If the roots are different:
    - Merge the two components using Union by Size.
    - Update the size of the resulting component.
    - Decrease the connected component count by 1.
11. Store the component count after each reverse operation.
12. Reverse the stored answers to obtain the required output order.
13. Return the connected component count after each removal operation.

## Implementation

- **Programming Language:** C
- **Data Structure:** Disjoint Set Union (DSU)
- **Techniques:** Path Compression, Union by Size, Reverse Processing
- **Supporting Arrays:**
  - Parent Array
  - Size Array
  - Edge Array
  - Removal Array
  - Answer Array
- **Counter:** Maintains the current number of connected components.

## Complexity Analysis

Let:

- `N` = Number of nodes.
- `M` = Number of edges.
- `K` = Number of edge removal operations.
- `α(N)` = Inverse Ackermann function.

| Operation | Complexity |
|---|---|
| DSU Initialization | O(N) |
| Identifying Remaining Edges | O(M) |
| Processing Remaining Edges | O(M α(N)) |
| Reverse Processing of Removals | O(K α(N)) |
| Reversing Stored Answers | O(K) |

**Overall Time Complexity:**

`O(N + (M + K) α(N))`

**Auxiliary Space Complexity:**

`O(N + M + K)`

## Working Principle

Initially, all nodes are treated as separate connected components.

The edges that are not removed are added to the DSU structure. This produces the network state after all removal operations.

Next, the removed edges are added back in reverse order. Whenever an edge connects two different components, those components are merged, and the component count decreases by one.

The component count is stored after every reverse operation. Finally, the stored answers are reversed to obtain the results corresponding to the original edge removal sequence.

## Key Concepts Learned

- Disjoint Set Union (DSU)
- Find and Union Operations
- Path Compression
- Union by Size
- Reverse Processing Technique
- Dynamic Connectivity
- Connected Components
- Efficient Edge Removal Queries
- Amortized Time Complexity
