#include <bits/stdc++.h>
using namespace std;
int main() {
    cin.tie(0)->sync_with_stdio(0);
    int N,M;cin>>N>>M;
    string S,T;cin>>S>>T;
    S.insert(S.begin(),' ');
    T.insert(T.begin(),' ');
    using pii=pair<int,int>;
    vector<pii>g={};
    int c=0,s=-1;
    for(int i=1;i<=N;i++){
        if(S[i]=='0'){
            if(c)g.push_back({c,s});
            s=-1,c=0;
        }else{
            if(s==-1)s=i;
            c++;
        }
    }
    if(c)g.push_back({c,s});

    string Q(N,'0');
    int l=0,r=0;
    for(int i=1;i<=M;i++){
        if(T[i]=='L')l++;
        if(T[i]=='R')r++;
    }
    int code=1;
    bool bad=0;
    r=min(r,N-1);
    l=min(l,N-1);
    for(auto [L,s]:g){
        if(L>=l+r+1){
            for(int i=s;i+l+r+1<=L+s&&i+l<=N;i+=l+r+1)Q[i+l-1]='1';
            if(s+L-1-r<=N)Q[s+L-1-r-1]='1';
        } else {
            if(s==1){
                if(r+1<=L&&L-r-l<=1){
                    Q[L-r-1]='1';
                }else bad=1,code=2;
            }else if(s+L-1==N){
                if(s<=N-l&&s+l+r>=N){
                    Q[s+l-1]='1';
                }else bad=1,code=3;
            }else bad=1;
        }
    }
    if(bad){
        cout<<-1<<endl;
    }
    else cout<<Q<<endl;
}
