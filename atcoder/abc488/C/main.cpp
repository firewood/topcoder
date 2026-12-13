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

int64_t solve(int64_t N, string S) {
	int64_t ans = 1 << 30, cnt = count(S.begin(), S.end(), '1'), c = 0;
	for (int64_t i = 0; i < N; ++i) {
		if (i >= cnt) {
			c -= (S[i - cnt] == '1');
		}
		c += S[i] == '1';
		ans = min(ans, cnt - c);
	}
	return ans;
}

int main() {
	int64_t N;
	cin >> N;
	string S;
	cin >> S;
	auto ans = solve(N, S);
	cout << ans << endl;
}
