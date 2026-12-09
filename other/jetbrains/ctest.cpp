#include <bits/stdc++.h>
#include <random>
using namespace std;
random_device rd;
std::mt19937 rnd(rd());
int main() {
    uniform_int_distribution<>dist(0,10);
    int N=uniform_int_distribution<>(5,10)(rnd);
    int L=uniform_int_distribution<>(1,N)(rnd);
    vector<int>A(N),B(N);
    for(int i=0;i<N;i++){
        auto c=dist(rnd);B[i]=c;
        for(int j=0;j<L;j++)A[(i+j)%N]+=c;
    }
    cout<<N<<" "<<L<<endl;
    for(int i=0;i<N;i++)cout<<A[i]<<" ";cout<<endl;
    for(int i=0;i<N;i++)cout<<B[i]<<" ";cout<<endl;
}
