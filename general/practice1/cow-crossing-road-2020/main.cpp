#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

auto sol = [](int n, int m, int k, auto a, auto b) {
	vector dp(n, vector(m, array{ i64(1) << 60, i64(1) << 60 }));
	dp[0][0][0] = 0;
	dp[0][0][1] = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			i64 cost = (a[i] - b[j]) * (a[i] - b[j]) + k * k;
			i64 v1 = cost * (n + m - 1);
			i64 v2 = cost * (i + j + 1) * (n + m - i - j - 1);
			if (i + 1 < n) dp[i + 1][j][1] = min(dp[i][j][0] + v2, dp[i][j][1] + v1);
			if (j + 1 < m) dp[i][j + 1][0] = min(dp[i][j][0] + v1, dp[i][j][1] + v2);
		}
	}
	i64 cost = (a[n - 1] - b[m - 1]) * (a[n - 1] - b[m - 1]) + k * k;
	return min(dp[n - 1][m - 1][0], dp[n - 1][m - 1][1]) + cost * (n + m - 1);
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m, k; cin >> n >> m >> k;
	vector a(n, 0), b(m, 0);
	for (int i = 0; i < n; i++) cin >> a[i];
	for (int i = 0; i < m; i++) cin >> b[i];
	cout << sol(n, m, k, a, b) << '\n';
}