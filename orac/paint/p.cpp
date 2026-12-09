#include "silky/stl.hpp"
#define int long long
using namespace std;
signed main() {
    READ(int,R,C,Q);
    Vec<ai3>q(R+Q+1);
    FOR(i,1,R){
        q[i]={1,i,0};
    }
    FOR(qq,1,Q){
        READ(int,t,a,x);
        q[qq+R]={t,a,x};
    }
    map<int,int>cnt;
    Vec<short>r(R+1),c(C+1);
    ROF(qq,Q+R,1){
        auto[t,a,x]=q[qq];
        if(t==1){
            if(r[a])continue;
            r[a]=1;
            if(C)cnt[x]+=C;
            R--;
        }else if(t==2){
            if(c[a])continue;
            c[a]=1;
            if(R)cnt[x]+=R;
            C--;
        }
    }
    write((int)cnt.size());
    for(auto[k,v]:cnt)cout<<k<<" "<<v<<endl;
}
