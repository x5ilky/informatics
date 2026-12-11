#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,N,M,Q);
    DSU dsu(N);
    Graph<1>g(N);
    FOR(i,1,M){
        READ(int,u,v,w);
        g(u,v,w);
        dsu(u,v);
    }
    int comps=0;
    map<int,int>C;
    Vec<Vec<int>>comp(N+1);
    FOR(i,1,N){
        if(C.find(dsu[i])==C.end())C[dsu[i]]=++comps;
        comp[dsu[i]].push_back(i);
    }
    for(auto c:comp){
        Graph<1>g(c.size());
    }
}
