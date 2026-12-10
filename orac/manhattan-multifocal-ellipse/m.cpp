#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    fastio();
    READ(int,N,D);
    Vec<int>X(N+1),Y(N+1);
    FOR(i,1,N)read(X[i],Y[i]);
    X.sort(),Y.sort();
    Vec<int>y;
    {
        int j=0,a=0;
        FOR(i,1,N)a+=abs(-(int)(4e6+1)-Y[i]);
        FOR(i,-4e6,4e6){
            a-=N-j;
            a+=j;
            while(j<N&&Y[j+1]<=i)j++;
            y.push_back(a);
        }
    }
    auto mni=min_element(y.begin(),y.end());
    int ans=0;
    {
        int j=0,a=0;
        FOR(i,1,N)a+=abs(-(int)(4e6+1)-X[i]);
        FOR(i,-4e6,4e6){
            a-=N-j;
            a+=j;
            while(j<N&&X[j+1]<=i)j++;
            if(a+*mni>D)continue;
            int R=upper_bound(mni,y.end(),D-a)-y.begin();
            int L=lower_bound(y.begin(),mni+1,D-a,greater{})-y.begin();
            ans+=R-L;
        }
    }
    cout<<ans<<endl;
}
