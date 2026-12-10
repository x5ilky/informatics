#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N,M);
    Vec<int>A(N+1);read(A);
    A.sort(3);
    int j=3;
    int ans=1e18;
    FOR(i,3,N){
        j=max(j,i);
        while(j+1<=N&&j-i+1<M)j++;
        int c=0;
        if(A[i]<A[1])c+=abs(A[i]-A[1]);
        if(A[j]>A[2])c+=abs(A[j]-A[2]);
        if(j-i+1>=M)ans=min(ans,c);
    }
    write(ans);
}
