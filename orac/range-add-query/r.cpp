#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N,K);
    Vec<int>B(N+1);
    Vec<Vec<int>>A(K);
    FOR(i,0,K-1)A[i].push_back(0);
    int p=0;
    FOR(i,0,N-1){
        READ(int,v);A[i%K].push_back(v-p);p=v;
        B[i]=v;
    }
    FOR(i,0,K-1)A[i]=A[i].ps();
    READ(int,Q);
    while(Q--){
        READ(int,L,R);
        L--,R--;
        Vec<int>start(K),end(K);
        int l=L,r=R;
        FOR(k,0,K-1)(start[l%K]=l),l++;
        FOR(k,0,K-1)(end[r%K]=r),r--;
        bool good=1;
        FOR(k,0,K-1){
            if(k!=(R+1)%K){
                if(k==L%K){
                    if(A[k][end[k]/K+1]-A[k][start[k]/K+1]+B[L]!=0)good=0;
                }
                else {
                    if(A[k][end[k]/K+1]-A[k][start[k]/K]!=0)good=0;
                }
            }
        }
        Yes(good);
    }
}
// -16 4 21 21 37 17
// 0 20 37 37 37 17
// 0 0 17 17 17 17
