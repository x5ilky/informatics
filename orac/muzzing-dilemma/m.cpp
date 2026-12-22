#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N);
    Vec<int>A(N+1);read(A);
    Vec<pii>B(N+1);
    FOR(i,1,N)B[i]={A[i],i};
    B.uniquify();
    using PSEG=PersistentSegtree<pii,[](){
        return pii{0,0};
    },[](pii a,pii b){
        return pii{a.first+b.first,a.second+b.second};
    },(int)4e6>;
    PSEG pseg(N);
    Vec<int>vers(N+1),ans(N+1);
    Vec<pii>pos(N+1);
    vers[0]=pseg.empty();
    FOR(i,1,N)vers[i]=pseg.add(vers[i-1],B.lower_bound({A[i],i}),{A[i],1});
    int c=0,ps=0;
    FOR(i,1,N){
        if(A[i]>=0){
            ++c;
            ps+=A[i];
        }
        pos[i]={c,ps};
    }
    auto dnc=[&](auto&&dnc,int l,int r,int optl,int optr)->void{
        if(l>r)return;
        int m=(l+r)/2;
        pii best={-1e18,-1};
        ROF(k,optr,max(optl,N-m+1)){
            auto [c,sm]=pos[k];
            int a;
            int take=max(m-(N-k),min(c,m));
            if(take==c)a=sm;
            else if(take==0)a=0;
            else{
                int idx=pseg.find_last(vers[k],N,[&](pii a){
                    return a.second>=take;
                });
                a=pseg.query(vers[k],idx,N).first;
            }
            chmax(best,pii{a,k});
        }
        ans[m]=best.first;
        dnc(dnc,l,m-1,best.second,optr);
        dnc(dnc,m+1,r,optl,best.second);
    };
    dnc(dnc,1,N,1,N);
    FOR(i,1,N)cout<<max(ans[i],0ll)<<endl;
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜ミシヘㇵ一一一ㇵヘシシシミ丁ビせ山山せせ｜
// ｜一・　　　　　　・ㇸㇸ一ㇵヘミビビ丁丁丁｜
// ｜・一ㇵㇵ一・・ㇸㇸㇸ・　・一ヘヘヘヘヘヘ｜
// ｜シシ一・・ㇵヘシシヘヘ一・　・・　　・ㇸ｜
// ｜シ一ㇸ一ヘミ丁ビビビ丁ミヘㇸㇸㇸㇸ一一ㇸ｜
// ｜ヘヘシシミビせ山山山允允せ丁シシシヘㇵシ｜
// ｜丁丁ビビビ火山汎洪洪洪汎山火ビ丁丁丁丁ミ｜
// ｜火火せせ火火允洪李和和李洪允火ミヘㇵヘシ｜
// ｜允允允山山山洪李耗群奏耗李汎山ビヘㇸ・ㇸ｜
// ｜労労労允せ汎李耗陽義陽奏李汎せ丁ヘ　ㇸㇸ｜
// ｜和洪允せ汎李耗陽慶慶群和洪允ビシㇸ一ㇵ　｜
// ｜労允火山洪和奏陽義群耗李汎せ丁ㇵ　ㇸㇸㇸ｜
// ｜洪允火せ汎労和奏奏耗李洪允火ミㇵ　一ㇵㇸ｜
// ｜労允せ火せ允洪李李李李労汎山火シ一一一ㇸ｜
// ｜和洪山せ丁火山允汎汎労洪允せビミヘヘヘヘ｜
// ｜耗李汎山ビシ丁火せせ汎洪山火ミヘ一・・・｜
// ｜奏李汎せ火ミヘミ丁ビ山允火丁ヘㇸ　ㇸ一一｜
// ｜耗労允せ火丁ヘㇵシ丁ビ火丁ㇵ・ㇸヘシミシ｜
// ｜和労允火せ丁シㇵㇵシ丁丁ㇵ　一シビ火ビミ｜
// ｜労洪允せビ火丁シヘㇵミシㇸㇸヘビ山允火ミ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
