#include "silky/stl.hpp"
using namespace std;
#define int long long
const int INF=1e18;
signed main() {
    READ(int,N);
    Vec<Vec<int>>A(N+1,Vec<int>(N+1,0));read(A);
    auto ID=[&](int r,int c){
        return (r-1)*N+c-1;
    };
    auto UNID=[&](int id){
        return pii{id/N+1,id%N+1};
    };
    Vec<Vec<pii>>g(N*N+1);
    FOR(r,1,N){
        FOR(c,1,N-1){
            READ(int,cost);
            g[ID(r,c)].push_back({ID(r,c+1),cost});
        }
    }
    FOR(r,1,N-1){
        FOR(c,1,N){
            READ(int,cost);
            g[ID(r,c)].push_back({ID(r+1,c),cost});
        }
    }
    map<int,vector<int>>As;
    FOR(r,1,N)FOR(c,1,N)As[A[r][c]].push_back(ID(r,c));
    Vec<pii>dp(N*N+1,{INF,0});
    dp[ID(1,1)]={0,0};
    for(auto&[x,v]:As){
        for(auto id:v){
            if(dp[id].first==INF||id==ID(N,N))continue;
            auto [r,c]=UNID(id);
            auto [a,s]=dp[id];
            s*=-1;
            Vec<int>d(N*N+1,INF);
            d[id]=0;
            FOR(r2,r,N){
                FOR(c2,c,N){
                    int id2=ID(r2,c2);
                    for(auto [v,w]:g[id2]){
                        d[v]=min(d[v],d[id2]+w);
                    }
                    if(id2==id)continue;
                    if(A[r2][c2]<=x&&id2!=ID(N,N))continue;
                    int mvs=(max(0ll,d[id2]-s)+x-1)/x;
                    chmin(dp[id2],pii{
                        a+mvs+r2-r+c2-c,
                        -(s+mvs*x-d[id2])
                    });
                }
            }
        }
    }
    cout<<dp[ID(N,N)].first<<endl;
}
