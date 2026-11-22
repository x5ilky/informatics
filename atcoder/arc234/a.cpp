#include "silky/stl.hpp"
#include <atcoder/all>
using namespace std;
using mint=atcoder::modint998244353;
int main() {
    READ(int,N);
    Vec<int>A(N+1);read(A);
    SegtreeSum st(N+1);
    FOR(i,1,N)st.update(i,1);
    mint c=0;
    int l=1,r=N;
    bool flip=false;
    ROF(i,N,1){
        int L=flip?A[r]:A[l];
        int R=flip?A[l]:A[r];
        if(L>R){
            flip^=1;
            c++;
        }
        int v=flip?A[l++]:A[r--];
        st.update(v,0);
        int x=st.query(v,N);
        if(x>0)c+=mint(2).pow(x-1);
    }
    write(c.val());
}
