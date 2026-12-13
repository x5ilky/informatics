#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,R,C);
    Vec<Vec<int>>A(R+1,Vec<int>(C+1));
    FOR(r,1,R){
        READ(string,S);
        FOR(c,1,C){
            if(S[c-1]=='N')A[r][c]=0;
            if(S[c-1]=='E')A[r][c]=1;
            if(S[c-1]=='S')A[r][c]=2;
            if(S[c-1]=='W')A[r][c]=3;
            if(S[c-1]=='X')A[r][c]=-1;
        }
    }
    Vec<Vec<int>>dist(R+1,Vec<int>(C+1,1e18));
    pii offsets[4]={{-1,0},{0,1},{1,0},{0,-1}};
    dist[R][C]=0;
    PQGT<pair<int,pii>>pq;
    pq.push({0,pii{R,C}});
    while(pq.size()){
        auto [d,coord]=pq.top();pq.pop();
        auto [r,c]=coord;
        FOR(i,0,3){
            auto [dr,dc]=offsets[i];
            if(r+dr>=1&&r+dr<=R&&c+dc>=1&&c+dc<=C){
                if(A[r+dr][c+dc]==-1)continue;
                int no=(i+2)%4;
                int nd=d+(no+4-A[r+dr][c+dc])%4;
                if(nd<dist[r+dr][c+dc]){
                    dist[r+dr][c+dc]=nd;
                    pq.push({nd,{r+dr,c+dc}});
                }
            }
        }
    }
    cout<<(dist[1][1]==1e18?-1:dist[1][1])<<endl;
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜ㇵ一一ㇵㇵヘミミシシ　　ミ丁ビ火山山山山｜
// ｜　　　　・ㇸ一ヘシミミシヘㇵ・丁ビビ丁ビ｜
// ｜ㇵㇵㇵ一ヘ丁ビビビビ丁丁ミシヘㇸヘヘヘシ｜
// ｜丁丁ミ丁火火火ビビ丁丁丁ミミシㇵ・・・ㇸ｜
// ｜せせ火せ火火火ビビビ丁丁ミシシヘ一一ㇸ・｜
// ｜汎せせせせ火火山山山せ火丁丁ビ火ビヘㇸ一｜
// ｜汎山せ山せ火山汎洪洪洪汎山火ビせ山せミㇵ｜
// ｜洪山允允火せ允洪李和和李洪允せ火ビ丁丁ミ｜
// ｜汎山洪允火山洪李耗奏奏耗李洪山ビシヘㇵヘ｜
// ｜山洪汎せせ汎李奏陽義陽奏李洪山ビヘ・ㇸシ｜
// ｜洪汎允山汎労耗陽慶慶群耗労允火ミ一ㇸヘ丁｜
// ｜労洪允山汎李奏陽義陽奏李汎せ丁シシヘシシ｜
// ｜李汎せ山允労和耗奏耗和労允せビ火ビ丁ミヘ｜
// ｜李洪山山汎洪労労李李労洪允火せビビ丁丁ミ｜
// ｜和労汎允洪李和和李汎汎允山火ビミシヘヘヘ｜
// ｜耗労汎允洪和奏群耗李汎汎山ビミヘ一・　・｜
// ｜耗労允允労耗群陽奏李汎允火丁ヘㇸ　ㇸ一一｜
// ｜和洪山汎労耗奏耗和洪山ビミㇵ・ㇸヘシミシ｜
// ｜李汎せ汎労李李労汎山ビ丁ㇵ　一シビ火ビミ｜
// ｜労允せ山汎汎汎允せビ丁シㇸㇸヘビ山允火ミ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
