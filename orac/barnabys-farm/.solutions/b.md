# Barnaby's Farm

https://orac2.info/problem/49/

## Key observation
You can only build a bridge from one node to its closest maxes on its left and right.

## Solution

Build the grid graph, and then for each row and column run monotonic stack.
Then simply construct the graph and run Dijkstras.

## Proof

## Complexity
V = O(RC)
E = O(RC)
O(V log (V+E))

## Notes
