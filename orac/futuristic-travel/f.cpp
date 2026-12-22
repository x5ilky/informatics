#include "silky/stl.hpp"
using namespace std;
void add(){
    READ(int,N);
    Vec<Vec<int>>g(N+1);
    FOR(i,1,N-1){
        READ(int,u,v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int mxd=0;
    FOR(i,1,N)if(g[mxd].size()<g[i].size())mxd=i;

    bool allleaf=true;
    FOR(i,1,N)if(i!=mxd&&g[i].size()>1)allleaf=false;
    if(allleaf){
    }else{
        Vec<int>dep(N+1);
        auto dfs=[&](auto&&dfs,int u,int p)->void{
            for(auto v:g[u]){
                if(v==p)continue;
                dep[v]=dep[u]+1;
                dfs(dfs,v,u);
            }
        };
        dep[mxd]=0;
        dfs(dfs,mxd,-1);
    }
}
void identify(){
}
int main() {
    string MODE;cin>>MODE;
    if(MODE=="ADD"){
        READ(int,T);
        while(T--)add();
    }else if(MODE=="IDENTIFY"){
        READ(int,T);
        while(T--)identify();
    }
}
