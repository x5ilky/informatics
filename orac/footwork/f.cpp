#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    int N,K;cin>>N>>K;
    Vec<int>A(N+1),B(N+1);
    read(A,B);
    Vec<Vec<pii>>g(2*N+1);
    int ans=0;
    FOR(i,1,N){
        ans+=max(0ll,A[i])+max(0ll,B[i]);
    }
    ans+=min(0ll,A[1])+min(0ll,B[1]);
    if(N>1)ans+=min(0ll,A[N])+min(0ll,B[N]);
    FOR(i,1,N){
        int w=(i==1||i==N)?0:max(0ll,-A[i]);
        g[i].push_back({min(i+K,N)+N,w});
        if(i>1)g[i].push_back({i-1,0});
    }
    FOR(i,1,N){
        int w=(i==1||i==N)?0:max(0ll,-B[i]);
        g[N+i].push_back({min(i+K,N),w});
        if(i>1)g[N+i].push_back({N+i-1,0});
    }
    PQGT<pii>pq;
    Vec<int>dist(2*N+1,1e18);
    dist[1]=dist[N+1]=0;
    pq.push({0,1});
    pq.push({0,N+1});
    while(pq.size()){
        auto [d,u]=pq.top();pq.pop();
        if(d!=dist[u])continue;
        for(auto [v,w]:g[u]){
            if(d+w<dist[v]){
                dist[v]=d+w;
                pq.push({dist[v],v});
            }
        }
    }
    cout<<ans-min(dist[N],dist[2*N])<<"\n";
}
