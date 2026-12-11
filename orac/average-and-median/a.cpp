#include "silky/stl.hpp"
using namespace std;
using ld=long double;
#define int long long
signed main() {
    READ(int,N);
    Vec<int>A(N+1);read(A);
    cout<<fixed<<setprecision(13);
    {
        ld lo=0,hi=1e18;
        while(hi-lo>1e-8){
            ld mid=lo+(hi-lo)/2;
            Vec<ld>B(N+1);
            FOR(i,1,N)B[i]=A[i]-mid;
            Vec<ld>dp(N+1,0);
            FOR(i,1,N){
                dp[i]=dp[i-1];
                if(i>1)chmax(dp[i],dp[i-2]);
                dp[i]+=B[i];;
            }
            if(max(dp[N],dp[N-1])>=0)lo=mid;
            else hi=mid;
        }
        cout<<lo<<endl;
    }
    {
        int lo=0,hi=1e18;
        while(lo+1<hi){
            int mid=lo+(hi-lo)/2;
            Vec<int>B(N+1);
            FOR(i,1,N)B[i]=(A[i]<mid?-1:1);
            Vec<int>dp(N+1,0);
            FOR(i,1,N){
                dp[i]=dp[i-1];
                if(i>1)chmax(dp[i],dp[i-2]);
                dp[i]+=B[i];;
            }
            if(max(dp[N],dp[N-1])>0)lo=mid;
            else hi=mid;
        }
        cout<<lo<<endl;
    }
}
