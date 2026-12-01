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

const int64_t INF = 1LL << 60;

int64_t solve(int64_t N, vector<int64_t> L, vector<int64_t> P) {
	int64_t ans = INF;
	vector<vector<int64_t>> dp(2, vector<int64_t>(N + 2, INF));
	dp[0][1] = 0;
	for (int i = 0; i < N; ++i) {
		int curr = i % 2, next = curr ^ 1;
		for (int j = 1; j <= i + 1; ++j) {
			dp[next][j] = dp[curr][j];
		}
		for (int j = L[i]; j <= i + 1; ++j) {
			dp[next][j + 1] = min(dp[next][j + 1], dp[curr][j] + P[i]);
			if (i == N - 1) {
				ans = min(ans, dp[curr][j] + P[i]);
			}
		}
	}
	return ans < INF ? ans : -1;
}

int main() {
	int64_t N;
	cin >> N;
	vector<int64_t> L(N), P(N);
	for (int64_t i = 0; i < N; ++i) {
		cin >> L[i] >> P[i];
	}
	auto ans = solve(N, L, P);
	cout << ans << endl;
}
