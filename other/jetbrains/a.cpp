#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    int N,M;cin>>N>>M;
    vector<int>A(N+1);
    for(int i=1;i<=N;i++)cin>>A[i];
    int c=0;
    for(int i=0;i<=N-1;i++){
        if(A[i+1]<=A[i])c++;
    }
    cout<<(c*M+A[N])<<endl;
}
