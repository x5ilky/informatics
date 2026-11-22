#include "silky/stl.hpp"
using namespace std;
int main() {
    write(2026);
    write(4);
    printf("- 3 1 4\n");
    printf("^ 1 1\n");
    printf("^ 1 1\n");
    printf("- 4 3 4\n");
    printf("- 3 1 3\n");
    printf("- 3 3 4\n");
    printf("- 3 1 3\n");
    // n4 1 2n n
    printf("- 3 3 2\n");
    printf("- 1 1 1\n");
    // 0 1 2n-1 n
    printf("- 1 4 1\n");
    // n 1 2n-1 n
    printf("- 4 4 4\n");
    // n 1 2n-1 0
    printf("- 4 3 2\n");
    printf("- 4 4 2\n");
    printf("- 4 4 2\n");
    printf("- 4 4 2\n");
    printf("- 4 3 4\n");
    // n 1 2n-1 2
    printf("^ 2 1\n");
    printf("^ 2 2\n");
    // n n4 2n-1 2
    FOR(i,1,1000){
        printf("- 2 2 3\n");
        printf("- 3 3 4\n");
    }
    // n n4-(...) 0 2
    printf("^ 3 1\n");
    printf("^ 3 3\n");
    // n n4-(...) n4 2
    printf("- 2 3 2\n");
    // n (...) n4 2
    printf("- 4 3 2\n");
    printf("- 4 2 1\n");
    // n (...) n4 (...)-n
    printf("^ 2 2\n");
    printf("^ 4 4\n");
    printf("- 2 2 4\n");
}
