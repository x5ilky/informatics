#include "silky/stl.hpp"
#include "cia.h"
using namespace std;
bool qry(int i,int j){
    return query(i-1,j-1);
}
string solve(int N,int Q){
    Vec<int>nxt(N+2,-1),prv(N+2,-1);
    FOR(i,0,N)nxt[i]=i+1;
    FOR(i,1,N+1)prv[i]=i-1;
    auto del=[&](int i){
        nxt[prv[i]]=nxt[i];
        prv[nxt[i]]=prv[i];
    };
    Vec<int>ans(N+1,-1);
    int cnt=0;
    FOR(i,1,N){
        int g=prv[i];
        if(g==0)continue;
        if(qry(g,i)){
            ans[g]=0;
            ans[i]=1;
            del(g);
            del(i);
            cnt++;
        }
    }

    // ))))((((
    int rem=N/2-cnt;
    for(int i=nxt[0];i!=N+1;i=nxt[i]){
        if(rem>0)ans[i]=1,rem--;
        else ans[i]=0;
    }
    string S;
    FOR(i,1,N)S+=ans[i]==1?')':'(';
    return S;
}

// )))()(((

// xx()xx()x()xx()xx()x()xx()xxx
// f(N)=N-1-y+f(y+1)
// N-1-y1+y1+1-1-y2

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜汎允せ火火火火火火せせ火丁ミミミ丁丁丁ビ｜
// ｜ビ丁シヘヘヘヘシヘシシㇵ一ㇸ・ㇸ一一一ㇵ｜
// ｜一・　・・　　・ㇵㇸ　ㇸㇵㇵㇵ一一一ㇸ　｜
// ｜一ヘシミミシヘ一・ㇵシ丁ビビビ丁丁丁ミヘ｜
// ｜丁火せせせ丁シㇵシビせ允汎汎允山せビビビ｜
// ｜山允洪汎允山せ允洪洪汎労労允せビミミミミ｜
// ｜洪労李労洪汎和労汎允労和洪山ビシ一ㇸ・ㇸ｜
// ｜李和和和汎耗労允せ允李和洪せミ一　ㇸㇵㇵ｜
// ｜和奏奏労耗労允火せ洪耗李允ビㇵ　　・・丁｜
// ｜群群奏和洪せ丁火汎和和汎火ヘ　ㇵヘㇵㇵㇸ｜
// ｜慶奏李允火一丁允李耗洪せシ　　　ㇸㇵヘシ｜
// ｜群李允ビシヘ火汎耗李允ビシシヘㇵ一・　・｜
// ｜耗洪せミミㇵビ允李和汎山せせ火ビ丁ヘ一・｜
// ｜耗労せミヘシ火允洪李李李労洪允せ火ビ丁ㇵ｜
// ｜群李允丁一ミせ汎李耗奏奏李汎せ丁シㇵㇵヘ｜
// ｜陽和汎ビㇵ丁山労耗陽義耗李汎せ丁ヘ一ㇸㇸ｜
// ｜群李允丁ヘ火汎和群覇群李允汎汎山火丁丁丁｜
// ｜耗洪せヘビ允李群覇陽和汎火火火火ビビビ丁｜
// ｜李山丁ミ山労奏慶義耗洪火シヘヘㇵㇵㇵ一・｜
// ｜洪せシビ允和陽覇群李允丁一　　・・ㇸ一ヘ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
