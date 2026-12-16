# Zagrade

https://orac2.info/problem/1209/

## Key observation

Consider some bracket sequence `)())()(()(`

We note that by repeatedly removing `()` from a bracket sequence, the ending sequence must become `))))))((((((`,
where we can now find the remaining unknown brackets simply with the fact that there are equal amounts of both types.


## Solution

We can scan through the sequence finding `()`'s.
Lets call this function f(N) = N - 1 - y + ...;
When we do this query, `x()xxxx()xxx()x` we gain this information by querying [i, i+1] repeatedly.

f(N) = N - 1 - y + f(y + 1)

We can see that the limiting case becomes f(N) = N - 1.

## Proof

## Complexity

Query complexity: O(N - 1)
Time complexity: O(N)

## Notes
