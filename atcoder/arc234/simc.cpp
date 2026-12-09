#include "silky/stl.hpp"
using namespace std;
#define int ll
signed main() {
    READ(int,M,N);
    Vec<int>A={0,N,1,0,0};
    FOR(i,1,M){
        string S;cin>>S;
        if(S[0]=='^'){
            READ(int,a,b);
            A[a]=A[b]*A[b];
        }else if(S[0]=='-'){
            READ(int,a,b,c);
            A[a]=max(A[b]-A[c],0ll);
        }
    dcheck(A);
    }
}
