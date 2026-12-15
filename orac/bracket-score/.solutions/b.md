# Bracket Score

https://orac2.info/problem/1913/

## Key observation

Create a stencil consisting of A's and B's.
See that every valid bracket sequence fulfilling this stencil has a way of pairing up A's together and B's together such that they all have an even gap.

## Solution
Here motivated to sort the A's and B's by their relative value and parity.
Then greedily take the best pair. 

## Proof
Proof by AC

## Complexity
O(N log N)

## Notes
