#include <bits/stdc++.h>
using namespace std;

using i128 = __int128;
using i64 = long long;

auto sol = [](int n, auto v) {
	vector acc(1 << n, i64(0));
	vector val(1 << n, i64(1));
	for (int mask = 1; mask < 1 << n; mask++) {
		for (int i = 0; i < n; i++) {
			if (~mask >> i & 1) continue;
			acc[mask] += v[i][1];
			i64 g = gcd(val[mask], v[i][0]);
			val[mask] = min(i128(val[mask]) * v[i][0] / g, i128(1) << 60);
		}
	}
	auto check = [&](i64 x) {
		vector dp(1 << n, i64(0));
		for (int mask = 1; mask < 1 << n; mask++) {
			dp[mask] = x / val[mask];
			if (__builtin_popcount(mask) % 2 == 0) dp[mask] = -dp[mask];
		}
		for (int i = 0; i < n; i++) {
			for (int mask = 0; mask < 1 << n; mask++) {
				if (~mask >> i & 1) continue;
				dp[mask] += dp[mask ^ (1 << i)];
			}
		}
		for (int mask = 1; mask < 1 << n; mask++) {
			if (dp[mask] >= acc[mask]) continue;
			return false;
		}
		return true;
	};
	i64 lo = 0, hi = i64(1) << 60;
	while (lo + 1 < hi) {
		i64 mid = (lo + hi) / 2;
		if (!check(mid)) lo = mid;
		else hi = mid;
	}
	return hi;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n, array{ 0, 0 });
	for (int i = 0; i < n; i++) cin >> v[i][0] >> v[i][1];
	cout << sol(n, v) << '\n';
}