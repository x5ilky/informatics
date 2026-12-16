#include <string>
#include <iostream>
#include <cstdlib>
#include "cia.h"

static std::string ans;
static int n, q, used_queries;

bool query(int l, int r) {
	if (!(0 <= l && l <= r && r < n)) {
		std::cout << "Wrong answer: Invalid query\n";
		exit(0);
	}
	used_queries++;
	if (used_queries > q) {
		std::cout << "Wrong answer: Too many queries\n";
		exit(0);
	}
	int am = 0;
	for (int i = l; i <= r; i++) {
		am += ans[i] == '(' ? 1 : -1;
		if (am < 0) return 0;
	}
	return !am;
}

int main() {
	std::cin >> n >> q >> ans;

	std::string res = solve(n, q);

	if (res == ans) {
		std::cout << "Correct answer\n";
	} else {
		std::cout << "Wrong answer\n";
	}
	std::cout << res << "\n";
	std::cout << "Used " << used_queries << " queries\n";
}