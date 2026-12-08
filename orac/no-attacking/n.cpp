#include "silky/stl.hpp"
using namespace std;
#define int long long
int Tmain() {
    READ(int,N,A,B);
    bool good=1;
    int RN=N-A;
    if(RN<0)good=0;
    if(min((N+1)/2,RN)*RN<B)good=0;
    Yes(good);
    return 0;
}
