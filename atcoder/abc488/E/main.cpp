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
#include <atcoder/fenwicktree>

using namespace std;

template<typename T> struct BIT {
	int _size;
	atcoder::fenwick_tree<T> ft;
	BIT(int size) : _size(size), ft(size) { }
	void add(int pos, T value) { ft.add(pos, value); }
	T range_sum(int from, int to) { return ft.sum(from, to); }
	T sum(int pos) { return range_sum(0, pos); }
	int lower_bound(int64_t value) {
		int left = -1, right = _size;
		while (right - left > 1) {
			int mid = (left + right) / 2;
			if (sum(mid + 1) >= value) { right = mid; } else { left = mid; }
		}
		return right;
	}
	void set_all(void) { for (int i = 0; i < _size; ++i) { insert(i); } }
	int size(void) { return int(sum(_size)); }
	void insert(int x) { add(x, 1); }
	void erase(int x) { add(x, -1); }
	int nth_smallest(int rank) { return (rank >= 1 && rank <= size()) ? lower_bound(rank) : -1; }
	int nth_biggest(int rank) { return nth_smallest(_size + 1 - rank); }
};

int64_t solve(int64_t N, int64_t K, vector<int64_t> A) {
	const int64_t threshold = N * (N + 1) / 2 - (K - 1);

	auto possible = [&](int64_t Y) {
		vector<int64_t> sum(N + 1);
		for (int64_t i = 0; i < N; ++i) {
			sum[i + 1] = sum[i] + A[i] - Y;
		};

		// 座標圧縮 
		int idx = 0;
		map<int64_t, int64_t> m;
		for (auto x : sum) {
			m[x] = 0;
		}
		for (auto &kv : m) {
			kv.second = idx++;
		}

		// Y以上の範囲の個数を数える 
		int64_t cnt = 0;
		BIT<int64_t> bit(N + 1);
		bit.add(m[0], 1);
		for (int64_t i = 0; i < N; ++i) {
			cnt += bit.sum(m[sum[i + 1]] + 1);
			bit.add(m[sum[i + 1]], 1);
		}
		return cnt >= threshold;
	};

	// memo: Yの範囲に注意 
	int64_t left = 0, right = 1LL << 30;
	while (right - left > 1) {
		int64_t mid = (left + right) / 2;
		if (possible(mid)) {
			left = mid;
		} else {
			right = mid;
		}
	}
	return left;
}

int main() {
	int64_t N, K;
	cin >> N >> K;
	vector<int64_t> A(N);
	for (int64_t i = 0; i < N; ++i) {
		cin >> A[i];
	}
	auto ans = solve(N, K, A);
	cout << ans << endl;
}
