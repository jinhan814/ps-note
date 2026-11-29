#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, auto v) {
	if (n > 30) return vector(n, false);
	vector dp(2 * n * n, false);
	vector c(2 * n * n, false);
	auto rec = [&](const auto& self, int i, int j, int f) -> bool {
		int p = (i * n + j) * 2 + f;
		if (c[p]) return dp[p];
		c[p] = true;
		if (i <= j) {
			if (i == 0 && j == n - 1) return dp[p] = true;
			int lim = 2 * (v[f ? i + 1 : j] - v[i]);
			if (i - 1 >= 0 && v[i] - v[i - 1] >= lim && self(self, i - 1, j, 1)) return dp[p] = true;
			if (j + 1 < n && v[j + 1] - v[i] >= lim && self(self, j + 1, i, 0)) return dp[p] = true;
			return dp[p] = false;
		}
		else {
			if (j == 0 && i == n - 1) return dp[p] = true;
			int lim = 2 * (v[i] - v[f ? i - 1 : j]);
			if (i + 1 < n && v[i + 1] - v[i] >= lim && self(self, i + 1, j, 1)) return dp[p] = true;
			if (j - 1 >= 0 && v[i] - v[j - 1] >= lim && self(self, j - 1, i, 0)) return dp[p] = true;
			return dp[p] = false;
		}
	};
	vector ret(n, false);
	for (int i = 0; i < n; i++) ret[i] = rec(rec, i, i, 0);
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int tc; cin >> tc;
	while (tc--) {
		int n; cin >> n;
		vector v(n, 0);
		for (int i = 0; i < n; i++) cin >> v[i];
		auto res = sol(n, v);
		for (int i = 0; i < n; i++) cout << (res[i] ? "YES" : "NO") << '\n';
	}
}