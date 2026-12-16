#include "silky/stl.hpp"
using namespace std;
int main() {
    READ(int,T);
    while(T--){
        READ(int,N);
        Vec<Vec<char>>S(N+1);
        FOR(i,1,N){
            READ(string,s);
            FOR(j,1,N)S[i][j]=s[j-1];
        }
    }
}
