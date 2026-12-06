#include <algorithm>
#include <bitset>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <ctime>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <utility>
#include <vector>
#include <atcoder/modint>

using namespace std;
const int64_t MOD = 998244353;
using mint = atcoder::modint998244353;
static const size_t TABLE_SIZE = 1000000;		// 1e6

static vector<mint> fact(TABLE_SIZE + 1, 0), inv(TABLE_SIZE + 1, 0);


int64_t gcd(int64_t a, int64_t b) { return b ? gcd(b, a % b) : a; }
int64_t lcm(int64_t a, int64_t b) { return (a / gcd(a, b)) * b; }


static void build_fact_table() {
	fact[0] = 1;
	for (int i = 1; i <= TABLE_SIZE; ++i) {
		fact[i] = fact[i - 1] * i;
	}
	inv[TABLE_SIZE] = fact[TABLE_SIZE].inv();
	for (int i = TABLE_SIZE; i >= 1; --i) {
		inv[i - 1] = inv[i] * i;
	}
}

inline mint permutation(int n, int r) {
	return r > n ? 0 : fact[n] * inv[n - r];
}

inline mint combination(int n, int r) {
	return r > n ? 0 : (fact[n] * inv[r]) * inv[n - r];
}

inline mint nHr(int n, int r) {
	return combination(n + r - 1, r);
}

mint solve(int64_t A, int64_t B, int64_t K) {
	int64_t a = 0, b = 0, af = -1, bf = -1;
	for (int64_t i = 1; i < 20000000; ++i) {
		a = (a * 10 + 9) % A;
		b = (b * 10 + 9) % B;
		if (a == 0 && af < 0) {
			af = i;
		}
		if (b == 0 && bf < 0) {
			bf = i;
		}
	}
	if (af >= 0) {
		if (bf >= 0) {
			int64_t c = lcm(af, bf) / af;
			if (c > 1) {
				int64_t f = K + (K - 1) / (c - 1);
				return mint(10).pow(f * af) - 1;
			}
		} else {
			return mint(10).pow(K * af) - 1;
		}
	}
	return 0;
}

int main() {
	int64_t A, B, K;
	cin >> A >> B >> K;
	auto ans = solve(A, B, K);
	if (ans.val() == 0) {
		cout << -1 << endl;
	} else {
		cout << ans.val() << endl;
	}
}
