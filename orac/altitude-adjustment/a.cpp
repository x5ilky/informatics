#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N,K);
    Vec<int>A(N+1);read(A);
    A.sort();
    Vec<int>psA=A.ps();
    auto solve=[&](int lam){
        Vec<pii>dp(N+1,{1e18,0});
        dp[0]={0,0};
        FOR(i,1,N){
            ROF(j,i,1){
                int m=(j+i)/2;
                int c=A[m]*(m-j+1)-(psA[m]-psA[j-1])+(psA[i]-psA[m])-A[m]*(i-m);
                chmin(dp[i],pii{c+lam+dp[j-1].first,dp[j-1].second+1}); 
            }
        }
        return dp[N];
    };
    {
        int i=N,j=1;
        int m=(j+i)/2;
        int c=A[m]*(m-j+1)-(psA[m]-psA[j-1])+(psA[i]-psA[m])-A[m]*(i-m);
        if(c<=K){
            cout<<1<<endl;
            return 0;
        }
    }
    int lo=-1,hi=1e18/1e5;
    while(lo+1<hi){
        int lam=(lo+hi)/2;
        auto [v,x]=solve(lam);
        if(v-lam*x>K)hi=lam;
        else lo=lam;
    }
    auto [v,x]=solve(hi);
    cout<<(v-K+hi-1)/hi<<endl;
}
