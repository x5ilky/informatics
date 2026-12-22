// Silky Template Library
#ifndef _SILKY_TL
#define _SILKY_TL
#include <bits/stdc++.h>

using ll=long long;

template <class T>
struct Reader;
#define _impl_read_cin(t) \
    template<> \
    struct Reader<t> { \
        static void read(t&v) { \
            std::cin>>v; \
        } \
    };
_impl_read_cin(int);
_impl_read_cin(bool);
_impl_read_cin(std::string);
_impl_read_cin(char);
_impl_read_cin(short);
_impl_read_cin(ll);
_impl_read_cin(float);
_impl_read_cin(double);
template <class T>
struct Writer;
#define _impl_write_cout(t) \
    template<> \
    struct Writer<t> { \
        static void write(const t&v) { \
            std::cout<<v; \
        } \
    };
_impl_write_cout(int);
_impl_write_cout(bool);
_impl_write_cout(std::string);
_impl_write_cout(char);
_impl_write_cout(short);
_impl_write_cout(ll);
_impl_write_cout(float);
_impl_write_cout(double);

template <class T>
struct Vec : std::vector<T> {
    using std::vector<T>::vector;
#define _wrap_ret_void(fn) \
    void fn(int i, int j){ \
        std::fn(this->begin()+i, this->begin()+(j+1)); \
    } \
    void fn(int i=1){ \
        fn(i,this->sz()-1); \
    }
#define _wrap_ret_it(fn) \
    int fn(const T&v,int i,int j){ \
        return std::fn(this->begin()+i,this->begin()+(j+1),v)-this->begin(); \
    } \
    int fn(const T&v,int i=1){ \
        return fn(v,i,this->sz()-1); \
    }
#define _wrap_ret_range(fn) \
    void fn(const T&v,int i,int j){ \
        std::fn(this->begin()+i,this->begin()+(j+1),v); \
    } \
    void fn(const T&v,int i=1){ \
        fn(v,i,this->sz()-1); \
    }
    _wrap_ret_it(find);
    _wrap_ret_it(lower_bound);
    _wrap_ret_it(upper_bound);
    _wrap_ret_void(reverse);
    _wrap_ret_void(sort);
    _wrap_ret_range(fill);


    Vec(const std::vector<T>&V) {
        this->reserve(V.size()+1);
        this->emplace_back();
        for(auto&x:V)this->emplace_back(std::move(x));
    }
    template <class F>
    void sort(F fn,int l,int r){
        std::sort(this->begin()+l,this->begin()+(r+1),fn);
    }
    template <class F>
    void sort(F fn,int l=1){
        std::sort(this->begin()+l,this->end(),fn);
    }
    template <class F>
    void uniquify(F fn,int l,int r){
        sort(fn,l,r);
        this->erase(std::unique(this->begin()+l,this->begin()+(r+1)),this->begin()+(r+1));
    }
    template <class F>
    void uniquify(F fn,int l=1){
        uniquify(fn,l,this->size()-1);
    }
    void uniquify(int l,int r){
        uniquify(std::less<T>{},l,r);
    }
    void uniquify(int l=1){
        uniquify(std::less<T>{},l,this->size()-1);
    }
    static Vec<T> from_zero(std::vector<T> V) {
        Vec<T>A;
        A.reserve(V.size()+1);
        A.emplace_back();
        for(auto&x:V)A.emplace_back(std::move(x));
        return A;
    }
    int sz() const {
        return this->size();
    }
    // DOES NOT INCLUDE ZEROTH ELEMENT
    Vec<T> ps() {
        Vec<T>A(sz());
        for(int i=1;i<=sz()-1;i++){
            A[i]=A[i-1]+(*this)[i];
        }
        return A;
    }
    // Constructs difference array
    // Note this difference array DOES include the zeroth element
    // This assumes arr[0] = 0 so that dif[1] = arr[1].
    Vec<T> dif() {
        Vec<T>A(sz()+1);
        for(int i=1;i<=sz();i++){
            A[i]=(*this)[i]-(*this)[i-1];
        }
        return A;
    }
    T rsum(int l,int r){
        return (*this)[r]-(*this)[l-1];
    }
    T sum(int l,int r){
        return std::accumulate(this->begin()+l,this->begin()+(r+1),(T)0);
    }
    T sum(int l=1){
        return sum(l,this->sz()-1);
    }
    T min(int l,int r){
        return *std::min_element(this->begin()+l,this->begin()+(r+1));
    }
    T min(int l=1){
        return min(l,this->sz()-1);
    }
    T max(int l,int r){
        return *std::max_element(this->begin()+l,this->begin()+(r+1));
    }
    T max(int l=1){
        return max(l,this->sz()-1);
    }
    template <class F>
    bool any(F fn,int l,int r){
        for(auto it=this->begin()+l;it!=this->begin()+(r+1);it++){
            if(fn(*it))return true;
        }
        return false;
    }
    template <class F>
    bool any(F fn,int l=1){
        return any(fn,l,this->sz()-1);
    }
    template <class F>
    bool all(F fn,int l,int r){
        for(auto it=this->begin()+l;it!=this->begin()+(r+1);it++){
            if(!fn(*it))return false;
        }
        return true;
    }
    template <class F>
    bool all(F fn,int l=1){
        return all(fn,l,this->sz()-1);

    }
    void rsort(int l,int r){
        std::sort(this->begin()+l,this->begin()+(r+1),std::greater<T>{});
    }
    void rsort(int l=1){
        rsort(l,this->sz()-1);
    }
};

