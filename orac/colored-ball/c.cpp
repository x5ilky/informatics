#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,N,Q);
    Vec<set<int>>A(N+1);
    FOR(i,1,N){
        READ(int,x);A[i].insert(x);
    }
    FOR(q,1,Q){
        READ(int,u,v);
        if(A[u].size()<A[v].size())swap(A[u],A[v]);
        A[u].merge(A[v]);
        A[v].clear();
        swap(A[u],A[v]);
        write((int)A[v].size());
    }
}
