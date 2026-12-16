#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,N);
    Vec<int>A(2*N+1);read(A);
    Vec<Vec<int>>P(1);
    auto cmp=[&](int l,int r){
        return abs(P[l].back())<abs(P[r].back());
    };
    using pq=set<int,decltype(cmp)>;
    pq col[2]={pq(cmp),pq(cmp)};
    FOR(i,1,2*N){
        bool c=A[i]<1;
        P.push_back({A[i]});
        auto it=col[c].upper_bound(P.size()-1);
        P.pop_back();
        if(it==col[c].end()){
            P.push_back({A[i]});
            col[!c].insert(P.size()-1);
        }else{
            P[*it].push_back(A[i]);
            col[!c].insert(*it);
            col[c].erase(it);
        }
    }
    cout<<P.size()-1<<endl;
    FOR(i,1,P.size()-1){
        cout<<P[i].size();
        for(auto v:P[i])cout<<" "<<v;
        cout<<endl;
    }
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜汎汎汎允せ火ビ丁ミミミミ丁ビせ山汎允允允｜
// ｜せ火火ビミシヘ一一ㇸ一ㇵヘシ丁火火火火火｜
// ｜ミミシㇵㇸ・　・ㇸㇸ・　ㇸㇵシミシシシシ｜
// ｜ㇸ一ㇸ　ㇸㇵ一・・・・ㇸ・・ㇵ一ㇸ・ㇸ一｜
// ｜ㇸ・・一ㇸ　・一ㇵヘシヘヘㇸ　・ㇸ一ㇸ・｜
// ｜シシヘㇵ一一ㇵシ丁ビビビビシ一ㇵㇵ一ㇵヘ｜
// ｜火火火ビ丁シシビ火山允允允せ丁ㇵ　一ヘㇵ｜
// ｜允允允允山火丁火允汎洪労労汎せ丁シㇸ一ヘ｜
// ｜労労労洪山火火允洪李和耗和労允火シ一・ㇵ｜
// ｜耗和洪山ビ火允労和奏陽群耗労山ビヘ・ㇸㇵ｜
// ｜和洪山ビせ汎李耗陽慶義奏李汎火ミ一一ヘㇵ｜
// ｜労允火ビ允労耗陽覇慶群和洪山ビヘ　ㇸシヘ｜
// ｜労汎允せ允労奏陽陽群奏李汎せ丁ㇵㇵㇵミヘ｜
// ｜李労允火せ洪李耗耗耗和労汎せ丁シミ丁丁ミ｜
// ｜奏李汎せ丁せ允洪労労労洪允せ丁丁シヘヘシ｜
// ｜群李汎せ丁ミ火せ山允允山せビ丁ヘ一・　・｜
// ｜群和洪山丁ヘシ丁ビビビビせ丁ヘㇸ　一ㇵ一｜
// ｜奏和洪山丁ヘ一ヘシミせ山丁ヘ・ㇸヘミ丁シ｜
// ｜和李汎山ビシ一一ミせ山ビヘ　一ミ火せ火丁｜
// ｜労洪汎允火丁ヘシビ允火ミㇸㇸシ火允汎せ丁｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
