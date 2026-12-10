#include "silky/stl.hpp"
#include <bit>
using namespace std;
int main() {
    READ(int,N);
    Vec<string>S(N);
    FOR(i,0,N-1)cin>>S[i];
    Vec<Vec<int>>dp(1<<N,Vec<int>(26,0));
    FOR(i,0,N-1)dp[1<<i][S[i].front()-'a']=1;
    Vec<Vec<int>>sub(N+1);
    FOR(i,0,(1<<N)-1)
        sub[popcount((unsigned)i)].push_back(i);
    FOR(k,2,N){
        for(int mask:sub[k]){
            FOR(i,0,N-1){
                if(!(mask>>i&1))continue;
                int a=S[i].front()-'a';
                int b=S[i].back()-'a';
                if(!dp[mask^(1<<i)][b])
                    dp[mask][a]=1;
            }
        }
    }
    bool win=false;
    FOR(c,0,25)win|=dp[(1<<N)-1][c];
    cout<<(win?"First":"Second")<<endl;
}
