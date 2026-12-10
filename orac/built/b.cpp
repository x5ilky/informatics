#include <silky/stl.hpp>
using namespace std;
#define int long long
signed main() {
    READ(int,N);
    Vec<pii>A(N+1);read(A);
    A.sort();
    A.erase(unique(A.begin()+1,A.end()),A.end());
    map<int,vector<int>>X,Y;
    N=A.size()-1;
    FOR(i,1,N){
        X[A[i].first].push_back(i);
        Y[A[i].second].push_back(i);
    }
    Vec<Vec<pii>>g(N+1);
    for(auto&XX:{X,Y}){
        auto it=XX.begin();
        while(it!=XX.end()){
            auto[x,i]=*it;
            if(i.size()>1){
                for(int j=1;j<i.size();j++){
                    g[i[0]].push_back({i[j],0});
                    g[i[j]].push_back({i[0],0});
                }
            }
            if(it!=XX.begin()){
                g[i[0]].push_back({prev(it)->second[0],x-prev(it)->first});
                g[prev(it)->second[0]].push_back({i[0],x-prev(it)->first});
            }
            if(next(it)!=XX.end()){
                g[i[0]].push_back({next(it)->second[0],next(it)->first-x});
                g[next(it)->second[0]].push_back({i[0],next(it)->first-x});
            }
            it++;
        }
    }
    Vec<int>dist(N+1,1e18),seen(N+1,0);
    PQGT<pii>pq;
    dist[1]=0;pq.push({0,1});
    int ans=0;
    dcheck(g);
    while(pq.size()){
        auto [d,u]=pq.top();pq.pop();
        if(d>dist[u])continue;
        if(!seen[u])seen[u]=1,ans+=d;
        for(auto[v,w]:g[u]){
            if(w<dist[v]){
                dist[v]=w;
                pq.push({w,v});
            }
        }
    }
    cout<<ans<<endl;
}
