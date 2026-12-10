#include "silky/stl.hpp"
using namespace std;
int Tmain() {
    READ(int,N);
    if(N==2)return Yes(0);
    FOR(i,1,N){
        if(i*(i+1)==N){
            Vec<int>S;
            FOR(i,1,N-2){
                S.push_back(2*i*(i+1));
            }
            S.push_back(2*(N-1));
            S.push_back(2);
            Yes(1);
            for(auto v:S)cout<<v<<" ";cout<<endl;
            return 0;
        }
    }
    Vec<int>S;
    FOR(i,1,N-1){
        S.push_back(i*(i+1));
    }
    S.push_back(N);
    Yes(1);
    for(auto v:S)cout<<v<<" ";cout<<endl;
    return 0;
}
