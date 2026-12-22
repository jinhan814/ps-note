#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

constexpr int mod = 998'244'353;

constexpr int add(int a, int b) {
	return a + b < mod ? a + b : a + b - mod;
}

constexpr int sub(int a, int b) {
	return a < b ? a - b + mod : a - b;
}

constexpr int mul(int a, int b) {
	return i64(a) * b % mod;
}

auto sol = [](int n, auto v) {
	vector adj(2 * n + 1, vector(0, 0));
	vector dp(2 * n + 1, 1);
	for (auto [a, b] : v) {
		if (a == b) {
			dp[a] = 0;
			continue;
		}
		adj[a].push_back(b);
		adj[b].push_back(a);
		dp[a] = mul(dp[a], (mod + 1) / 2);
		dp[b] = mul(dp[b], (mod + 1) / 2);
	}
	int acc = 1;
	for (int i = 1; i <= 2 * n; i++) {
		sort(adj[i].begin(), adj[i].end());
		adj[i].erase(unique(adj[i].begin(), adj[i].end()), adj[i].end());
		dp[i] = sub(1, dp[i]);
		acc = add(acc, dp[i]);
	}
	int ret = 0;
	for (int i = 1; i <= 2 * n; i++) {
		int val = dp[i];
		for (int j : adj[i]) {
			ret = add(ret, sub(add(dp[i], dp[j]), 1));
			val = add(val, dp[j]);
		}
		ret = add(ret, mul(dp[i], sub(acc, val)));
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n, array{ 0, 0 });
	for (int i = 0; i < n; i++) cin >> v[i][0] >> v[i][1];
	cout << sol(n, v) << '\n';
}