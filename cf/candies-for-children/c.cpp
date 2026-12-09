#define PRAGMA
#include "silky/stl.hpp"
using namespace std;
#define int ll
signed main() {
    READ(int,N,L,R,K);
    R=(R-L+N)%N+1;
    int ans=-1;
    if(N<=K/N){
        for(int x=0;x<=N;x++){
            int lo=R+max(0ll,x-(N-R)-1);
            int hi=R+min(x,R);
            if(K<lo)continue;
            int v=lo+(K-lo)%(N+x);
            if(lo<=v&&v<=hi)
                chmax(ans,x);
        }
    }else{
        // i have no idea what this does but chatgpt says this is how
        // you impl the diophantine apparently ??????
        if(R<=K&&K<=2*R)
            chmax(ans,N-R+min(R,K-R+1));
        for(ll M=1;M<=(K-R)/N;M++){
            ll T=K-M*N-R;
            ll lo=max({0LL,(T+M)/(M+1),(T-R+M-1)/M});
            ll hi=min({N,T/M,(T+N-R+1)/(M+1)});
            if(lo<=hi)chmax(ans,hi);
        }
    }
    write(ans);
}
