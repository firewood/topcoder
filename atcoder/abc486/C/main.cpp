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

int64_t solve(int64_t N, int64_t K, string S) {
	int64_t ans = 0;
	for (int i = 0; i < N; ++i) {
		if (S[i] != '.') {
			++ans;
			for (int j = i + K; j < N; j += K) {
				if (S[j] != '.') {
					S[j] = '.';
				} else {
					break;
				}
			}
		}
	}
	return ans;
}

int main() {
	int64_t N, K;
	cin >> N >> K;
	string S;
	cin >> S;
	auto ans = solve(N, K, S);
	cout << ans << endl;
}
