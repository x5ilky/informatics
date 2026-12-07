#include <bits/stdc++.h>
using namespace std;
int main() {
    int M,B;cin>>M>>B;
    vector<int>A(M+1);
    for(int i=1;i<=M;i++)cin>>A[i];
    priority_queue<int>pq;
    for(int i=1;i<=M;i++)if(A[i]>1)pq.push(A[i]);
    int c=0;
    while(pq.size()){
        vector<int>N;
        for(int i=1;i<=B;i++){
            if(pq.empty())break;
            N.push_back(pq.top());pq.pop();
        }
        for(auto v:N){
            if(v/2>1)pq.push(v/2);
            if((v+1)/2>1)pq.push((v+1)/2);
        }
        c++;
    }
    cout<<c<<endl;
}
