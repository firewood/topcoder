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

typedef pair<int, int> II;

vector<int64_t> solve(int64_t N, int64_t M, vector<int64_t> A, vector<int64_t> B) {
	vector<int64_t> ans(N), cnt(N);
	vector<vector<int>> wq(N);
/*
	priority_queue<II, vector<II>, greater<>> ord;

	auto cleanup = [&]() {
		while (true) {
			int c = -ord.top().first, i = ord.top().second;
			if (cnt[i] == c) {
				break;
			}
			ord.pop();
		}
	};

	auto get_top = [&]() {
		cleanup();
		II t = ord.top();
		ord.pop();
		return t;
	};

	for (int64_t i = 0; i < M; ++i) {
		cnt[A[i]] += 1;
		wq[A[i]].emplace_back(B[i]);
		ord.emplace(-cnt[A[i]], A[i]);
	}

	for (int64_t i = 0; i < N; ++i) {
		for (auto b : wq[i]) {
			cnt[b] += 1;
			ord.emplace(-cnt[b], b);
		}

		II top = get_top();
		ans[i] = top.second;
		if (top.second == i) {
			II next = top;
			while (next.second == i) {
				next = get_top();
			}
			ans[i] = next.second;
			ord.emplace(next);
		}
		ord.emplace(top);

		for (auto b : wq[i]) {
			cnt[b] -= 1;
			ord.emplace(-cnt[b], b);
		}
	}
*/

	set<II> ord;
	auto update = [&](int n, int d) {
		ord.erase(II(-cnt[n], n));
		cnt[n] += d;
		ord.insert(II(-cnt[n], n));
	};

	for (int64_t i = 0; i < M; ++i) {
		wq[A[i]].emplace_back(B[i]);
		update(A[i], 1);
	}

	for (int64_t i = 0; i < N; ++i) {
		for (auto b : wq[i]) {
			update(b, 1);
		}

		for (const auto &kv : ord) {
			if (kv.second != i) {
				ans[i] = kv.second;
				break;
			}
		}

		for (auto b : wq[i]) {
			update(b, -1);
		}
	}

	return ans;
}

int main() {
	int64_t N, M;
	cin >> N >> M;
	vector<int64_t> A(M), B(M);
	for (int64_t i = 0; i < M; ++i) {
		cin >> A[i] >> B[i];
		--A[i];
		--B[i];
	}
	auto answers = solve(N, M, A, B);
	for (const auto ans : answers) {
		cout << (ans + 1) << endl;
	}
}
