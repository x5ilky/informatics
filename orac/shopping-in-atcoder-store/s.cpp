#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N,M);
    Vec<int>A(N+1),B(M+1),ans(M+1);read(A,B);
    A.sort();
    Vec<pii>B2(M+1);
    FOR(i,1,M)B2[i]={B[i],i};
    B2.sort();
    auto dnc=[&](auto&&dnc,int l,int r,int optl,int optr){
        if(r<l)return;
        int m=(l+r)/2;
        pii best={-1e18,-1};
        FOR(k,optl,optr)chmax(best,pii{(A[k]+B2[m].first)*(N-k+1),k});
        ans[B2[m].second]=best.first;
        dnc(dnc,l,m-1,best.second,optr);
        dnc(dnc,m+1,r,optl,best.second);
    };
    dnc(dnc,1,M,1,N);
    write(ans);
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜允山せ火ビ丁ミシシシシミ丁ビ火山允汎允允｜
// ｜火ビ丁ミヘㇵ一ㇸㇸㇸ一ㇵヘシ丁ビせ火火火｜
// ｜シヘㇵㇸ　　・ㇸㇸ・　　ㇸㇵシ丁ミミミミ｜
// ｜・　　ㇸㇵヘヘシヘヘㇵㇸ　・ㇵㇵ一一一ㇵ｜
// ｜ㇸ一ㇵシミ丁ビ丁丁丁ミヘㇵ・・　　　　　｜
// ｜ヘシ丁丁火ビビせせせ火ビ丁ヘ一一ㇵヘヘㇵ｜
// ｜ミビ火せせビせ允汎汎汎允せビミㇵ　ㇵヘㇵ｜
// ｜ビせ山せせ火允洪労李李労洪允火ミㇵ　一ミ｜
// ｜せ允山山火山汎李耗奏奏耗李汎山ビシㇸㇸシ｜
// ｜汎允山火せ汎李耗陽義陽奏李洪山ビヘ・一シ｜
// ｜允せせせ汎李耗陽覇慶陽耗労允火ミ一ㇸヘ丁｜
// ｜山允ビ山洪和奏義慶義奏和洪山ビヘ・一シシ｜
// ｜せ允火せ汎労耗群群群耗李汎せ丁ヘ　一ミヘ｜
// ｜允せ山ビせ汎労和和和李労汎せ丁ヘ・一ミㇵ｜
// ｜洪山せせ丁火山汎洪労洪汎允せ丁ヘㇸ一ㇵ一｜
// ｜汎允火せせ丁ビせ山允允山せビミㇵ・・　　｜
// ｜允汎せビせ火ミ丁ビ火火火丁シㇵㇸ　ㇸ一一｜
// ｜山允火丁火火丁シシシシ丁丁ㇵ　ㇸヘミミシ｜
// ｜せ山火ミ丁ビ火丁シヘヘシㇵ　一シビ火火ミ｜
// ｜ビ火火ミヘシミミミシヘ一・ㇸシビ山允火ミ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
