#include "silky/stl.hpp"
using namespace std;
#define int ll
signed main() {
    READ(int,N);
    Vec<int>A(N+1),B(N+1);
    read(A,B);
    Vec<Vec<int>>g(N+1);RTREE(N,g);
    Vec<plichao<-1e5,1e5>*>P(N+1);
    FOR(i,1,N)P[i]=new plichao;
    Vec<int>ans(N+1);
    auto dfs=[&](auto&&dfs,int u,int p)->void{
        for(auto v:g[u]){
            if(v==p)continue;
            dfs(dfs,v,u);
            P[u]->merge(*P[v]);
        }
        int q=P[u]->lines.empty()?0:P[u]->query(A[u]);
        ans[u]=q;
        P[u]->add({B[u],q});
    };
    dfs(dfs,1,-1);
    FOR(i,1,N)write(ans[i]);
} 
