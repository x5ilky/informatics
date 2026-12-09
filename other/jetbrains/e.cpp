#include <bits/stdc++.h>
using namespace std;
using ld=long double;
int main() {
    int N,K;cin>>N>>K;
    vector<ld>A(N+1);
    for(int i=1;i<=N;i++)cin>>A[i];
    vector<vector<ld>>blift(N+1,vector<ld>(19));
    for(int i=1;i<=N;i++)blift[i][0]=A[i];
    for(int k=1;k<19;k++)
        for(int i=1;i<=N;i++)
            blift[i][k]=max(blift[i][k-1],blift[i+(1<<(k-1))][k-1]);
    auto check=[&](int k){
    };
}