template<class T,int N>
struct VecSImpl {
    using type = Vec<typename VecSImpl<T,N-1>::type>;
};

template<class T>
struct VecSImpl<T,0> {
    using type = T;
};
template <class T,int cnt>
using VecS = typename VecSImpl<T,cnt>::type;


template <class T>
struct Reader<Vec<T>> {
    static void read(Vec<T>&v) {
        for(int i=1;i<=v.size()-1;i++)
            Reader<T>::read(v[i]);
    }
};
template <class T>
struct Writer<Vec<T>> {
    static void write(const Vec<T>&v) {
        for(int i=1;i<=v.size()-1;i++){
            if(i!=1)std::cout<<" ";
            Writer<T>::write(v[i]);
        }
    }
};
template <class T,auto n>
struct Reader<std::array<T,n>> {
    static void read(std::array<T,n>&v) {
        for(int i=1;i<=n;i++)
            Reader<T>::read(v[i-1]);
    }
};
template <class T,auto n>
struct Writer<std::array<T,n>> {
    static void write(const std::array<T,n>&v) {
        for(int i=1;i<=n;i++){
            if(i!=1)std::cout<<" ";
            Writer<T>::write(v[i-1]);
        }
    }
};
template <class T>
struct Writer<Vec<Vec<T>>> {
    static void write(const Vec<Vec<T>>&v) {
        for(int i=1;i<=v.size()-1;i++){
            Writer<Vec<T>>::write(v[i]);
            std::cout<<"\n";
        }
    }
};
template <class T,class U>
struct Reader<std::pair<T,U>> {
    static void read(std::pair<T,U>&v) {
        Reader<T>::read(v.first);
        Reader<U>::read(v.second);
    }
};
template <class T,class U>
struct Writer<std::pair<T,U>> {
    static void write(const std::pair<T,U>&v) {
        Writer<T>::write(v.first);
        Writer<U>::write(v.second);
    }
};

template<class T>
void read_one(T& x) {
    Reader<T>::read(x);
}
template<class... T>
void read(T&... x) {
    (read_one(x), ...);
}

template<class T>
void write_one(T& x) {
    Writer<T>::write(x);
}
template<class... T>
void write(T... x) {
    (write_one(x), ...);
    std::cout<<'\n';
}
struct DSU {
    Vec<int>e;
    DSU(int n):e(n,-1){}
    int operator[](int x){return e[x]<0?x:e[x]=(*this)[e[x]];}
    int operator()(int x,int y) {
        x=(*this)[x],y=(*this)[y];
        if(x==y)return 0;
        if(e[x]<e[y]) std::swap(x, y);
        e[y]+=e[x];
        e[x]=y;
        return 1;
    }
};
using pii=std::pair<ll,ll>;
using ai2=std::array<ll,2>;
using ai3=std::array<ll,3>;
using ai4=std::array<ll,4>;
struct uvw{
    ll u,v,w;
    auto operator<=>(const uvw&o)const=default;
};
template<>
struct Reader<pii> {
    static void read(pii&v) {
        Reader<ll>::read(v.first);
        Reader<ll>::read(v.second);
    }
};
template <>
struct Writer<pii> {
    static void write(const pii&v) {
        Writer<ll>::write(v.first);
        Writer<ll>::write(v.second);
    }
};

