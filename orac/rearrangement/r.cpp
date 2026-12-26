#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,T);
    while(T--){
        READ(int,N);
        Vec<int>A(N+1);read(A);
        map<int,int>freq;
        FOR(i,1,N)freq[A[i]]++;
        Vec<pii>rf;
        for(auto [k,v]:freq)rf.push_back({v,k});
        rf.sort(0);
        deque<pii>f(rf.begin(),rf.end());
        Vec<int>B,C;
        while(f.size()&&f.back().first>1){
            auto [v,k]=f.back();f.pop_back();
            if(!B.empty()&&f.size()&&f.back().first>1){
                C.push_back(k);
                v--;
            }
            while(v>1&&f.size()&&f.front().first==1){
                auto [v2,k2]=f.front();f.pop_front();
                B.push_back(k);v--;
                B.push_back(k2);
            }
            while(v--)B.push_back(k);
        }
        while(f.size()){
            B.push_back(f.front().second);
            f.pop_front();
        }
        while(C.size())B.push_back(C.back()),C.pop_back();
        while(B.size())cout<<B.back()<<" ",B.pop_back();
        cout<<endl;
    }
}

// begin signature
// ＋－－－－－－－－－－－－－－－－－－－－＋
// ｜火ビ丁ミシヘヘヘシシシシミ丁ビせ山允山允｜
// ｜シヘㇵ一ㇸ・・ㇸㇸㇸㇸ一ㇵヘミビ火火ビ火｜
// ｜ㇸ・　・ㇸㇸㇸ・ㇸㇸ・　・一ヘミミシシミ｜
// ｜・一ㇵヘシシヘヘシヘㇵ一・・一一一ㇸ一一｜
// ｜ヘミ丁丁シミ丁ビビ丁丁シㇵㇸ　　・・・　｜
// ｜丁ビビミミビせ山山山せ火丁シㇵ一ㇵ一ヘㇵ｜
// ｜山山ビビビ火山汎洪洪汎允山ビミシミシヘ一｜
// ｜汎せせ山山せ汎労李和李労洪允火丁火火ビミ｜
// ｜允允汎洪洪汎洪李耗奏奏耗李汎せせ允允山火｜
// ｜汎労李李李李李奏陽義陽耗李汎山汎労洪允火｜
// ｜李耗奏奏耗和耗陽覇義群和洪山汎李李洪山ビ｜
// ｜奏陽義陽群耗奏陽陽群耗労汎山汎洪汎允火ミ｜
// ｜陽慶覇覇義奏和耗奏耗李洪允火山山せせ丁ミ｜
// ｜群慶覇覇覇陽耗李李李労汎山火ビビ丁丁ミビ｜
// ｜耗陽慶覇覇義群和洪汎汎允せビミミシヘヘヘ｜
// ｜李耗群義義陽奏和労允允山ビ丁ミヘ一・　・｜
// ｜労和耗奏奏奏和労汎山汎せ火ミㇵ・　ㇸ一一｜
// ｜洪労李和李李洪允せ山允火ミㇵ　ㇸヘシミシ｜
// ｜允汎洪洪汎允山せせ汎せ丁ㇵ　一シビ火ビミ｜
// ｜せ山山山せ火火火山山ビシㇸㇸヘビ山允火ミ｜
// ＋－－－－－－－－－－－－－－－－－－－－＋
// end signature
