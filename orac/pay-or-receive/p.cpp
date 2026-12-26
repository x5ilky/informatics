#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N,M,Q);
    DSU dsu(N+1);
    Graph<1>g(N);
    FOR(i,1,M){
        READ(int,u,v,w);
        g(u,v,w);
        g(v,u,-w);
        dsu(u,v);
    }
    map<int,int>C;
    Vec<Vec<int>>comp(N+1);
    Vec<map<int,Vec<pii>>>gs(N+1);
    FOR(i,1,N)for(auto v:g[i])if(dsu[i]==dsu[v.first])gs[dsu[i]][i].push_back(v);
    Vec<int>dist(N+1,1e18),bad(N+1,0);
    FOR(i,1,N){
        PQGT<pii>pq;
        dprint("head {} = {}",i,dsu[i]);
        if(i!=dsu[i])continue;
        dist[i]=0;pq.push({0,i});
        while(pq.size()){
            auto [d,u]=pq.top();pq.pop();
            if(d>dist[u])continue;
            for(auto [v,w]:gs[i][u]){
                if(d-w<dist[v]){
                    dprint("{} -> {} (weight {})",u,v,w);
                    if(dist[v]!=1e18){
                        bad[i]=1;
                        break;
                    }
                    dist[v]=d-w;
                    pq.push({d-w,v});
                }
            }
        }
    }
    dcheck(dist);
    dcheck(bad);
    dcheck(gs);
    while(Q--){
        READ(int,u,v);
        if(dsu[u]!=dsu[v])cout<<"nan"<<endl;
        else if(bad[dsu[u]])cout<<"inf"<<endl;
        else cout<<dist[u]-dist[v]<<endl;
    }
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜ㇵㇵㇵㇵヘシ丁ビ丁丁丁丁ビ火せせせせせ山｜
// ｜　・・　・ㇸヘㇵ一一一ㇵヘシ丁ミミミミ丁｜
// ｜シシヘㇵ一　　・ㇸㇵミミミヘㇸㇸㇸㇸ一ヘ｜
// ｜火火ビ丁シㇵヘミ丁丁ビ火ビ丁ミヘㇸㇸ　・｜
// ｜汎汎允山ㇸ一ヘミビビ丁ヘㇸㇵㇸ　　・ヘ一｜
// ｜和和李洪ヘ火汎労李李李洪山丁ㇵㇵヘシシシ｜
// ｜群群和丁せ労耗耗和李李李洪汎せミ丁火火火｜
// ｜慶群李山労耗和労汎汎允允允せビ火火ビ火火｜
// ｜陽耗李労耗李汎洪洪汎汎允せ丁ミミシヘヘシ｜
// ｜奏奏耗和洪労洪允せ火火火山火ミ一ㇵ一ㇸㇸ｜
// ｜陽耗李労労允火火丁ヘシミビシ一ㇵヘ一一　｜
// ｜奏李李洪山火ビ火シシミヘㇵシ丁ビ丁ミヘ・｜
// ｜耗李李労洪允火火火火火丁ミ火ビ丁ミシミヘ｜
// ｜奏奏奏和洪せ山汎汎汎允允火ビミㇵㇵヘミㇵ｜
// ｜陽陽陽和洪山汎労李和和労洪山ビ丁ミシシヘ｜
// ｜慶慶陽耗洪允労和奏群群和洪山ビシㇵㇸ・・｜
// ｜慶慶群和洪洪和群義義耗労允ビシㇸ　一ㇵ一｜
// ｜覇陽耗李洪和群慶義奏李允ビヘ・一シ丁丁ミ｜
// ｜慶奏李李李群慶慶群李汎火ヘ　ㇵ丁せ山山ビ｜
// ｜義耗李洪和群覇陽耗洪山ミ一ㇸミせ洪労允ビ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
