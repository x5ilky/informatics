//https://codeforces.com/problemset/problem/868/F
#define PRAGMA
#include "silky/stl.hpp"
using namespace std;
#define int ll
signed main() {
    const int INF=1e18;
    READ(int,N,K);
    Vec<int>A(N+1);read(A);
    Vec<int>dp(N+1,INF),ndp(N+1,INF);
    TimerArray<int>freq(N+1);

    int L=1,R=0,c=0;
    auto query=[&](int l,int r){
        while(L>l)c+=freq[A[--L]]++;
        while(R<r)c+=freq[A[++R]]++;
        while(L<l)c-=--freq[A[L++]];
        while(R>r)c-=--freq[A[R--]];
    };
    auto dnc=[&](auto&&dnc,int l,int r,int tl,int tr){
        // dprint(sYELLOW"l r tl tr " sRESET "= {} {} {} {}",l,r,tl,tr);
        if(l>r)return;
        int m=(l+r)/2;
        pii best={INF,-1};
        ROF(k,min(m,tr),tl){
            query(k,m);
            chmin(best,pii{dp[k-1]+c,k});
        }
        ndp[m]=best.first;
        dnc(dnc,l,m-1,tl,best.second);
        dnc(dnc,m+1,r,best.second,tr);
    };
    FOR(i,1,N){
        query(1,i);
        dp[i]=c;
    }
    FOR(k,2,K){
        ndp.fill(INF);
        dnc(dnc,k,N,k,N);
        dp=ndp;
    }
    write(dp[N]);
}
