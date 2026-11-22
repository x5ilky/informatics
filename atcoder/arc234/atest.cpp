#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,N);
    Vec<int>P(N+1);read(P);
    int c=0;
    auto f=[&](auto&&f,int l,int r)->void{
        dprint("l = {}, r = {}",l,r);
        if(P[l]>P[r])P.reverse(l,r),c++;
        dcheck(P);
        if(l<r){
            f(f,l,r-1);
            f(f,l+1,r);
        }
    };
    f(f,1,N);
    dcheck(c);
}
