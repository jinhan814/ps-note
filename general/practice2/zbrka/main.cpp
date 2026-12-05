#include <bits/stdc++.h>
using namespace std;

constexpr int mod = 1'000'000'007;

constexpr int add(int a, int b) {
	return a + b < mod ? a + b : a + b - mod;
}

constexpr int sub(int a, int b) {
	return a < b ? a - b + mod : a - b;
}

auto sol = [](int n, int m) {
	vector dp(m + 1, 0);
	dp[0] = 1;
	for (int i = 2; i <= n; i++) {
		vector ndp(m + 1, 0);
		for (int j = 0; j <= m; j++) {
			ndp[j] = add(ndp[j], dp[j]);
			if (i + j > m) continue;
			ndp[i + j] = sub(ndp[i + j], dp[j]);
		}
		for (int j = 1; j <= m; j++) {
			ndp[j] = add(ndp[j], ndp[j - 1]);
		}
		dp.swap(ndp);
	}
	return dp[m];
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	cout << sol(n, m) << '\n';
}