#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,N,M,Q);
    Vec<Vec<pii>>g(N+1);
    Vec<pii>E(M+1);
    PQGT<pii>pq;
    FOR(i,1,M){
        READ(int,u,v,w);
        g[u].push_back({v,w});
        g[v].push_back({u,w});
        pq.push({w,i});
        E[i]={u,v};
    }
    DSU dsu(N+1);
    Vec<Vec<pii>>g2(N+1);
    while(pq.size()){
        auto [w,i]=pq.top();pq.pop();
        auto [u,v]=E[i];
        if(dsu[u]==dsu[v])continue;
        g2[v].push_back({u,w});
        g2[u].push_back({v,w});
        dsu(u,v);
    }
    Vec<Vec<pii>>lft(N+1,Vec<pii>(24,{0,-1}));
    Vec<int>depth(N+1);
    auto dfs=[&](auto&&dfs,int u,int p)->void{
        for(auto [v,w]:g2[u]){
            if(v==p)continue;
            lft[v][0]={w,u};
            depth[v]=depth[u]+1;
            dfs(dfs,v,u);
        }
    };
    depth[1]=0;dfs(dfs,1,-1);
    lft[1][0]={0,1};
    FOR(k,1,23)FOR(i,1,N)lft[i][k]={
        max(lft[i][k-1].first,lft[lft[i][k-1].second][k-1].first),
        lft[lft[i][k-1].second][k-1].second,
    };
    auto lca=[&](int u,int v)->int{
        if(depth[u]<depth[v])swap(u,v);
        int ans=0;
        ROF(k,23,0)if(depth[lft[u][k].second]>=depth[v])chmax(ans,(int)lft[u][k].first),u=lft[u][k].second;
        if(u==v)return ans;
        ROF(k,23,0)if(lft[u][k].second!=lft[v][k].second)
            chmax(ans,max<int>(lft[u][k].first,lft[v][k].first)),u=lft[u][k].second,v=lft[v][k].second;
        chmax(ans,max<int>(lft[u][0].first,lft[v][0].first));
        return ans;
    };
    FOR(qq,1,Q){
        READ(int,u,v,w);
        Yes(lca(u,v)>w);
    }
}
