#include <bits/stdc++.h>
using namespace std;

using i128 = __int128;
using i64 = long long;

auto sol = [](int n, i64 m, auto v) {
	sort(v.begin(), v.end());
	vector buc(0, pair(i64(0), i64(0)));
	vector cand(0, pair(0, 0));
	for (int i = 0; i < n; i++) {
		cand.push_back(pair(v[i][0], v[i][1] - 1));
		i64 l = v[i][0] + 1;
		i64 r = i + 1 < n ? v[i + 1][0] - 1 : i64(1) << 60;
		while (l <= r) {
			while (cand.size() && cand.back().second == 0) cand.pop_back();
			if (cand.empty()) break;
			int cnt = cand.back().second;
			if (cnt > r - l + 1) cnt = r - l + 1;
			buc.push_back(pair(l - cand.back().first, l - cand.back().first + cnt - 1));
			cand.back().second -= cnt;
			l += cnt;
		}
	}
	auto calc = [&](i64 x) {
		i128 ret = 0;
		for (auto [l, r] : buc) {
			if (l > x) continue;
			if (r > x) r = x;
			ret += i128(l + r) * (r - l + 1) / 2;
			if (ret > m) return m + 1;
		}
		return i64(ret);
	};
	if (calc(i64(1) << 60) <= m) {
		i64 ret = 0;
		for (int i = 0; i < n; i++) ret += v[i][1];
		return ret;
	}
	i64 lo = 0, hi = i64(1) << 60;
	while (lo + 1 < hi) {
		i64 mid = (lo + hi) / 2;
		if (calc(mid) <= m) lo = mid;
		else hi = mid;
	}
	i64 ret = n + (m - calc(lo)) / hi;
	for (auto [l, r] : buc) {
		if (l > lo) continue;
		if (r > lo) r = lo;
		ret += r - l + 1;
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int tc; cin >> tc;
	while (tc--) {
		int n; cin >> n;
		i64 m; cin >> m;
		vector v(n, array{ 0, 0 });
		for (int i = 0; i < n; i++) cin >> v[i][0] >> v[i][1];
		cout << sol(n, m, v) << '\n';
	}
}