template <bool directed = 0>
struct Graph{
    int N;
    Vec<Vec<pii>>g;
    Graph(int N):N(N),g(N+1){}
    Vec<pii>& operator[](int u){
        return g[u];
    }
    void operator()(int u,int v,int w=1){
        g[u].push_back({v,w});
        if(!directed)g[v].push_back({u,w});
    }
    int deg(int u){
        return g[u].size();
    }
    template<bool weighted=false>
    void read_graph(int M) {
        for(int i=1;i<=M;i++){
            int u,v;read(u,v);
            int w=1;
            if(weighted)read(w);
            (*this)(u,v,w);
        }
    }
    template<bool weighted=false>
    void read_tree() {
        read_graph<weighted>(N-1);
    }
    template<int node_index_offset = 1>
    void input_from_vecs(const std::vector<int>&P,const std::vector<int>&Q) {
        int M=P.size();
        for(int i=0;i<M;i++)
            (*this)(P[i]+node_index_offset,Q[i]+node_index_offset);
    }
    void input_from_vecs(const Vec<int>&P,const Vec<int>&Q) const{
        int M=P.sz()-1;
        for(int i=1;i<=M;i++)
            (*this)(P[i],Q[i]);
    }
    int centroid(int u = 1) {
        Vec<int>sz(N+1,1);
        std::function<void(int,int)>dfs=[&](int u,int p){
            for(auto [v,_]:g[u]){
                if(v==p)continue;
                dfs(v,u);
                sz[u]+=sz[v];
            }
        };
        dfs(u,-1);
        std::function<int(int,int)>dfs2=[&](int u,int p){
            for(auto [v,_]:g[u]){
                if(v!=p&&sz[v]>N/2)return dfs2(v,u);
            }
            return u;
        };
        return dfs2(u,-1);
    }
    Vec<int> top_sort() const {
        Vec<int> deg(N+1);
        for(int u=1;u<=N;u++)
            for(auto [v,_]:g[u])
                deg[v]++;
        std::queue<int>q;
        for(int u=1;u<=N;u++)
            if(deg[u]==0)
                q.push(u);
        Vec<int> ord;
        while(q.size()){
            int u=q.front();
            q.pop();
            ord.push_back(u);
            for(auto [v,_]:g[u])
                if(--deg[v]==0)
                    q.push(v);
        }
        if(ord.size()!=N)
            return {};
        return ord;
    }
};
/**
 * component number of `u` is `comp[u]`.
 */
