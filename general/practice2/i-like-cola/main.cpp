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
		int sz = iter * (iter + 1) / 6;
		int x = iter % 3 == 1;
		for (int i = sz; i <= (n + m) / 3; i++) {
			for (int j = x; j <= (n + m) / 10; j++) {
				dp[i][j] = add(dp[i][j], dp[i - sz][j - x]);
			}
		}
	}
	for (int i = 0; i <= (n + m) / 3; i++) {
		for (int j = 1; j <= (n + m) / 10; j++) {
			dp[i][j] = add(dp[i][j], dp[i][j - 1]);
		}
	}
	int ret = 0;
	for (int i = 0; i <= n; i += 3) {
		for (int j = 0; j <= m; j += 3) {
			int v1 = bino(n + m - i - j, n - i);
			int v2 = bino((i + j) / 3, i / 3);
			int v3 = dp[(i + j) / 3][min(n + m - i - j, (n + m) / 10)];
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