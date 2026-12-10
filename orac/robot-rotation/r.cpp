#include "silky/stl.hpp"
using namespace std;
#define int long long
signed main() {
    READ(int,N,X,Y);
    Vec<int>A(N+1);read(A);
    Vec<int>B((N+1)/2+1),C(N/2+1);
    FOR(i,1,N){
        if(i%2==1)B[i/2+1]=A[i];
        if(i%2==0)C[i/2]=A[i];
    }
    auto solve=[&](int N,vector<int>&A,int T){
        unordered_map<int,int>L,R;
        int l=(N+1)/2,r=N/2;
        auto add=[&](int N,vector<int>&A,unordered_map<int,int>&M){
            if(N==0)M[0]=0;
            for(int b=0;b<(1<<N);b++){
                int s=0;
                for(int k=0;k<N;k++)if(b&(1<<k))s+=A[k];else s-=A[k];
                M[s]=b;
            }
        };
        vector<int>AA=vector<int>(A.begin()+1,A.begin()+l+1);
        vector<int>BB=vector<int>(A.begin()+l+1,A.end());
        add(l,AA,L);
        add(r,BB,R);
        for(auto[k,v]:L){
            auto it=R.find(T-k);
            if(it!=R.end()){
                Vec<int>ans;
                for(int i=0;i<l;i++){
                    ans.push_back((bool)(v&(1<<i)));
                }
                for(int i=0;i<r;i++){
                    ans.push_back((bool)(it->second&(1<<i)));
                }
                return pair{ans,true};
            }
        }
        return pair{Vec<int>{},false};
    };
    dcheck(B);
    auto sol1=solve((N+1)/2,B,Y);
    auto sol2=solve(N/2,C,X);
    dcheck(sol1);
    dcheck(sol2);
    if(!sol1.second||!sol2.second)return Yes(0);
    Vec<int>a,b;
    string S;
    int dir=0;
    for(int i=0;i<N;i++){
        if(i%2==0){
            if(sol1.first[i/2]&&dir==0)((dir=dir+4+1)%=4),S+="L";
            if(sol1.first[i/2]&&dir==2)((dir=dir+4-1)%=4),S+="R";
            if(!sol1.first[i/2]&&dir==0)((dir=dir+4-1)%=4),S+="R";
            if(!sol1.first[i/2]&&dir==2)((dir=dir+4+1)%=4),S+="L";
        }else{
            if(sol2.first[i/2]&&dir==1)((dir=dir+4-1)%=4),S+="R";
            if(sol2.first[i/2]&&dir==3)((dir=dir+4+1)%=4),S+="L";
            if(!sol2.first[i/2]&&dir==1)((dir=dir+4+1)%=4),S+="L";
            if(!sol2.first[i/2]&&dir==3)((dir=dir+4-1)%=4),S+="R";
        }
        dcheck(dir);
    }
    Yes(1);
    cout<<S<<endl;
}
