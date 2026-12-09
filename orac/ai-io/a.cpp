#define PRAGMA
#include "silky/stl.hpp"
using namespace std;
std::pmr::unsynchronized_pool_resource pool;
#define int long long
// time squeeze my tits
// gpt wrote this multiset optimisation
// everything else is my code
// :sob:
struct heap{
    vector<int>a,b;
    void insert(int x,bool building){
        a.push_back(x);
        if(!building)push_heap(a.begin(),a.end(),greater<int>());
    }
    void pop(vector<int>&v){
        pop_heap(v.begin(),v.end(),greater<int>());
        v.pop_back();
    }
    void remove(int x){
        if(!a.empty()&&a.front()==x){
            pop(a);
        }else{
            b.push_back(x);
            push_heap(b.begin(),b.end(),greater<int>());
        }
    }
    void build(){
        make_heap(a.begin(),a.end(),greater<int>());
    }
    int query(){
        while(!b.empty()&&!a.empty()&&a.front()==b.front()){
            pop(a);
            pop(b);
        }
        return a.empty()?1e18:a.front();
    }
};

template<auto m>
struct segtree{
    int N;
    bool building=true;
    pmr::vector<heap>i;
    segtree(int N):N(N),i(2*N,&pool){}
    void insert(int l,int r,int a){
        for(l+=N,r+=N+1;l<r;l>>=1,r>>=1){
            if(l&1)i[l++].insert(a,building);
            if(r&1)i[--r].insert(a,building);
        }
    }
    void remove(int l,int r,int a){
        for(l+=N,r+=N+1;l<r;l>>=1,r>>=1){
            if(l&1)i[l++].remove(a);
            if(r&1)i[--r].remove(a);
        }
    }
    void build(){
        for(auto &h:i)h.build();
        building=false;
    }
    int query(int p,int a){
        int ans=1e18;
        for(p+=N;p;p>>=1){
            ans=min(ans,m*a+i[p].query());
        }
        return ans;
    }
};
signed main() {
    fastio();
    READ(int,N,L,Q);
    vector<int>U(N+1),V(N+1);
    FOR(i,1,N){
        READ(int,u,v);
        U[i]=u;
        V[i]=v;
    }
    vector<pii>qs;
    qs.reserve(Q);
    FOR(qq,1,Q){
        string T;cin>>T;
        if(T=="T"){
            READ(int,x);
            qs.push_back({0,x});
        }
        if(T=="M"){
            READ(int,i,v);
            qs.push_back({i,v});
        }
    }
    // FUCK YOU COORDINATE COMPRESSION
    // WHY THE FUCK IS L EVEN A VARIABLE
    // COORDINATE COMPRESSION IS A LIE TO MAKE YOUR PROGRAMS ARTIFICIALLY LONGER
    bool pre=true;
    vector<int>xs;
    int K=0;
    map<int,int>freq;
    set<int>pos;
    freq[0]=N;
    pos.insert(0);
    auto prv=[&](auto it){
        return it==pos.begin()?prev(pos.end()):prev(it);
    };
    auto nxt=[&](auto it){
        return ++it==pos.end()?pos.begin():it;
    };
    segtree<1>up{1};
    segtree<-1>down{1};
    auto upd=[&](auto &st,int l,int r,int a,bool add){
        if(pre||l>r)return;
        int ql=lower_bound(xs.begin(),xs.end(),l)-xs.begin();
        int qr=upper_bound(xs.begin(),xs.end(),r)-xs.begin()-1;
        if(ql>qr)return;
        if(add)st.insert(ql,qr,a);
        else st.remove(ql,qr,a);
    };
    auto aupd=[&](int l,int r,bool add){
        if(l<=r)l+=L;
        int lft=-r;
        int rgt=L-l;
        int mid=lft+(rgt-lft)/2;
        for(int d:{0ll,L}){
            upd(up,lft+d,mid+d,L-l+2*r-d,add);
            upd(down,mid+1+d,rgt+d,2*L-2*l+r+d,add);
        }
    };
    auto rem=[&](int u){
        if(--freq[u]>0)return;
        freq.erase(u);
        auto it=pos.find(u);
        if(pos.size()==1){
            aupd(u,u,false);
        }else{
            int l=*prv(it);
            int r=*nxt(it);
            aupd(u,l,false);
            aupd(r,u,false);
            aupd(r,l,true);
        }
        pos.erase(it);
    };
    auto add=[&](int v){
        if(freq[v]++>0)return;
        if(pos.empty()){
            pos.insert(v);
            aupd(v,v,true);
            return;
        }
        auto it=pos.lower_bound(v);
        if(it==pos.end())it=pos.begin();
        int l=*prv(it);
        int r=*it;
        aupd(r,l,false);
        aupd(v,l,true);
        aupd(r,v,true);
        pos.insert(v);
    };
    auto mv=[&](int u,int v){
        if(pre||u==v)return;
        rem(u);
        add(v);
    };
    auto query=[&](int x){
        x=(x%L+L)%L;
        if(pre){
            xs.push_back(x);
            return;
        }
        int p=lower_bound(xs.begin(),xs.end(),x)-xs.begin();
        int nz=(L-x)%L;
        auto lit=pos.lower_bound(nz);
        auto rit=pos.upper_bound(nz);
        int l=*prv(lit);
        int r=rit==pos.end()?*pos.begin():*rit;
        write(min<int>({
            up.query(p,x),
            down.query(p,x),
            (l-nz+L)%L,
            (nz-r+L)%L
        }));
    };
    auto solve=[&](){
        if(!pre){
            freq.clear();
            pos.clear();
            FOR(i,1,N){
                int p=(U[i]-V[i]+L)%L;
                freq[p]++;
                pos.insert(p);
            }
            for(auto it=pos.begin();it!=pos.end();it++){
                aupd(*nxt(it),*it,true);
            }
            up.build();
            down.build();
        }
        for(auto [i,v]:qs){
            if(i==0)query(1-v);
            else if(!pre){
                mv((U[i]-V[i]+L)%L,(v-V[i]+L)%L);
                U[i]=v;
            }
        }
    };
    solve();
    sort(xs.begin(),xs.end());
    xs.erase(unique(xs.begin(),xs.end()),xs.end());
    K=xs.size();
    pre=false;
    up=segtree<1>(K+1);
    down=segtree<-1>(K+1);
    solve();
}