struct SCC {
    Graph<1>&g;
    Vec<int>tin,tlow,comp,st,root;
    int t=1,comps=0;
    SCC(Graph<1>&g):g(g),tin(g.N+1,-1),tlow(g.N+1,-1),comp(g.N+1,-1),root(g.N+1,-1){}
    Graph<1>scc() {
        t=1;
        for(int i=1;i<=g.N;i++)if(tin[i]==-1)dfs(i);
        Graph<1>g2(comps);
        for(int u=1;u<=g.N;u++)
            for(auto [v,w]:g[u])
                if(comp[u]!=comp[v])
                    g2(comp[u],comp[v],w);
        return g2;
    }
private:
    void dfs(int u) {
        tlow[u]=tin[u]=++t;
        st.push_back(u);
        for(auto [v,_]:g[u]){
            if(tin[v]==-1)dfs(v);
            if(comp[v]==-1)tlow[u]=std::min(tlow[u],tlow[v]);
        }
        if(tlow[u]==tin[u]){
            int c=++comps;
            root[c]=u;
            while(true){
                auto v=st.back();st.pop_back();
                comp[v]=c;
                if(u==v)break;
            }
        }
    }
};
template <class T>
constexpr int lg(T x) {
#if __cplusplus >= 202002L
    using U = std::make_unsigned_t<T>;
    return std::bit_width(static_cast<U>(x)) - 1;
#else
    using U = std::make_unsigned_t<T>;
    if constexpr (sizeof(U) <= sizeof(unsigned))
        return 31 - __builtin_clz(static_cast<unsigned>(x));
    else
        return 63 - __builtin_clzll(static_cast<unsigned ll>(x));
#endif
}
template<typename T,auto id,auto f>
struct Stable{
    int N,K;
    Vec<Vec<T>>st;
    Stable(const Vec<T>&A){
        N=A.size()-1;
        K=lg(N)+2;
        st.resize(K+1,Vec<T>(N+1));
        std::copy(A.begin(),A.end(),st[0].begin());
        for(int i=1;i<=K;i++)
            for(int j=0;j+(1<<i)-1<=N;j++)
                st[i][j]=f(st[i-1][j],st[i-1][j+(1<<(i-1))]);
    }
    T query_sum(int l,int r){
        if(r<l)return id();
        T sum=id();
        for(int i=K;i>=0;i--)
            if((1<<i)<=r-l+1){
                sum=f(sum,st[i][l]);
                l+=1<<i;
            }
        return sum;
    }
    T query_min(int l,int r){
        if(r<l)return id();
        int i=std::bit_width((unsigned)(r-l+1))-1;
        return f(st[i][l],st[i][r-(1<<i)+1]);
    }
};
namespace MonoidAdd{
    using T=ll;
    constexpr T id(){ return 0; };
    constexpr T op(T a,T b){ return a+b; };
};
namespace MonoidMin{
    using T=ll;
    constexpr T id(){ return LLONG_MAX; };
    constexpr T op(T a,T b){ return std::min(a,b); };
};
namespace MonoidMax{
    using T=ll;
    constexpr T id(){ return LLONG_MIN; };
    constexpr T op(T a,T b){ return std::max(a,b); };
};
using StableSum=Stable<ll, MonoidAdd::id,MonoidAdd::op>;
using StableMin=Stable<ll, MonoidMin::id,MonoidMin::op>;
using StableMax=Stable<ll, MonoidMax::id,MonoidMax::op>;
struct DoubleFenwick {
    int N;
    Vec<ll>T1,T2;
    DoubleFenwick(int N):N(N),T1(N+2),T2(N+2) {}
    void add(Vec<ll>&T,int i,ll x) {
        for (;i<=N;i+=i&-i)T[i]+=x;
    }
    ll query(const Vec<ll>&T,int i) const {
        ll ans=0;
        for (;i>0;i-=i&-i)ans+=T[i];
        return ans;
    }
    void range_add(int l, int r, ll x) {
        add(T1,l,x);
        add(T1,r+1,-x);
        add(T2,l,x*(l-1));
        add(T2,r+1,-x*r);
    }
    ll prefix_sum(int i) const {
        return query(T1,i)*i-query(T2,i);
    }
    ll range_sum(int l,int r) const {
        return prefix_sum(r)-prefix_sum(l-1);
    }
};
template <class T,auto id,auto op>
struct RSegtree {
    Vec<T>tree;
    int N;
    RSegtree(int N):tree(N*4,id()),N(N) {}
    void update(int pos,const T&a){
        update(1,1,N,pos,a);
    }
    void update(int v, int tl, int tr, int pos, const T&a) {
        if(tl==tr){
            tree[v]=a;
        } else {
            int tm=(tl+tr)/2;
            if (pos<=tm) update(v*2,tl,tm,pos,a);
            else update(v*2+1,tm+1,tr,pos,a);
            tree[v]=op(tree[v*2],tree[v*2+1]);
        }
    }
    
    T query(int v, int tl, int tr, int ql, int qr) {
        if (ql<=tl&&tr<=qr) {
            return tree[v];
        } else {
            int tm=(tl+tr)/2;T ans=id();
            if (ql<=tm)ans=op(ans,query(v*2,tl,tm,ql,qr));
            if (qr>tm)ans=op(ans,query(v*2+1,tm+1,tr,ql,qr));
            return ans;
        }
    }
    T query(int l,int r){
        r=std::min(r,N);
        l=std::max(l,1);
        if(r<l)return id();
        return query(1,1,N,l,r);
    }
};
template<class T,auto id,auto op>
struct ISegtree {
    int n;
    Vec<T>t;
    ISegtree(int N):n(N),t(2*N,id()){}
    T& operator[](int i) {return t[n+i-1];}
    void build(){
        for(int i=n-1;i;--i)t[i]=op(t[i<<1],t[i<<1|1]);
    }
    void update(int p,T x) {
        for(t[p+=n-1]=x;p>>=1;)t[p]=op(t[p<<1],t[p<<1|1]);
    }
    T query(int l,int r)const{
        if(r<l)return id();
        T L=id(),R=id();
        for (l+=n-1,r+=n;l<r;l>>=1,r>>=1){
            if(l&1)L=op(L,t[l++]);
            if(r&1)R=op(t[--r],R);
        }
        return op(L,R);
    }
    // Largest r such that op(a[l..r]) satisfies f.
    // Returns l-1 if the first element fails.
    template<class F>
    int max_right(int l,F f)const{
        if(l>n)return n;
        T s=id();
        for(l+=n-1;;l>>=1){
            while(!(l&1))l>>=1;
            if(!f(op(s,t[l]))){
                while(l<n){
                    l<<=1;
                    if(f(op(s,t[l]))){
                        s=op(s,t[l]);
                        ++l;
                    }
                }
                return l-n;
            }
            s=op(s,t[l]);
            if((l&-l)==l)break;
            ++l;
        }
        return n;
    }
    // Largest l such that f(op(a[l..r])) is true.
    // Returns 0 if no such l exists.
    template<class F>
    int find_last(int r, F f) const {
        return min_left(r, [&](const T& x) {
            return !f(x);
        }) - 1;
    }

