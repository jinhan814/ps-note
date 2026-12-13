#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

auto sol = [](int n, auto v) {
	if (v[n - 1][0] > n) return i64(-1);
	vector dp(n + 1, i64(1) << 60);
	dp[1] = 0;
	for (int i = 0; i <= n - 2; i++) {
		for (int j = n - 1; j >= v[i][0]; j--) {
			dp[j + 1] = min(dp[j + 1], dp[j] + v[i][1]);
		}
	}
	if (dp[v[n - 1][0]] == (i64(1) << 60)) return i64(-1);
	return dp[v[n - 1][0]] + v[n - 1][1];
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n, array{ 0, 0 });
	for (int i = 0; i < n; i++) cin >> v[i][0] >> v[i][1];
	cout << sol(n, v) << '\n';
}
