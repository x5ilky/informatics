#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,T);
    while(T--){
        READ(int,N);
        Vec<Vec<int>>A(N+1);
        FOR(i,1,N){
            READ(int,a,b,c,d,e,f);
            A[i]={a,b,c,d,e,f};
        }
        FOR(i,1,N)A[i].sort(0);
        A.sort();
        dcheck(A);
    }
}