    // Smallest l such that op(a[l..r]) satisfies f.
    // Returns r+1 if the last element fails.
    template<class F>
    int min_left(int r,F f)const{
        if(r<1)return 1;
        T s=id();
        for(r+=n;;r>>=1){
            --r;
            while(r>1&&(r&1))r>>=1;
            if(!f(op(t[r],s))){
                while(r<n){
                    r=r<<1|1;
                    if(f(op(t[r],s))){
                        s=op(t[r],s);
                        --r;
                    }
                }
                return r+2-n;
            }
            s=op(t[r],s);
            if((r&-r)==r)break;
        }
        return 1;
    }
    template<class F>
    int find_first(int l,F f)const{
        return max_right(l,[&](T x){return !f(x);})+1;
    }
};

using SegtreeSum=ISegtree<ll, MonoidAdd::id,MonoidAdd::op>;
using SegtreeMin=ISegtree<ll, MonoidMin::id,MonoidMin::op>;
using SegtreeMax=ISegtree<ll, MonoidMax::id,MonoidMax::op>;
struct LazySegTree {
    struct Node {
        ll sum=0,mn=LLONG_MAX,mx=LLONG_MIN;

        static Node merge(Node a,Node b){
            return {
                a.sum+b.sum,
                std::min(a.mn,b.mn),
                std::max(a.mx,b.mx)
            };
        }
    };

    struct Tag {
        ll x=0;
        bool set=false;

        void compose(Tag b){
            if(b.set)*this=b;
            else x+=b.x;
        }

        bool empty() const { return !set&&!x; }
    };

    int n,L,R;
    Vec<Node> t;
    Vec<Tag> lazy;

    LazySegTree(int n,int l,int r):
        n(n),L(l),R(r),
        t(4*n+5,Node{0,0,0}),lazy(4*n+5){}

    LazySegTree(int n):LazySegTree(n,1,n){}

    LazySegTree(const Vec<ll>&a):
        LazySegTree((int)a.size()-1){
        if(n)build(1,L,R,a);
    }

    void add(int l,int r,ll x){ upd(l,r,{x,false}); }
    void set(int l,int r,ll x){ upd(l,r,{x,true}); }

    void upd(int l,int r,Tag x){
        if(L<=R&&l<=r)upd(1,L,R,l,r,x);
    }

    Node query(int l,int r){
        if(L>R||l>r)return {};
        return query(1,L,R,l,r);
    }

    ll sum(int l,int r){ return query(l,r).sum; }
    ll min(int l,int r){ return query(l,r).mn; }
    ll max(int l,int r){ return query(l,r).mx; }
    ll operator[](int i){ return sum(i,i); }

private:
    void pull(int v){
        t[v]=Node::merge(t[v<<1],t[v<<1|1]);
    }

    void apply(int v,int l,int r,Tag x){
        auto &a=t[v];
        if(x.set)a={x.x*(r-l+1),x.x,x.x};
        else{
            a.sum+=x.x*(r-l+1);
            a.mn+=x.x;
            a.mx+=x.x;
        }
        lazy[v].compose(x);
    }

    void push(int v,int l,int r){
        if(l==r||lazy[v].empty())return;
        int m=(l+r)>>1;
        apply(v<<1,l,m,lazy[v]);
        apply(v<<1|1,m+1,r,lazy[v]);
        lazy[v]={};
    }

    void build(int v,int l,int r,const Vec<ll>&a){
        if(l==r){
            t[v]={a[l],a[l],a[l]};
            return;
        }
        int m=(l+r)>>1;
        build(v<<1,l,m,a);
        build(v<<1|1,m+1,r,a);
        pull(v);
    }

