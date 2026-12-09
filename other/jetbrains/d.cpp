#include <bits/stdc++.h>
using namespace std;
int main() {
    cin.tie(0)->sync_with_stdio(0);
    int R,C;cin>>R>>C;
    vector<vector<int>>A(R+1,vector(C+1,0));
    for(int i=1;i<=R;i++)
        for(int j=1;j<=C;j++)
            cin>>A[i][j];
    auto id=[&](int i,int j){
        return (i-1)*C+(j-1);
    };
    vector<int>HEAD(R*C+1),sz(R*C+1,1);
    iota(HEAD.begin(),HEAD.end(),0);
    function<int(int)>head=[&](int u){
        return HEAD[u]==u?u:HEAD[u]=head(HEAD[u]);
    };
    function<void(int,int)>join=[&](int u,int v){
        u=head(u),v=head(v);
        if(u==v)return;
        if(sz[u]<sz[v])swap(u,v);
        HEAD[v]=u;
        sz[u]+=sz[v];
    };
    for(int i=1;i<=R;i++)
        for(int j=1;j<=C;j++)
        {
            if(i>1&&A[i][j]==A[i-1][j])join(id(i,j),id(i-1,j));
            if(i<R&&A[i][j]==A[i+1][j])join(id(i,j),id(i+1,j));
            if(j>1&&A[i][j]==A[i][j-1])join(id(i,j),id(i,j-1));
            if(j<C&&A[i][j]==A[i][j+1])join(id(i,j),id(i,j+1));
        }
    vector<int>seen(R*C+1);
    vector<set<int>>g(R*C+1);
    function<void(int,int)>join2=[&](int u,int v){
        u=head(u),v=head(v);
        if(g[u].find(v)==g[u].end())g[u].insert(v);
        if(g[v].find(u)==g[v].end())g[v].insert(u);
    };
    for(int i=1;i<=R;i++)
        for(int j=1;j<=C;j++)
        {
            if(i>1&&A[i][j]!=A[i-1][j])join2(id(i,j),id(i-1,j));
            if(i<R&&A[i][j]!=A[i+1][j])join2(id(i,j),id(i+1,j));
            if(j>1&&A[i][j]!=A[i][j-1])join2(id(i,j),id(i,j-1));
            if(j<C&&A[i][j]!=A[i][j+1])join2(id(i,j),id(i,j+1));
        }
    int ans=0;
    for(int i=1;i<=R;i++)
        for(int j=1;j<=C;j++){
            int hd=head(id(i,j));
            if(seen[hd])continue;
            seen[hd]=true;
            map<int,int>c;
            for(auto v:g[hd]){
                int col=v%C+1,row=v/C+1;
                int cl=A[row][col];
                c[cl]+=sz[v];
            }
            for(auto [_,v]:c){
                ans=max(ans,v+sz[hd]);
            }
            ans=max(ans,sz[hd]);
        }
    cout<<ans<<endl;
}
