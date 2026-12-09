#include "silky/stl.hpp"
#include <atcoder/modint.hpp>
using namespace std;
using mint=atcoder::modint998244353;
int main() {
    READ(int,N,K);
    Vec<pii>B(K+1);read(B);
    Vec<mint>A(N+1,0),psA(N+1,0);
    A[1]=1;psA[1]=1;
    FOR(i,2,N){
        FOR(k,1,K){
            auto[l,r]=B[k];
            int L=i-r,R=i-l;
            if(R<1)continue;
            L=max(L,1);
            A[i]+=psA[R]-psA[L-1];
        }
        psA[i]=psA[i-1]+A[i];
    };
    cout<<A[N].val()<<endl;
}
