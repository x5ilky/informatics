#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,N);
    Vec<int>A(N+1);read(A);
    multiset<int>bef;
    FOR(i,1,N)bef.insert(A[i]);
    Vec<int>ans(N+1,0);
    ROF(i,N,1){
        bef.erase(bef.find(A[i]));
        auto it=--bef.end();
        int c=A[i],cnt=1;
        Vec<int>B(N+1);
        B[cnt]=c;
        chmax(ans[cnt],c);
        while(true){
            c+=*it;
            cnt++;
            chmax(ans[cnt],c);
            B[cnt]=c;
            if(it==bef.begin())break;
            it--;
        }
        bef.insert(0);
        FOR(i,1,N)printf("%3d ",ans[i]);printf("\n");
        FOR(i,1,N)printf("%3d ",B[i]);printf("\n\n");
    }
}
