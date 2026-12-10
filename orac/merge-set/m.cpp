#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,N,M);
    Vec<Vec<int>>A(N+1),S(M+1);
    Vec<int>dist(N+1,-1);
    queue<int>bfs;
    FOR(i,1,N){
        READ(int,X);
        A[i]=Vec<int>(X+1);read(A[i]);
        FOR(j,1,X){
            S[A[i][j]].push_back(i);
            if(A[i][j]==1)dist[i]=1,bfs.push(i);
        }
    }
    while(bfs.size()){
        auto u=bfs.front();bfs.pop();
        FOR(i,1,A[u].size()-1){
            for(auto v:S[A[u][i]]){
                if(dist[v]==-1){
                    dist[v]=dist[u]+1;
                    bfs.push(v);
                }
            }
            S[A[u][i]].clear();
        }
    }
    int ans=1e9;
    FOR(i,1,N){
        FOR(j,1,A[i].size()-1)if(A[i][j]==M&&dist[i]!=-1)chmin(ans,dist[i]-1);
    }
    cout<<(ans==(int)1e9?-1:ans)<<endl;
}
