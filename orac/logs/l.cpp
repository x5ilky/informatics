#include <silky/stl.hpp>
using namespace std;
#define int long long
signed main() {
    READ(int,N,K);
    Vec<int>A(N+1);read(A);
    A.rsort();
    int lo=0,hi=1e9+1;
    while(lo+1<hi){
        int mid=(lo+hi)/2;
        int k=K;
        FOR(i,1,N){
            k-=(A[i]+mid-1)/mid-1;
        }
        if(k<0)lo=mid;
        else hi=mid;
    }
    cout<<hi<<endl;
}
