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

using namespace std;

int64_t solve(int64_t N, vector<int64_t> P) {
	int64_t ans = 0;

	// doubling
	vector<vector<int64_t>> next(61, vector<int64_t>(N));
	next[0] = P;
	for (int k = 0; k < 60; ++k) {
		for (int i = 0; i < N; ++i) {
			next[k + 1][i] = next[k][next[k][i]];
		}
	}

	vector<int64_t> cnt(N);
	for (int64_t i = 0; i < N; ++i) {
		cnt[next[60][i]] += 1;
	}
	for (int64_t i = 0; i < N; ++i) {
		ans += (cnt[i] * (cnt[i] - 1)) / 2;
	}

	return ans;
}

int main() {
	int64_t N;
	cin >> N;
	vector<int64_t> P(N);
	for (int64_t i = 0; i < N; ++i) {
		cin >> P[i];
		--P[i];
	}
	auto ans = solve(N, P);
	cout << ans << endl;
}
