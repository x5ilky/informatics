//
// 
//

#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N);
    Vec<int>A(N+1);read(A);
    multiset<int>bef,aft;
    Vec<pii>rmax={{-1e18,0}};
    int ps=0;
    FOR(i,1,N){
        if(A[i]<0)continue;
        ps+=A[i];
        if(ps>rmax.back().first)
            rmax.push_back({ps,i});
    }
    Vec<pii>pos;
    FOR(i,1,N)if(A[i]>=0)pos.push_back({A[i],i});
    Vec<int>ans(2*N+1);
    pos.rsort(0);
    FOR(i,0,pos.size()-1)ans[i+1]=ans[i]+pos[i].first;
    
    FOR(i,rmax.back().second+1,N){
        if(A[i]<0)aft.insert(A[i]);
    }
    FOR(i,1,rmax[rmax.size()-1].second-1){
        if(A[i]<0)bef.insert(A[i]);
    }
    int i=pos.size()+1,taken=i-1;
    while(rmax.size()>1){
        // r2 r1
        pii r1=rmax[rmax.size()-1],r2=rmax[rmax.size()-2];
        dcheck(r1);
        dcheck(r2);
        dcheck(bef);
        dcheck(aft);
        while(aft.size()){
            taken++;
            dcheck(i);
            dcheck(taken);
            if(taken>=i){
                ans[i++]=r1.first;
            }
            aft.erase(aft.begin());
        }
        if(i>N)break;
        int c=r1.first;
        auto it=--bef.end();
        while(bef.size()&&c>r2.first&&i<=N){
            int v=*it;
            if(c+v<=r2.first)break;
            c+=v;
            ans[i++]=c;
            if(it==bef.begin()||i>N)break;
            it--;
        }
        FOR(i,r2.second+1,r1.second){
            if(A[i]<0)aft.insert(A[i]),bef.erase(bef.find(A[i]));
        }
        rmax.pop_back();
    write(ans);
    }

    write(ans);

}
