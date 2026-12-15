#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N);
    Vec<int>A(N+1),B(N+1);read(A,B);
    set<pii>a[2]{},b[2]{};
    FOR(i,1,N)a[i%2].insert({A[i]-B[i],i});
    FOR(i,1,N)b[i%2].insert({B[i]-A[i],i});
    auto rem=[&](int i){
        FOR(k,0,1){
            auto it=a[k].find({A[i]-B[i],i});
            if(it!=a[k].end())a[k].erase(it);
        }
        FOR(k,0,1){
            auto it=b[k].find({B[i]-A[i],i});
            if(it!=b[k].end())b[k].erase(it);
        }
    };
    int n=N,ans=0;
    while(n){
        int va=a[0].size()?(a[0].rbegin()->first+a[1].rbegin()->first):-1e18;
        int vb=b[0].size()?(b[0].rbegin()->first+b[1].rbegin()->first):-1e18;
        if(va>=vb){
            int i1=a[0].rbegin()->second;
            int i2=a[1].rbegin()->second;
            ans+=A[i1]+A[i2];
            rem(i1);
            rem(i2);
        }else{
            int i1=b[0].rbegin()->second;
            int i2=b[1].rbegin()->second;
            ans+=B[i1]+B[i2];
            rem(i1);
            rem(i2);
        }
        n-=2;
    }
    cout<<ans<<endl;
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜火ビミシシヘヘヘヘシシシミ丁ビせ山山せせ｜
// ｜ミヘㇵㇸ・・・・ㇸㇸㇸ一ㇵヘミビビ丁丁丁｜
// ｜ㇸ　　ㇸㇸ一一ㇸㇸㇸ・　・一ヘシヘヘヘヘ｜
// ｜・一ヘシシミシヘシヘㇵ一・・一ㇸ・　・ㇸ｜
// ｜ヘミ丁ビ火丁丁ビビビ丁シㇵㇸ　ㇸ一一一・｜
// ｜ミビせせ火ビせ山山山せ火丁シ一ㇸㇵ一ㇵシ｜
// ｜丁火山山ビ火山汎洪洪汎允山ビミㇵ・ㇸヘ一｜
// ｜丁せ允せビせ汎労李和李労洪允火ミヘヘㇵシ｜
// ｜火允允火火允洪和耗奏奏耗李汎せビ丁丁ミシ｜
// ｜山允せビ山洪李奏陽義陽耗李汎せせせせ火丁｜
// ｜汎せ丁せ汎李奏陽覇義群和洪允汎汎汎允山火｜
// ｜山ビビ山洪李奏陽陽群耗労洪労洪洪汎汎允せ｜
// ｜山ビ丁せ汎労和耗奏耗李労洪汎允山せせ山山｜
// ｜汎せ丁丁せ允洪労李李労労汎山せビ丁丁丁ビ｜
// ｜山允せ丁ミ火山允汎汎洪洪允せビミシヘヘヘ｜
// ｜ビ山允せ丁シ丁火山汎労汎山火ミヘ一・　・｜
// ｜丁火山山ビミビ山汎労労允火ミヘㇸ　ㇸ一一｜
// ｜ミビせせ火ビ山洪李労允火ミㇵ・ㇸヘシミシ｜
// ｜シ丁ビ火火山洪李労汎せ丁ㇵ　一シビ火ビミ｜
// ｜一ヘミ丁火允労和洪山ビシㇸ・ヘビ山允火ミ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
