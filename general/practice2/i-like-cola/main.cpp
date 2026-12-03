#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

constexpr int mod = 998'244'353;

constexpr int add(int a, int b) {
	return a + b < mod ? a + b : a + b - mod;
}

constexpr int mul(int a, int b) {
	return i64(a) * b % mod;
}

constexpr int pow(int x, int n) {
	int ret = 1;
	for (; n; n >>= 1) {
		if (n & 1) ret = mul(ret, x);
		x = mul(x, x);
	}
	return ret;
}

auto sol = [](int n, int m) {
	vector fac(n + m + 1, 1);
	for (int i = 1; i <= n + m; i++) fac[i] = mul(fac[i - 1], i);
	vector inv(n + m + 1, pow(fac[n + m], mod - 2));
	for (int i = n + m; i >= 1; i--) inv[i - 1] = mul(inv[i], i);
	auto bino = [&](int n, int k) {
		return mul(fac[n], mul(inv[k], inv[n - k]));
	};
	vector dp((n + m) / 3 + 1, vector((n + m) / 10 + 1, 0));
	dp[0][0] = 1;
	for (int iter = 2; iter <= 100; iter++) {
		int v1 = iter * (iter + 1) / 6;
		int v2 = iter % 3 == 1;
		for (int i = v1; i <= (n + m) / 3; i++) {
			for (int j = v2; j <= (n + m) / 10; j++) {
				dp[i][j] = add(dp[i][j], dp[i - v1][j - v2]);
			}
		}
	}
	for (int i = 0; i <= (n + m) / 3; i++) {
		for (int j = 1; j <= (n + m) / 10; j++) {
			dp[i][j] = add(dp[i][j], dp[i][j - 1]);
		}
	}
	int ret = 0;
	for (int i = 0; i <= n / 3; i++) {
		for (int j = 0; j <= m / 3; j++) {
			int v1 = bino(n + m - 3 * (i + j), n - 3 * i);
			int v2 = bino(i + j, i);
			int v3 = dp[i + j][min(n + m - 3 * (i + j), (n + m) / 10)];
			ret = add(ret, mul(mul(v1, v2), v3));
		}
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	cout << sol(n, m) << '\n';
}