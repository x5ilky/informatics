#include <silky/stl.hpp>
using namespace std;
int main() {
    READ(int,N,M);
    Graph<1>g(N);g.read_graph(M);
    Vec<short>seen(N+1),cyc(N+1);
    auto dfs=[&](auto&&dfs,int u)->bool{
        if(seen[u]==1)return true;
        if(seen[u]==2)return cyc[u];
        seen[u]=1;
        for(auto [v,_]:g[u]){
            cyc[u]|=dfs(dfs,v);
        }
        seen[u]=2;
        return cyc[u];
    };
    FOR(i,1,N)if(!seen[i])dfs(dfs,i);
    int ans=0;
    FOR(i,1,N)ans+=cyc[i];
    write(ans);
}

// x y
// (y-x)-2(N-y)
// y-x-2N+2y
// 3y-x-2N
//
// y-x-2x
// y-3x
//
// y + x = N

// 0 1 2 3 4 5 6
//     a     b
//       a     b
//         a b
//           ab
//         b   a
//       b   a
//     b   a
//   b   a
// b   a
//   ab
// a   b
//   a   b
//     a   b
//     a     b
