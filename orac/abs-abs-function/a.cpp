#include "silky/stl.hpp"
using namespace std;
#define int long long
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
struct node{
    int tl,tr;
    node *lc,*rc;
    int mnm;
    node(int tl,int tr):tl(tl),tr(tr),lc(nullptr),rc(nullptr),mnm(1e18){
    }
    int mn=1e18;
    void pull(){
        mn=1e18;
        if(mnm!=1e18)mn=m*(m>0?tl:tr)+mnm;
        if(lc!=nullptr)mn=min(mn,lc->mn);
        if(rc!=nullptr)mn=min(mn,rc->mn);
    }
    void insert(int ql,int qr,int a){
        if(ql>qr||qr<tl||tr<ql)return;
        if(ql<=tl&&tr<=qr){
            mnm=min(mnm,a);
            pull();
            return;
        }
        int tm=tl+(tr-tl)/2;
        if(ql<=tm){
            if(lc==nullptr)lc=new node(tl,tm);
            lc->insert(ql,qr,a);
        }
        if(qr>tm){
            if(rc==nullptr)rc=new node(tm+1,tr);
            rc->insert(ql,qr,a);
        }
        pull();
    }
    // void remove(int ql,int qr,int a){
    //     if(ql>qr||qr<tl||tr<ql)return;
    //     if(ql<=tl&&tr<=qr){
    //         i.remove(a);
    //         pull();
    //         return;
    //     }
    //     int tm=tl+(tr-tl)/2;
    //     if(ql<=tm){
    //         if(lc!=nullptr)lc->remove(ql,qr,a);
    //     }
    //     if(qr>tm){
    //         if(rc!=nullptr)rc->remove(ql,qr,a);
    //     }
    //     pull();
    // }
    int query(int ql,int qr){
        if(ql>qr||qr<tl||tr<ql)return 1e18;
        if(ql<=tl&&tr<=qr)return mn;
        int ans=1e18;
        int l=max(ql,tl),r=min(qr,tr);
        if(mnm!=1e18)ans=m*(m>0?l:r)+mnm;
        if(lc!=nullptr)ans=min(ans,lc->query(ql,qr));
        if(rc!=nullptr)ans=min(ans,rc->query(ql,qr));
        return ans;
    }
    int query(int a){
        int ans=1e18;
        if(mnm!=1e18)ans=m*a+mnm;
        if(tl==tr)return ans;
        int tm=tl+(tr-tl)/2;
        if(a<=tm){
            if(lc!=nullptr)ans=min(ans,lc->query(a));
        }
        if(a>tm){
            if(rc!=nullptr)ans=min(ans,rc->query(a));
        }
        return ans;
    }
};
signed main() {
    READ(int,Q,A,B);
    node<1>up(0,1e9);
    node<-1>down(0,1e9);
    down.insert(0,A-B,A-B);
    up.insert(A-B,A,-(A-B));
    down.insert(A,A+B,A+B);
    up.insert(A+B,1e9,-(A+B));
    FOR(qq,1,Q){
        READ(int,t,a,b);
        if(t==1){
            down.insert(0,a-b,a-b);
            up.insert(a-b,a,-(a-b));
            down.insert(a,a+b,a+b);
            up.insert(a+b,1e9,-(a+b));
        }else if(t==2){
            write(min(up.query(a,b),down.query(a,b)));
        }
    }
}
