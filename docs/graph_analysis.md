# Graph Theory Laboratory

## Objective
This lab introduces a simple graph representation and explores core graph operations and algorithms.

## Required operations
Students must implement:

- addVertex O(1)
- addEdge O(degrees)
- removeVertex O(V + E)
- removeEdge O(degrees)
- containsVertex O(1)
- containsEdge O(degrees)
- neighbors O(E log E)
- weight O(1)
- BFS O((V+E) log V)
- DFS O((V+E) log V)
- hasPath O((V+E) log V)
- shortestPath O((V+E) log V)

## Analysis expectations
Students should explain:

- the adjacency list representation and its benefits;
The biggest win is the space you save on sparse graphs
- the time complexity of graph traversal operations;
Done above.
- the difference between BFS and DFS;
BFS explores by levels from a node, DFS explore an entire path and it's paths recursively.
- why shortest path is more complex than connectivity testing;
Shortest path, for example on a Weighted DAG, has to account for weight, direction, AND has to make sure there are no cycles when compared to connectivity / reachability testing which just tests if i and reach j through intermediate nodes while respecting direction, it can simply ignore weight.
- how edge weights affect shortest path calculations;
A negative edge from A- B - C for example A +2 -> -2 B-> -2 C, will be cheaper than one edge from A + 2-> + 6. We have to account not only for amount of edges, but the cost of moving between each. A shortest path has to account for this weight. For example with bellman-ford, we run (v for vertices)V-1 relaxations to account for negative weighted cycles and to account for negative weights, to ensure the Lowest weight paths while avoiding negative weight cycles.
- how graph algorithms scale for large networks.
It can be used to ensure proper flow of data, going thru "prerequisites" before reaching it's end node.

## Big-O focus
Students should discuss:

- vertex insertion and lookup cost;
- adjacency list traversal cost;
- BFS and DFS complexity;
- path detection and shortest-path complexity;
- space complexity for a sparse graph representation.

## Short writing prompt
Explain why adjacency lists are often preferred over adjacency matrices for sparse graphs, and describe a scenario where a weighted graph is more realistic than an unweighted one.

You'd want to use a adjacecny matrix over a  adjacency list when the graph is dense since using an adjacency list on a sparse graph wastes space in the matrix. Since there was less connections, there will be more '0' spaces. A weighted graph is better for paths and descision making. When you have to "weigh" choices to find the most optimal path, say for constructing a road, a weighted graph is much better than a unweighted one since it accounts for "cost" (weight) on every "desicion" (edge).
