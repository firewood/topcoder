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

int64_t solve(int64_t N, vector<int64_t> A) {
	int64_t ans = 0, mn[2] = {}, mx[2] = {};
	for (int64_t i = 0; i < N; ++i) {
		int64_t x = A[i];
		// Kadane法 
		mn[1] = min(mn[0] - x, mn[1] + x);
		mx[1] = max(mx[0] - x, mx[1] + x);
		mn[0] = min(int64_t(0), mn[0] + x);
		mx[0] = max(int64_t(0), mx[0] + x);
		ans = max({ans, mx[1], -mn[1]});
	}
	return ans + 1;
}

int main() {
	int64_t N;
	cin >> N;
	vector<int64_t> A(N);
	for (int64_t i = 0; i < N; ++i) {
		cin >> A[i];
	}
	auto ans = solve(N, A);
	cout << ans << endl;
}
