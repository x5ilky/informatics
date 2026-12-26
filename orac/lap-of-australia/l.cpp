#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N,K,Q);
    Vec<int>d(N+1);read(d);
    Vec<int>ps(2*N+1);
    FOR(i,1,N)ps[i]=ps[i-1]+d[i];
    FOR(i,N+1,2*N)ps[i]=ps[i-1]+d[i-N];
    Vec<Vec<pii>>lift(N+1,Vec<pii>(41));
    FOR(i,1,N){
        int dst=upper_bound(ps.begin()+i,ps.begin()+i+N+1,ps[i-1]+K)-ps.begin()-1;
        lift[i][0]=pii{ps[dst]-ps[i-1],(dst)%N+1};
    }
    FOR(k,1,40){
        FOR(i,1,N){
            lift[i][k].first=lift[i][k-1].first+lift[lift[i][k-1].second][k-1].first;
            lift[i][k].second=lift[lift[i][k-1].second][k-1].second;
        }
    }
    while(Q--){
        READ(int,s,R);
        int dist=0;
        ROF(k,40,0){
            if(R&(1ll<<k)){
                dist+=lift[s][k].first;
                s=lift[s][k].second;
            }
        }
        cout<<dist<<endl;
    }
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜ビミシシヘヘヘシミシシミミ丁ビせ山汎汎洪｜
// ｜ヘㇵㇸ・・・・ㇸ一ㇸ一一ㇵヘミ丁火せせ山｜
// ｜　　ㇸㇸ一ㇸㇸ　・・・　・一ヘミ丁丁ビ火｜
// ｜ㇵヘシシシシㇵヘヘヘㇵ一・　一ㇵㇵヘシ丁｜
// ｜ミ丁ビビミシミ丁ビ丁丁シヘㇸ　　　・一ヘ｜
// ｜ビせせ火ミ丁火せ山山せ火丁シㇵㇸ一ㇸ・・｜
// ｜せ允山火丁ビせ允汎洪汎允山火丁ヘ・一ヘ一｜
// ｜山汎允山せ火允洪労李李李洪允せ丁ヘ・一ミ｜
// ｜洪労労汎山山汎李耗奏奏耗李洪山ビシ一ㇸシ｜
// ｜和李汎山せ汎李耗群義陽奏和洪山ビシㇸ一シ｜
// ｜李洪汎山允労耗群慶慶陽耗労允火ミㇵ・ヘ丁｜
// ｜李洪山せ汎李耗陽義陽奏李洪山ビヘㇸ一ミシ｜
// ｜労汎せ火允労和奏奏奏和労汎せ丁ヘ・ㇵミヘ｜
// ｜李汎せ丁火允洪労李和李洪允せ丁ヘヘㇵミㇵ｜
// ｜和洪山ビミ火山汎洪洪洪汎山火丁ミシヘヘヘ｜
// ｜奏李汎せ丁せ允洪李和李汎山ビミヘ一・　・｜
// ｜奏李洪山ビ山洪李耗和労允火ミヘㇸ　ㇸ一一｜
// ｜和李汎山山洪李奏耗労允火ミㇵ・ㇸヘシミシ｜
// ｜李労汎山汎李耗耗李汎せ丁ㇵ　一シビ火ビミ｜
// ｜李汎山せ汎李耗和洪山ビシㇸㇸヘビ山允火ミ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
