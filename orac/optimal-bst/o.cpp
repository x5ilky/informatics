#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    int N;cin>>N;
    Vec<int>A(N+1);read(A);
    int ans=0;
    auto dnc=[&](auto&&dnc,int l,int r,int d)->void{
        if(r<l)return;
        pii pos={-1e18,0};
        FOR(i,l,r)chmax(pos,pii{A[i],i});
        ans+=d*A[pos.second];
        dnc(dnc,l,pos.second-1,d+1);
        dnc(dnc,pos.second+1,r,d+1);
    };
    dnc(dnc,1,N,1);
    cout<<ans<<endl;
}
