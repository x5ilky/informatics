#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N,M);
    Vec<int>A,B,C;
    FOR(i,1,N){
        READ(int,T,X);
        if(T==0)A.push_back(X);
        if(T==1)B.push_back(X);
        if(T==2)C.push_back(X);
    }
    A.rsort(0);B.rsort(0);C.rsort(0);
    int a=A.sz(),b=B.sz(),c=C.sz();
    Vec<int>psA(a+1),psB(b+1);
    FOR(i,1,a)psA[i]=psA[i-1]+A[i-1];
    FOR(i,1,b)psB[i]=psB[i-1]+B[i-1];
    int ans=0,j=0,amt=0;
    FOR(i,0,min(b,M)){
        while(amt<i&&j<c)amt+=C[j++];
        if(amt<i||i+j>M)break;
        ans=max(ans,psB[i]+psA[min(a,M-i-j)]);
    }
    write(ans);
}
