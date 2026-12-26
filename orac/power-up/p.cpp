#include "silky/stl.hpp"
#include "atcoder/all"
using mint=atcoder::modint998244353;
using namespace std;
int main() {
    READ(int,N);
    // const int MAX=11;
    const int MAX=2e5+50;
    Vec<int>cnt(MAX+1);
    FOR(i,1,N){
        READ(int,a);cnt[a]++;
    }
    Vec<Vec<mint>>dp(MAX+1);
    Vec<Vec<mint>>pdp(MAX+1);
    dp[0].resize(1);
    pdp[0].resize(1);
    dp[0][0]=1;
    pdp[0][0]=1;
    FOR(i,1,MAX){
        int pc=dp[i-1].sz()-1;
        if(pc>0)pc/=2;else pc=0;
        dp[i].resize(cnt[i]+pc+1);
        pdp[i].resize(cnt[i]+pc+1);
        FOR(j,0,pc){
            dp[i][cnt[i]+j]=pdp[i-1].back();
            if(j>0)dp[i][cnt[i]+j]-=pdp[i-1][j*2-1];
        }
        pdp[i][0]=dp[i][0];
        FOR(j,1,cnt[i]+pc)pdp[i][j]=pdp[i][j-1]+dp[i][j];
    }
    cout<<dp[MAX].sum(0).val()<<endl;
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜ヘヘヘヘシシ丁ミミミミミミミミ丁ビ火せ允｜
// ｜・　　・ㇸ一ㇵㇵ一一一一一一ㇵヘシ丁ビせ｜
// ｜一一一ㇸ　・　　　　　　　　　ㇸㇵシ丁火｜
// ｜ミミシヘ一ㇸㇵㇵヘㇵㇵヘㇵㇵㇸ　・ㇵシビ｜
// ｜火火ビ丁シシミ丁丁丁ミヘ一一ヘㇵ・・ㇵシ｜
// ｜允允山せ火ビせ山山せせ火ビミㇵ一ヘ一　ㇸ｜
// ｜労労洪允火允汎允汎汎汎允せビ丁シ一ㇵヘ一｜
// ｜和和洪允允汎允洪労李李労汎山火ミヘ一ㇵシ｜
// ｜奏和李労洪山洪李耗奏耗和労汎せ丁ヘ・ㇸシ｜
// ｜奏奏耗李洪洪李奏陽陽群耗李汎せ丁ㇵㇸ一シ｜
// ｜義陽奏和洪李奏陽覇義群和洪山ビシㇸ一ヘ丁｜
// ｜覇義奏李洪和群義義陽耗李汎せ丁ㇵ　一シシ｜
// ｜覇陽奏李洪和奏奏群奏和労允火ミㇵ　一シヘ｜
// ｜義陽奏和洪洪和奏和和李洪允せビシ一一シㇵ｜
// ｜奏奏耗李洪允洪労和李労汎山火ミヘㇵヘㇵヘ｜
// ｜耗和李労汎山山允洪洪洪汎せ丁シㇵ一・　　｜
// ｜奏李洪洪山火ビせ山山山山火ミヘㇸ　ㇸ一一｜
// ｜耗李汎せ火ビミ丁ビビビ火ミㇵ　ㇸヘシミシ｜
// ｜李労允せ丁ヘヘシシミシミㇵ　一シビ火ビミ｜
// ｜汎汎允山ビミヘㇵミビヘ一ㇸㇸヘビ山允火ミ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
