#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,N);
    READ(string,S);
    queue<int>A,B;
    FOR(i,0,N-1)if(S[i]=='A')A.push(i);else B.push(i);
    set<int>C={-1};
    int l=-1;
    FOR(i,1,N){
        if(i%2==1)if(B.size())C.insert(B.front()),B.pop();
        if(i%2==0)if(A.size())C.insert(A.front()),A.pop();
        auto it=C.find(l);
        while(C.find(l+1)!=C.end())it++,l++;
        if(S[l+1]=='A')cout<<"Alice"<<endl;
        else cout<<"Bob"<<endl;
    }
}
