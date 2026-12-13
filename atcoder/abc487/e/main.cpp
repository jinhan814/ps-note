#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

constexpr int mod = 998'244'353;

constexpr int sub(int a, int b) {
	return a < b ? a - b + mod : a - b;
}

constexpr int mul(int a, int b) {
	return i64(a) * b % mod;
}

constexpr int pow(int x, i64 n) {
	int ret = 1;
	for (; n; n >>= 1) {
		if (n & 1) ret = mul(ret, x);
		x = mul(x, x);
	}
	return ret;
}

auto sol = [](int a, int b, i64 k) {
	auto f = [&](int m) {
		vector c(m, false);
		int ret = 0;
		for (int p = 10 % m; !c[p]; p = 10 * p % m) c[p] = true, ret++;
		return ret;
	};
	if (gcd(10, a) != 1) return -1;
	if (gcd(10, b) != 1) return sub(pow(10, f(a) * k), 1);
	int v1 = f(a);
	int v2 = f(b);
	if (v1 % v2 == 0) return -1;
	int g = gcd(v1, v2);
	i64 q = (k - 1) / (v2 / g - 1);
	i64 r = k - q * (v2 / g - 1);
	return sub(pow(10, v1 * (q * (v2 / g) + r)), 1);
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int a, b; cin >> a >> b;
	i64 k; cin >> k;
	cout << sol(a, b, k) << '\n';
}