    void upd(int v,int l,int r,int ql,int qr,Tag x){
        if(qr<l||r<ql)return;
        if(ql<=l&&r<=qr){
            apply(v,l,r,x);
            return;
        }
        push(v,l,r);
        int m=(l+r)>>1;
        upd(v<<1,l,m,ql,qr,x);
        upd(v<<1|1,m+1,r,ql,qr,x);
        pull(v);
    }

    Node query(int v,int l,int r,int ql,int qr){
        if(qr<l||r<ql)return {};
        if(ql<=l&&r<=qr)return t[v];
        push(v,l,r);
        int m=(l+r)>>1;
        return Node::merge(
            query(v<<1,l,m,ql,qr),
            query(v<<1|1,m+1,r,ql,qr)
        );
    }
};

template<class T,auto id,auto op,int SZ>
struct PersistentSegtree{
    struct Node{
        int lc,rc;
        T val;
    };
    std::vector<Node> pool;
    int n,ptr=0;

    PersistentSegtree(int N):n(N),pool(SZ){
        pool[0]={0,0,id()};
    }

    int empty()const{return 0;}

    template<class A>
    int build(const A&a){
        return build(1,n,a);
    }

    int update(int u,int p,T x){
        return modify(u,1,n,p,x,true);
    }
    int set(int u,int p,T x){
        return update(u,p,x);
    }
    int add(int u,int p,T x){
        return modify(u,1,n,p,x,false);
    }

    T query(int u,int l,int r)const{
        if(r<l)return id();
        return query(u,1,n,l,r);
    }
    T sum(int u,int l,int r)const{
        return query(u,l,r);
    }
    T get(int u,int p)const{
        return query(u,p,p);
    }
    T all(int u)const{
        return pool[u].val;
    }

    // Smallest r such that f(op(a[l..r])) is true.
    // Returns n+1 if none exists.
    template<class F>
    int find_first(int u,int l,F f)const{
        T s=id();
        int p=first(u,1,n,l,s,f);
        return p?p:n+1;
    }

    // Largest l such that f(op(a[l..r])) is true.
    // Returns 0 if none exists.
    template<class F>
    int find_last(int u,int r,F f)const{
        T s=id();
        return last(u,1,n,r,s,f);
    }

    template<class F>
    int max_right(int u,int l,F f)const{
        return find_first(u,l,[&](const T&x){
            return !f(x);
        })-1;
    }

    template<class F>
    int min_left(int u,int r,F f)const{
        return find_last(u,r,[&](const T&x){
            return !f(x);
        })+1;
    }

    template<class F>
    int walk(int u,F f)const{
        return find_first(u,1,f);
    }

    int kth(int u,T k)const{
        if(k<=T{}||k>all(u))return n+1;
        return walk(u,[&](const T&x){return x>=k;});
    }

private:
    int clone(int u){
        assert(ptr+1<SZ);
        pool[++ptr]=pool[u];
        return ptr;
    }

    void pull(int u){
        pool[u].val=op(pool[pool[u].lc].val,
                       pool[pool[u].rc].val);
    }

    template<class A>
    int build(int l,int r,const A&a){
        int u=clone(0);
        if(l==r){
            pool[u].val=a[l];
            return u;
        }
        int m=(l+r)>>1;
        pool[u].lc=build(l,m,a);
        pool[u].rc=build(m+1,r,a);
        pull(u);
        return u;
    }

    int modify(int u,int l,int r,int p,T x,bool assign){
        int v=clone(u);
        if(l==r){
            pool[v].val=assign?x:op(pool[u].val,x);
            return v;
        }
        int m=(l+r)>>1;
        if(p<=m)
            pool[v].lc=modify(pool[u].lc,l,m,p,x,assign);
        else
            pool[v].rc=modify(pool[u].rc,m+1,r,p,x,assign);
        pull(v);
        return v;
    }

    T query(int u,int l,int r,int ql,int qr)const{
        if(!u||qr<l||r<ql)return id();
        if(ql<=l&&r<=qr)return pool[u].val;
        int m=(l+r)>>1;
        return op(query(pool[u].lc,l,m,ql,qr),
                  query(pool[u].rc,m+1,r,ql,qr));
    }

    template<class F>
    int first(int u,int l,int r,int ql,T&s,F&f)const{
        if(r<ql)return 0;
        if(ql<=l){
            T nxt=op(s,pool[u].val);
            if(!f(nxt)){
                s=nxt;
                return 0;
            }
            if(l==r)return l;
        }
        int m=(l+r)>>1;

        int p=first(pool[u].lc,l,m,ql,s,f);
        if(p)return p;
        return first(pool[u].rc,m+1,r,ql,s,f);
    }

