#define PRAGMA
#include "silky/stl.hpp"
using namespace std;
int main() {
    fastio();
    READ(int,N);
    Vec<int>pos;Vec<pii>pos2;
    map<int,int>_r;
    Vec<ai3>P(N+1);
    FOR(i,1,N){
        READ(int,a,b,w);
        P[i]={a,b,w};
        _r[a]=_r[b]=w;
        pos.push_back(a);
        pos.push_back(b);
        pos2.push_back({w,i});
    }
    pos.sort(0);
    pos2.sort(0);
    pos.erase(unique(pos.begin(),pos.end()),pos.end());
    pos2.erase(unique(pos2.begin(),pos2.end()),pos2.end());
    map<int,int>COORD;
    map<pii,int>COORD2;
    map<int,pii>UNCOORD2;
    {
        int c=1;
        for(auto v:pos)COORD[v]=c++;
    }
    {
        int c=1;
        for(auto v:pos2)UNCOORD2[COORD2[v]=c++]=v;
    }
    Vec<int>M(2*N+1);
    FOR(i,1,N){
        auto [a,b,w]=P[i];
        M[COORD[a]]=COORD2[pii{w,i}];
        M[COORD[b]]=COORD2[pii{w,i}];
    }
    // dcheck(M);
    READ(int,Q);
    const int B=450;
    struct qry{
        int l,r,idx;
        bool operator<(qry o)const{
            if(l/B!=o.l/B)return pii{l,r}<pii{o.l,o.r};
            return (l/B&1)?(r<o.r):(r>o.r);
        }
    };
    Vec<qry>rng(Q+1);
    Vec<int>ans(Q+1);
    FOR(i,1,Q){
        READ(int,L,R);
        int l=COORD.lower_bound(L)->second;
        int r=prev(COORD.upper_bound(R))->second;
        rng[i]={l,r,i};
    }
    rng.sort();
    int l=1,r=0;
    vector<int>freq(N+1);
    set<int>h;
    auto add=[&](int i){
        ++freq[M[i]];
        if(freq[M[i]]==2)h.erase(M[i]);
        if(freq[M[i]]==1)h.insert(M[i]);
    };
    auto rem=[&](int i){
        --freq[M[i]];
        if(freq[M[i]]==0)h.erase(M[i]);
        if(freq[M[i]]==1)h.insert(M[i]);
    };
    FOR(i,1,Q){
        auto q=rng[i];
        // printf("rng %d %d %d\n",q.l,q.r,q.idx);
        while(l>q.l)l--,add(l);
        while(r<q.r)r++,add(r);
        while(l<q.l)rem(l),l++;
        while(r>q.r)rem(r),r--;
        // dcheck(h);
        ans[q.idx]=h.size()?*h.rbegin():-1;
    }
    FOR(i,1,Q)ans[i]=ans[i]==-1?-1:UNCOORD2[ans[i]].first;
    FOR(i,1,Q)write(ans[i]);
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜一一ㇸ一ㇵヘミ丁ミシミミミヘㇵ一一一ㇵヘ｜
// ｜ㇸㇸㇸ・　・一一ㇸㇸㇸ一ㇸ　・・ㇸ・　・｜
// ｜ミミシヘㇵ・・ㇸ一一ㇸㇸㇵヘシシシヘㇵㇸ｜
// ｜せせ火ビミヘシミミミシミ丁火火火火ビミヘ｜
// ｜洪汎允山火ビ火せせせ火火山允汎汎汎允せビ｜
// ｜和和李汎せ山火ビ丁丁丁ビ火せ允洪李労洪允｜
// ｜群耗労汎山火せビシㇵ一ㇵヘシ丁火允洪李李｜
// ｜群和洪山火山せ丁丁丁丁ミヘ一一シ丁せ汎李｜
// ｜耗労允せ允山せせビミシシミミㇵㇸヘ丁せ洪｜
// ｜労労洪洪允山火ビ火火火ビ丁ヘ一一ㇵミせ汎｜
// ｜耗耗李汎せ火山允汎汎允山火ミㇵㇵㇵ丁せ洪｜
// ｜奏李汎せ山汎労李和李労允せ丁ヘ・ㇵ丁山洪｜
// ｜耗労洪汎汎李耗奏群和汎允山火丁ヘㇸミせ汎｜
// ｜奏奏労允汎和奏義群和和李洪允せビシㇵ丁せ｜
// ｜義奏和労汎李奏義陽耗耗和労允せビヘ一シシ｜
// ｜慶陽群奏和労耗義義群奏和洪山ビシㇵㇸ・・｜
// ｜覇覇慶義奏李耗陽義群和労山ビシㇸ　一ㇵ一｜
// ｜覇覇覇義奏和群義陽耗労允ビヘ・ㇸシ丁丁ミ｜
// ｜覇覇覇陽耗群慶義奏李允ビヘ　ㇵ丁火山せ丁｜
// ｜覇覇慶奏和群義陽和洪せミ一ㇸミせ汎洪山ビ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
