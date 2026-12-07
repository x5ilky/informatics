#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,N,K,D);
    Vec<Vec<int>>g(N+1);
    RTREE(N,g);
    Vec<Vec<int>>A(D+1,Vec<int>(N+1));
    FOR(i,1,D)read(A[i]);
    Vec<int>good(N+1),bad(N+1);

    auto dfs=[&](auto&&dfs,int u,int p)->void{
        good[u]=A[D][u];
        for(auto v:g[u]){
            if(v==p)continue;
            dfs(dfs,v,u);
        }
    };
    dfs(dfs,1,-1);
    A[0][1]=N;
    ROF(dd,D-1,0){
        auto dfs1=[&](auto&&dfs1,int u,int p)->int{
            int gc=0;
            for(auto v:g[u]){
                if(v==p)continue;
                gc+=dfs1(dfs1,v,u);
            }
            int d=A[dd][u]-A[dd+1][u];
            if(d<0){
                if(bad[u]>=-d){
                    bad[u]-=-d;
                    d=0;
                }
                if(bad[u]<-d){
                    d+=bad[u];
                    bad[u]=0;
                }
                if(good[u]>=-d){
                    gc+=-d;
                    good[u]-=-d;
                    d=0;
                }
                if(good[u]<-d){
                    d+=good[u];
                    good[u]=0;
                }
            }
            if(d>0){
                if(gc>=d){
                    gc-=d;
                    d=0;
                    good[u]+=d;
                }
                if(gc<d){
                    d-=gc;
                    good[u]+=gc;
                    gc=0;
                }
                if(d>0){
                    bad[u]+=d;
                    d=0;
                }
            }
            assert(d==0);
            assert(good[u]+bad[u]==A[dd][u]);
            return gc;
        };
        dfs1(dfs1,1,-1);
    }
    dcheck(good);
    dcheck(bad);
}