    template<class F>
    int last(int u,int l,int r,int qr,T&s,F&f)const{
        if(qr<l)return 0;
        if(r<=qr){
            T nxt=op(pool[u].val,s);
            if(!f(nxt)){
                s=nxt;
                return 0;
            }
            if(l==r)return l;
        }
        int m=(l+r)>>1;
        int p=last(pool[u].rc,m+1,r,qr,s,f);
        if(p)return p;
        return last(pool[u].lc,l,m,qr,s,f);
    }
};
template<int SZ>
using PSegtreeSum=PersistentSegtree<ll,MonoidAdd::id,MonoidAdd::op,SZ>;
template<int SZ>
using PSegtreeMin=PersistentSegtree<ll,MonoidMin::id,MonoidMin::op,SZ>;
template<int SZ>
using PSegtreeMax=PersistentSegtree<ll,MonoidMax::id,MonoidMax::op,SZ>;

template <typename T>
struct CoordCompress {
    struct idx{
        int val;
        constexpr operator int()const{
            return val;
        }
    };
    std::vector<T>a;
    template<class R>
    CoordCompress(const R&r):a(std::begin(r),std::end(r)){
        std::sort(a.begin(),a.end());
        a.erase(std::unique(a.begin(),a.end()),a.end());
    }
    CoordCompress(const Vec<T>&v,int l=1,int r=-1):a(v.begin()+l,v.begin()+((r==-1?v.size()-1:r)+1)){
        std::sort(a.begin(),a.end());
        a.erase(std::unique(a.begin(),a.end()),a.end());
    }
    idx operator[](T x)const{
        return {int(std::lower_bound(a.begin(),a.end(),x)-a.begin())+1};
    }
    T operator()(idx i)const{
        return a[i.val-1];
    }
    int size()const{return a.size();}
};

template <typename T>
T& chmin(T&v, const T&a){
    v=std::min(v,a);
    return v;
}
template <typename T>
T& chmax(T&v, const T&a){
    v=std::max(v,a);
    return v;
}


struct RangeContainer{
    std::map<ll,ll> ranges;
    void add(ll l,ll r){
        auto it=ranges.lower_bound(l);
        if(it!=ranges.begin()&&prev(it)->second>=l-1)--it;
        while(it!=ranges.end()&&it->first<=r+1){
            l=std::min(l,it->first);
            r=std::max(r,it->second);
            it=ranges.erase(it);
        }
        ranges[l]=r;
    }
    auto containing(ll x){
        auto it=ranges.upper_bound(x);
        if(it==ranges.begin())return ranges.end();
        --it;
        return it->second>=x?it:ranges.end();
    }
    auto containing(ll l,ll r){
        auto it=containing(l);
        return it!=ranges.end()&&it->second>=r?it:ranges.end();
    }
    auto overlapping(ll l,ll r){
        auto it=ranges.upper_bound(l);
        if(it!=ranges.begin()&&prev(it)->second>=l)return prev(it);
        if(it!=ranges.end()&&it->first<=r)return it;
        return ranges.end();
    }
};

