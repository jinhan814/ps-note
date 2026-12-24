#include <bits/stdc++.h>
using namespace std;

using i128 = __int128;
using i64 = long long;

auto sol = [](int n, int m, auto v) {
	vector buc(1, 0);
	for (int i = 0; i < n; i++) {
		if (v[i] != 0) continue;
		buc.push_back(i + 1);
	}
	vector dp(buc.size(), i64(0));
	for (int x = m; x >= 1; x--) {
		vector p(buc.size(), i64(0));
		for (int i = n - 1, j = buc.size() - 1, cnt = 0; i >= 0; i--) {
			if (v[i] == 0) p[j--] += cnt;
			else if (v[i] < x) cnt++;
		}
		for (int i = 0, j = 1, cnt = 0; i < n; i++) {
			if (v[i] == 0) p[j++] += cnt;
			else if (v[i] > x) cnt++;
		}
		for (int i = 1; i < buc.size(); i++) {
			p[i] += p[i - 1];
		}
		if (x == m) {
			dp = p;
			continue;
		}
		deque hull(1, pair(i64(0), i64(0)));
		for (int i = 1; i < buc.size(); i++) {
			while (hull.size() >= 2) {
				i64 v1 = hull[0].first * i + hull[0].second;
				i64 v2 = hull[1].first * i + hull[1].second;
				if (v1 > v2) break;
				hull.pop_front();
			}
			i64 val = dp[i] - p[i] - i64(i) * i;
			dp[i] = max(dp[i], hull[0].first * i + hull[0].second + p[i]);
			while (hull.size() >= 2) {
				auto [a1, b1] = hull[hull.size() - 2];
				auto [a2, b2] = hull.back();
				if (i128(b1 - b2) * (i - a1) < i128(b1 - val) * (a2 - a1)) break;
				hull.pop_back();
			}
			hull.push_back(pair(i64(i), val));
		}
	}
	i64 ret = dp.back();
	vector c(m + 1, 0);
	for (int i = 0; i < n; i++) {
		if (v[i] == 0) continue;
		c[v[i]]++;
		for (int x = v[i] + 1; x <= m; x++) ret += c[x];
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector v(n, 0);
	for (int i = 0; i < n; i++) cin >> v[i];
	cout << sol(n, m, v) << '\n';
}