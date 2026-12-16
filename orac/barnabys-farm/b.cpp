#include "silky/stl.hpp"
using namespace std;
int main() {
    fastio();
    READ(int,R,C,K,SR,SC,ER,EC);
    auto ID=[&](int r,int c){
        return (r-1)*C+(c-1);
    };
    auto UNID=[&](int x){
        return pii{x/C+1,x%C+1};
    };
    Vec<int>A(R*C+1);
    FOR(r,1,R){
        FOR(c,1,C){
            READ(int,x);
            A[ID(r,c)]=x;
        }
    }

    using pii=pair<int,int>;
    Vec<Vec<pii>>g(R*C+1);
    auto add=[&](int u,int v,int w){
        g[u].push_back({v,w});
        g[v].push_back({u,w});
    };
    FOR(r,1,R){
        FOR(c,1,C){
            if(r>1&&abs(A[ID(r,c)]-A[ID(r-1,c)])<=K)add(ID(r,c),ID(r-1,c),0);
            if(r<R&&abs(A[ID(r,c)]-A[ID(r+1,c)])<=K)add(ID(r,c),ID(r+1,c),0);
            if(c>1&&abs(A[ID(r,c)]-A[ID(r,c-1)])<=K)add(ID(r,c),ID(r,c-1),0);
            if(c<C&&abs(A[ID(r,c)]-A[ID(r,c+1)])<=K)add(ID(r,c),ID(r,c+1),0);
        }
    }
    int cnt=R*C+1;
    TimerArray<int,-1>nxt(max(R,C)+1),prv(max(R,C)+1);
    Vec<int>st;
    auto doit=[&](Vec<int>I,int N,int off){
        nxt.clear();
        prv.clear();
        st.clear();
        FOR(i,1,N){
            if(st.empty())st.push_back(i);
            else {
                while(st.size()){
                    if(A[I[i]]>=A[I[st.back()]])
                        nxt[st.back()]=i,st.pop_back();
                    else break;
                }
                st.push_back(i);
            }
        }
        st.clear();
        ROF(i,N,1){
            if(st.empty())st.push_back(i);
            else {
                while(st.size()){
                    if(A[I[i]]>=A[I[st.back()]])
                        prv[st.back()]=i,st.pop_back();
                    else break;
                }
                st.push_back(i);
            }
        }
        FOR(i,1,N){
            if(nxt[i]!=-1&&abs(A[I[i]]-A[I[nxt[i]]])<=K)add(I[i],I[nxt[i]],1);
            if(prv[i]!=-1&&abs(A[I[i]]-A[I[prv[i]]])<=K)add(I[i],I[prv[i]],1);
        }
    };
    FOR(r,1,R){
        Vec<int>I(C+1);
        FOR(c,1,C)I[c]=ID(r,c);
        doit(I,C,cnt);
    }
    FOR(c,1,C){
        Vec<int>I(R+1);
        FOR(r,1,R)I[r]=ID(r,c);
        doit(I,R,cnt);
    }
    Vec<int>dist(10*R*C+1,2e9);
    PQGT<pii>pq;
    dist[ID(SR,SC)]=0;
    pq.push({0,ID(SR,SC)});
    while(pq.size()){
        auto [d,u]=pq.top();pq.pop();
        if(d>dist[u])continue;
        for(auto [v,w]:g[u]){
            if(d+w<dist[v]){
                dist[v]=d+w;
                pq.push({d+w,v});
            }
        }
    }
    dcheck(g);
    int ans=dist[ID(ER,EC)];
    cout<<(ans==2e9?-1:ans)<<endl;
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜ㇵ一一ㇵヘシミミシシヘシシミ丁火山允允允｜
// ｜　　　　・ㇸㇵ一ㇸㇵㇵ一・ㇵシ丁火火火火｜
// ｜ヘヘㇵ一ㇸヘビせ山允允せ丁ヘㇸシミシシミ｜
// ｜丁丁ヘシせ汎労労労労洪汎せ丁ヘㇸ一ㇸ一一｜
// ｜丁丁丁山労李労労労労洪汎せビミㇵㇸㇸ・　｜
// ｜山山せ汎洪労労洪汎汎汎允せ火丁ヘㇵㇵㇵヘ｜
// ｜洪汎せ允汎汎允山允洪労洪汎山ビミㇵㇵヘㇵ｜
// ｜労汎せ山允せ火山洪李和耗李洪允火ミ一ㇵシ｜
// ｜洪山せ山せ火せ汎労耗群群耗李汎せ丁ㇵ一シ｜
// ｜允火山山ビせ汎労耗陽義陽耗李汎火ミ一ㇵミ｜
// ｜山汎山ビ火允労耗陽慶慶群和洪山ビヘㇸシヘ｜
// ｜洪山火丁山洪和群義義群耗労允火ミ一ㇵミㇵ｜
// ｜汎せ火ビせ汎李耗奏奏耗李洪山ビシㇸヘミヘ｜
// ｜洪山允允允允洪和和和和李洪允火ミ一ヘシㇵ｜
// ｜李洪労汎汎山山汎李和労労汎山火丁シヘヘヘ｜
// ｜李李労允汎山ビせ汎洪洪洪允火丁ヘ一ㇸ・・｜
// ｜和李汎汎允火ビ山せせ山允せ丁ヘㇸ　ㇸ一一｜
// ｜李洪汎汎せ丁せせ丁せ允せ丁ヘ・ㇸヘシミシ｜
// ｜労允洪山火火允ビ山洪せ丁ヘ　一シビ火火ミ｜
// ｜汎汎汎允允山せせ汎允火シㇸㇸシビ山允せミ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