template <typename T,auto def=T{}>
struct TimerArray {
    int t=1,N;
    Vec<T>V;
    Vec<int>V2;
    TimerArray(int N):N(N),V(N,def),V2(N,0){}
    int clear() {
        return ++t;
    }
    T& get(int idx){
        if(V2[idx]!=t)V[idx]=def,V2[idx]=t;
        return V[idx];
    }
    T& operator[](size_t idx) {
        return get(idx);
    }
};
struct Line {
    ll a,b;
    ll operator()(ll v){
        return a*v+b;
    }
    auto operator<=>(const Line&other) const = default;
};
struct lichao {
    Vec<Line>T,lines;
    lichao(int N):T(4*N){}
    void add(Line L){
        lines.push_back(L);
        add(1,-1e5,1e5,L);
    }
    void add(int v,int tl,int tr,Line L){
        int tm=(tl+tr)/2;
        bool l=L(l)<T[v](l);
        bool m=L(tm)<T[v](tm);
        if(m)std::swap(L,T[v]);
        if(tl==tr)return;
        if(l!=m)add(v*2,tl,tm,L);
        else add(v*2+1,tm+1,tr,L);
    }
    ll query(int v,int tl,int tr,ll a){
        ll res=T[v](a);
        if(tl==tr)return res;
        int tm=(tl+tr)/2;
        if(a<=tm)return std::min(res,query(v*2,tl,tm,a));
        else return std::min(res,query(v*2+1,tm+1,tr,a));
    }
};
// pointer lichao
template <auto range_mn=-1e5,auto range_mx=1e5>
struct plichao {
    static constexpr ll INF = 4e18;
    static constexpr int L=range_mn,R=range_mx;
    struct Node {
        Line f{0,INF};
        Node *lc=nullptr, *rc = nullptr;
    };
    Node* root = nullptr;
    Vec<Line> lines;
    void add(Line f) {
        lines.push_back(f);
        add(root, L, R, f);
    }
    void add(Node*& v, int tl, int tr, Line f) {
        if (!v) {
            v = new Node{f};
            return;
        }
        int tm = tl + (tr-tl)/2;
        bool l = f(tl) < v->f(tl);
        bool m = f(tm) < v->f(tm);
        if (m) std::swap(f, v->f);
        if (tl == tr) return;
        if (l != m) add(v->lc, tl, tm, f);
        else add(v->rc, tm+1, tr, f);
    }
    ll query(Node* v, int tl, int tr, ll x) const {
        if (!v) return INF;
        ll res = v->f(x);
        if (tl == tr) return res;
        int tm = tl + (tr-tl)/2;
        if (x <= tm)
            return std::min(res, query(v->lc, tl, tm, x));
        return std::min(res, query(v->rc, tm+1, tr, x));
    }
    ll query(ll x) const {
        return query(root, L, R, x);
    }
    void merge(plichao& other) {
        if (lines.size() < other.lines.size()) {
            std::swap(root, other.root);
            lines.swap(other.lines);
        }
        for (auto f : other.lines) add(f);
        other.lines.clear();
    }
};

template <typename T>
using PQ=std::priority_queue<T>;
template <typename T>
using PQGT=std::priority_queue<T,std::vector<T>,std::greater<T>>;

#define FOR(i,a,b) for(int i=(int)(a);i<=(int)(b);i++)
#define ROF(i,a,b) for(int i=(int)(a);i>=(int)(b);i--)
#define IOIV(src,dst) \
    Vec<std::remove_cvref_t<decltype(src[0])>>dst(src.size()+1); \
    for(int i=1;i<=src.size();i++)dst[i]=src[i-1];
#define LAM(t,v) ([&](t){ return (v); })

#include "./debug.hpp"

#define fastio() std::cin.tie(0)->sync_with_stdio(0)
#ifdef DEBUG
#define dprint(...) dbg::println(__VA_ARGS__)
#define dwrite(v) write(v)
#define dcheck(v) dbg::println(sYELLOW "{}" sGRAY " = " sRESET "{}",#v,v)
#else
#define dprint(...) 
#define dwrite(v) void()
#define dcheck(v) 
#endif

#define READ(t,...) t __VA_ARGS__; read(__VA_ARGS__)

#ifdef PRAGMA
#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#endif//PRAGMA

inline ll sqdist(pii a,pii b){
    ll dx=(b.first-a.first);
    ll dy=(b.second-a.second);
    return dx*dx+dy*dy;
}
inline int YES(bool x){
    std::cout<<(x?"YES\n":"NO\n");
    return 0;
}
inline int Yes(bool x){
    std::cout<<(x?"Yes\n":"No\n");
    return 0;
}
inline int Possible(bool x){
    std::cout<<(x?"Possible\n":"Impossible\n");
    return 0;
}
inline int POSSIBLE(bool x){
    std::cout<<(x?"POSSIBLE\n":"IMPOSSIBLE\n");
    return 0;
}

#ifdef DEBUG
#define Tmain() _asdfasdf(){ return 0; } int solve(); signed main() { READ(int,T); FOR(tt,1,T) { dprint("[[Testcase {}]]",tt); int ret=solve(); if(ret)return ret; } } int solve()
#define debug() if(1)
#else
#define Tmain() _asdfasdf(){ return 0; } int solve(); signed main() { READ(int,T); FOR(tt,1,T) { int ret=solve(); if(ret)return ret; } } int solve()
#define debug() if(0)
#endif//DEBUG


#define RTREE(N,g) FOR(i,1,(N)-1){READ(int,u,v);(g)[u].push_back(v);(g)[v].push_back(u);}


#endif

// int main() {
//     int N;read(N);
//     Vec<Vec<int>>A(N+1,Vec<int>(N+1));
//     read(A);
//     write(A);
//     SegtreeSum st(100);
//     write(st.query(1,5));
// }
