#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,N,M,W,H);
    Vec<Vec<int>>g(N+1),g2(N+1);
    Vec<int>L,R;
    Vec<pii>pos(N+1);
    FOR(i,1,N){
        READ(int,x,y);
        pos[i]={x,y};
        if(x==0)L.push_back(i);
        if(x==W)R.push_back(i);
    }
    L.sort([&](int a,int b){
        return pos[a].second>pos[b].second;
    },0);
    R.sort([&](int a,int b){
        return pos[a].second>pos[b].second;
    },0);
    FOR(i,1,M){
        READ(int,x,y,z);
        if(z>=1)g[y].push_back(x);
        if(z==2)g[x].push_back(y);
        if(z>=1)g2[x].push_back(y);
        if(z==2)g2[y].push_back(x);
    }
    Vec<int>l(N+1,N+1),r(N+1,-1);
    {
        PQ<pii>pq;
        for(int i=0;i<R.size();i++){
            r[R[i]]=i;
            pq.push({i,R[i]});
        }
        while(pq.size()){
            auto[d,u]=pq.top();pq.pop();
            if(d<r[u])continue;
            for(auto v:g[u]){
                if(r[v]<d){
                    r[v]=d;
                    pq.push({d,v});
                }
            }
        }
    }
    {
        PQGT<pii>pq;
        for(int i=0;i<R.size();i++){
            l[R[i]]=i;
            pq.push({i,R[i]});
        }
        while(pq.size()){
            auto[d,u]=pq.top();pq.pop();
            if(d>l[u])continue;
            for(auto v:g[u]){
                if(l[v]>d){
                    l[v]=d;
                    pq.push({d,v});
                }
            }
        }
    }
    Vec<int>seen(N+1);
    {
        PQGT<pii>pq;
        for(int i=0;i<L.size();i++){
            seen[L[i]]=true;
            pq.push({i,L[i]});
        }
        while(pq.size()){
            auto[d,u]=pq.top();pq.pop();
            for(auto v:g2[u]){
                if(!seen[v]){
                    seen[v]=true;
                    pq.push({d,v});
                }
            }
        }
    }
    Vec<int>d(N+2);
    for(int i=0;i<R.size();i++)d[i+1]=d[i]+seen[R[i]];
    for(auto v:L){
        int a=0;
        if(l[v]<=r[v])a=d[r[v]+1]-d[l[v]];
        cout<<a<<endl;
    }
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜ヘヘヘヘシ丁火せ・ヘシシ一ビ丁ミミミ丁ビ｜
// ｜ㇸㇸㇸ・　一せ洪和耗奏耗労山ミ　　　ㇸㇵ｜
// ｜ビビ丁ミ汎奏義覇慶慶慶義奏洪せミシヘㇵ・｜
// ｜汎汎允奏覇義群義慶慶義耗労洪山山山せ丁シ｜
// ｜耗耗陽覇陽慶慶義陽陽陽群耗洪せせせ山允火｜
// ｜慶慶覇義義群奏奏群群奏和労洪労允せシ丁せ｜
// ｜覇覇覇陽群和奏義覇覇義義群和汎せビシシㇵ｜
// ｜覇覇覇義群李陽覇義群耗和和李李洪汎山ミ・｜
// ｜覇覇覇群李耗義群和労　ㇸㇸ山山允山シヘヘ｜
// ｜覇覇陽和和群和　シ山李和労允ビㇵビシㇵ一｜
// ｜覇覇陽李ㇵ一一ㇵ火洪奏義陽和汎ビㇵ丁ビミ｜
// ｜覇義耗丁ㇸヘ・ヘせ洪耗耗李洪汎火ミㇸ丁せ｜
// ｜陽群丁火ㇵㇸㇵㇸミせ洪洪允山せビミヘ・ミ｜
// ｜和　ビ汎ビㇵㇸヘ　ヘビ山汎汎允汎山ビㇵ・｜
// ｜汎山シビせ火シ　ㇵ一ㇸヘミ丁丁ビビ丁せミ｜
// ｜せ　一ㇸヘ火せミ一　一ㇸ　・・ㇸシ火汎山｜
// ｜シ　　　・ヘビ山ビシㇵ一ㇸ一ヘ丁せ汎李汎｜
// ｜・ㇸヘシ　ㇸヘ丁火せビビビ火山汎李奏耗汎｜
// ｜ヘㇸ丁ㇸヘ丁ミシミ丁火山洪労和奏陽陽李山｜
// ｜ㇸヘシ　丁允山山允汎労和奏群義覇覇群李山｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
