#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    int N,L;cin>>N>>L;
    vector<int>A(N);
    for(int i=0;i<N;i++)cin>>A[i];
    vector<int>B(N),C(N);
    for(int i=0;i<N;i++){
        if(i==0)B[i]=A[0]-A[N-1];
        else B[i]=A[i]-A[i-1];
    }
    for(int i=0;i<N;i++){
        if(B[i]<0){
            int b=(i-L+N)%N;
            C[b]+=-B[i];
            B[b]-=-B[i];
            B[i]=0;
        }
        if(B[i]>0){
            C[i]+=B[i];
            B[(i+L)%N]+=B[i];
            B[i]=0;
        }
        for(int a:B)cout<<a<<" ";
        cout<<endl;
        for(int a:C)cout<<a<<" ";
        cout<<endl;
    }
    bool bad=0;
    for(int i=0;i<=N;i++)if(B[i]<0)bad=1;
    int s=0;
    for(int i=N+1-L;i<N;i++)s+=C[i];
    s+=C[0];
    if(N%L==0){
        for(int i=0;i<N;i+=L)C[i]+=A[0]-s;
    } else {
        if(s!=A[0])bad=1;
    }
    if(bad)cout<<-1<<endl;
    else{
        for(int a:C)cout<<a<<" ";
        cout<<endl;
    }
}
