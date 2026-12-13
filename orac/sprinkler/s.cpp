#define PRAGMA
#include "silky/stl.hpp"
using namespace std;
#define int long long
int L;
struct node{
    int prod;
    node *lc,*rc;
    node(int sum):prod(sum),lc(nullptr),rc(nullptr){}
    void add(int tl,int tr,int pos,int a){
        if(tl==tr){
            (prod*=a)%=L;
            return;
        }
        int tm=(tl+tr)/2;
        int p=1;
        if(pos<=tm){
            if(lc==nullptr)lc=new node(1);
            lc->add(tl,tm,pos,a);
        }
        if(pos>tm){
            if(rc==nullptr)rc=new node(1);
            rc->add(tm+1,tr,pos,a);
        }
        if(lc!=nullptr)(p*=lc->prod)%=L;
        if(rc!=nullptr)(p*=rc->prod)%=L;
        prod=p;
    }

    int query(int tl,int tr,int ql,int qr){
        if(ql>qr||qr<tl||tr<ql)return 1;
        if(ql<=tl&&tr<=qr)return prod;
        int tm=(tl+tr)/2;
        int p=1;
        if(ql<=tm&&lc!=nullptr)(p*=lc->query(tl,tm,ql,qr))%=L;
        if(qr>tm&&rc!=nullptr)(p*=rc->query(tm+1,tr,ql,qr))%=L;
        return p;
    }
};
signed main() {
    fastio();
    READ(int,N,_L);
    L=_L;
    Vec<Vec<int>>g(N+1);
    RTREE(N,g);
    Vec<int>H(N+1);read(H);
    Vec<int>seen(N+1),sz(N+1,1);
    Vec<Vec<array<int,3>>>ancs(N+1);
    Vec<array<node*,41>>segs(N+1);
    Vec<int>cnt(N+1,0);
    for(auto &s:segs)s.fill(nullptr);
    auto dfs=[&](auto&&dfs,int u,int p)->void{
        sz[u]=1;
        for(auto v:g[u]){
            if(v==p||seen[v])continue;
            dfs(dfs,v,u);sz[u]+=sz[v];
        }
    };
    auto fcentr=[&](auto&&fcentr,int u,int s,int p)->int{
        for(auto v:g[u]){
            if(v==p||seen[v])continue;
            if(sz[v]*2>s)return fcentr(fcentr,v,s,u);
        }
        return u;
    };
    auto dists=[&](auto&&dists,int u,int p,int centr,int d,int b)->void{
        if(d>40)return;
        for(auto v:g[u]){
            if(v==p||seen[v])continue;
            d++;
            dists(dists,v,u,centr,d,b);
            d--;
        }
        ancs[u].push_back({centr,d,b});
    };
    auto decomp=[&](auto&&decomp,int u)->void{
        dfs(dfs,u,-1);
        int centr=fcentr(fcentr,u,sz[u],-1);
        ancs[centr].push_back({centr,0,0});
        for(auto v:g[centr]){
            if(seen[v])continue;
            dists(dists,v,centr,centr,1,++cnt[centr]);
        }
        seen[centr]=true;
        for(auto v:g[centr]){
            if(seen[v])continue;
            decomp(decomp,v);
        }
    };
    decomp(decomp,1);
    READ(int,Q);
    while(Q--){
        READ(int,t);
        if(t==1){
            READ(int,x,d,w);
            for(auto[v,dist,b]:ancs[x]){
                if(d-dist<0||d-dist>40)continue;
                auto&s=segs[v][d-dist];
                if(s==nullptr)s=new node(1);
                s->add(0,cnt[v],b,w);
            }
        }else{
            READ(int,x);
            int ans=H[x]%L;
            for(auto[v,d,b]:ancs[x]){
                FOR(r,d,40){
                    auto s=segs[v][r];
                    if(s==nullptr)continue;
                    if(b==0){
                        (ans*=s->prod)%=L;
                    }else{
                        (ans*=s->query(0,cnt[v],0,b-1))%=L;
                        (ans*=s->query(0,cnt[v],b+1,cnt[v]))%=L;
                    }
                }
            }
            write(ans);
        }
    }
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜奏李洪汎山せ火ビビビ火せ山汎洪李和和耗耗｜
// ｜労汎山火丁シヘヘヘヘシミビせ允汎洪洪洪労｜
// ｜山ビミヘ一ㇸㇵシミミミミミ丁火せせ山山允｜
// ｜丁ヘㇸ・ヘミシシㇵ一一一ㇵヘミミミ丁ビ火｜
// ｜ヘ・ㇸヘヘ一ㇸ・　・ㇸㇸ　・一一一一ヘシ｜
// ｜一ㇵシㇵ・　ㇸ一ㇵシミミシㇵ・ㇸㇸ・　・｜
// ｜ㇵシヘㇸ　一シミシ丁火せせビミ一　ㇸㇵヘ｜
// ｜ㇵ丁ㇵ　一シ丁シミ火允汎洪允ビヘ　　・ㇸ｜
// ｜シヘㇸㇸシビミヘビ允労和李允ビヘ　ㇸㇸㇸ｜
// ｜・　ㇸシ火ミㇵビ山労耗耗労山丁ヘㇵ・一ㇵ｜
// ｜ㇵシミ火ミせ洪汎汎和群和汎せ丁シㇵ・シㇵ｜
// ｜丁火火火洪允せせ洪李耗和汎せ丁ヘㇸ・ヘㇵ｜
// ｜火允せ洪山せ山允汎汎洪洪允せミ一ㇸ・　・｜
// ｜火山山山せ允洪労李李労汎山ビシミミシㇵㇸ｜
// ｜せ丁せビせ汎李耗奏群奏和労允火ビミシシシ｜
// ｜せミミビ山洪和群義義群和洪山ビシㇵㇸ・・｜
// ｜火シヘビ允労奏義覇陽耗労允ビシㇸ　ㇸ一一｜
// ｜丁ㇵミせ洪耗陽覇義耗労允ビヘ・ㇸヘシミミ｜
// ｜シシ火汎李奏慶義奏李允ビヘ　ㇵ丁ビ火せ丁｜
// ｜ヘミ火汎李奏義陽和洪せミ一ㇸミせ允汎山ビ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
