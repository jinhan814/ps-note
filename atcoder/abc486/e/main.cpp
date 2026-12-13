#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

auto sol = [](int n, int m, auto e) {
	sort(e.begin(), e.end());
	vector dp(n + 1, i64(0));
	vector v(n + 1, i64(0));
	for (int i = 0, j = 0; i < m; i = j) {
		while (j < m && e[i][0] == e[j][0]) j++;
		for (int k = i; k < j; k++) {
			auto [c, a, b] = e[k];
			v[a] = max(v[a], dp[b] + c);
			v[b] = max(v[b], dp[a] + c);
		}
		for (int k = i; k < j; k++) {
			auto [c, a, b] = e[k];
			dp[a] = max(dp[a], v[a]);
			dp[b] = max(dp[b], v[b]);
			v[a] = 0;
			v[b] = 0;
		}
	}
	i64 ret = 0;
	for (int i = 1; i <= n; i++) ret = max(ret, dp[i]);
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int tc; cin >> tc;
	while (tc--) {
		int n, m; cin >> n >> m;
		vector e(m, array{ 0, 0, 0 });
		for (auto& [c, a, b] : e) cin >> a >> b >> c;
		cout << sol(n, m, e) << '\n';
	}
}
