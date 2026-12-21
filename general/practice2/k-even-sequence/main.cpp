#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int k, auto v) {
	vector cnt(k, array{ 0, 0 });
	for (int i = 0; i < n; i++) cnt[i % k][v[i] % 2]++;
	vector dp(k, array{ 0, 0 });
	dp[0][0] = cnt[0][1];
	dp[0][1] = cnt[0][0];
	for (int i = 1; i <= k - 1; i++) {
		dp[i][0] = min(dp[i - 1][0] + cnt[i][1], dp[i - 1][1] + cnt[i][0]);
		dp[i][1] = min(dp[i - 1][0] + cnt[i][0], dp[i - 1][1] + cnt[i][1]);
	}
	vector c(k, 0);
	for (int i = k - 1, j = 0; i >= 0; i--) {
		if (i == 0) { c[i] = j; break; }
		if (dp[i][j] == dp[i - 1][0] + cnt[i][j ^ 1]) c[i] = j, j = 0;
		else c[i] = j ^ 1, j = 1;
	}
	for (int i = 0; i < n; i++) {
		if (v[i] % 2 == c[i % k]) continue;
		v[i] = c[i % k];
	}
	return pair(dp[k - 1][0], v);
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, k; cin >> n >> k;
	vector v(n, 0);
	for (int i = 0; i < n; i++) cin >> v[i];
	auto [opt, res] = sol(n, k, v);
	cout << opt << '\n';
	for (int i = 0; i < n; i++) cout << res[i] << ' ';
	cout << '\n';
}