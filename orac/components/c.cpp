#include "silky/stl.hpp"
#include "atcoder/all"
using namespace std;
using mint=atcoder::modint998244353;
int main() {
    READ(int,N);
    Vec<Vec<int>>g(N+1);
    FOR(i,1,N-1){
        READ(int,u,v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    Vec<int>sz(N+1,1);
    Vec<Vec<Vec<mint>>>dp(N+1,Vec<Vec<mint>>(2,Vec<mint>(2)));
    auto dfs=[&](auto&&dfs,int u,int p)->void{
        sz[u]=1;
        dp[u][0][0]=1;
        dp[u][1][1]=1;
        for(auto v:g[u]){
            if(v==p)continue;
            dfs(dfs,v,u);
            Vec<Vec<mint>>ndp(sz[u]+sz[v]+1,Vec<mint>(2));
            ROF(i,sz[u],0){
                FOR(j,0,sz[v]){
                    ndp[i+j][0]+=dp[u][i][0]*(dp[v][j][0]+dp[v][j][1]);
                    ndp[i+j][1]+=dp[u][i][1]*dp[v][j][0];
                    if(i&&j)ndp[i+j-1][1]+=dp[u][i][1]*dp[v][j][1];
                }
            }
            sz[u]+=sz[v];
            dp[u]=ndp;
        }
    };
    dfs(dfs,1,-1);
    FOR(i,1,N){
        write((dp[1][i][0]+dp[1][i][1]).val());
    }
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜一一一一ㇵヘシミシシシミミ丁火せ允汎汎洪｜
// ｜　　　　　ㇸㇵ一一ㇸ一一ㇵシミビせせ山山｜
// ｜ヘヘㇵ一ㇸ　　　・・　　ㇸ一ヘ丁丁丁ビ火｜
// ｜丁丁ミシヘ一ㇵヘヘヘㇵㇸ　・ㇵㇵヘヘミ丁｜
// ｜せせ火ビ丁シ丁丁丁丁ミシㇵ・　　・ㇸㇵヘ｜
// ｜汎汎允せビビ火せせせせビミヘ一・一ㇸ　・｜
// ｜李労汎せ丁火山允汎汎汎允せビミㇵㇸㇵヘ一｜
// ｜耗労汎せ丁せ允洪李李李労汎山火ミㇵ・一シ｜
// ｜和労允火火山洪李耗奏奏和労汎せ丁ヘ・・ヘ｜
// ｜李汎せ火山洪李奏陽陽群耗労汎せ丁ㇵ　ㇸシ｜
// ｜洪山せせ汎李耗陽覇義群和洪山ビシㇸ一ㇵミ｜
// ｜汎せビ山洪李奏陽義群耗労汎せ丁ㇵ　ㇸシシ｜
// ｜汎せ火せ汎李耗奏奏耗李洪允火ミ一　一シヘ｜
// ｜労汎允山山汎労和李李労汎山火ミㇵ　一シㇵ｜
// ｜和李洪山火せ允洪労労汎允山ビミㇵ・一ヘ一｜
// ｜耗和洪允火丁火山允汎汎允せ丁シ一・・　　｜
// ｜耗李汎允山ビ丁ビ火せせ火ビミヘㇸ　ㇸ一一｜
// ｜和洪山火ビミヘミミ丁ミミヘㇵ・ㇸヘシミシ｜
// ｜労允火ミヘ一一ㇵㇵㇵㇵㇸ・　一シビ火ビビ｜
// ｜洪山ビヘ・　　　　　　・一ヘヘビ山允火山｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
