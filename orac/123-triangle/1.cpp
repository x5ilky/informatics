#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,N);
    READ(string,S);
    Vec<Vec<int>>A(N+1,Vec<int>(N+1));
    FOR(i,0,N-1)A[1][i+1]=S[i]-'0';
    FOR(i,2,N){
        A[i].resize(N-i+1+1);
        FOR(j,1,N-i+1){
            A[i][j]=A[i-1][j+1]-A[i-1][j];
        }
        dcheck(A[i-1]);
    }
    dcheck(A[N]);
}


