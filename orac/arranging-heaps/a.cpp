#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N,K);
    Vec<pii>A(N+1);read(A);
    // W aliens trick :))
    int lo=-1,hi=1e18/1e5;
    auto solve=[&](int lam){
        Vec<pii>dp(N+1,{1e18,0});
        dp[0]={0,0};
        FOR(i,1,N){
            int c=0;
            ROF(j,i,1){
                c+=(A[i].first-A[j].first)*A[j].second;
                chmin(dp[i],pii{c+lam+dp[j-1].first,dp[j-1].second+1}); 
            }
        }
        return dp[N];
    };
    while(lo+1<hi){
        int lam=(lo+hi)/2;
        if(solve(lam).second<=K)hi=lam;
        else lo=lam;
    }
    auto ans=solve(hi);
    cout<<(ans.first-K*hi)<<endl;
}
