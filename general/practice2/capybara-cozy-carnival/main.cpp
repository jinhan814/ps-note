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

constexpr int pow(int x, int n) {
	int ret = 1;
	for (; n; n >>= 1) {
		if (n & 1) ret = mul(ret, x);
		x = mul(x, x);
	}
	return ret;
}

auto sol = [](int n, int m, int k, auto v) {
	auto f = [&](int n) {
		int ret = pow(k - 1, n);
		if (n & 1) ret = sub(ret, k - 1);
		else ret = add(ret, k - 1);
		return ret;
	};
	sort(v.begin(), v.end(), [](auto a, auto b) {
		if (a[0] != b[0]) return a[0] < b[0];
		return a[1] > b[1];
	});
	int ret = 1;
	vector s(1, pair(n, n));
	for (auto [a, b] : v) {
		while (s.back().first <= a) {
			ret = mul(ret, f(s.back().second));
			s.pop_back();
		}
		if (s.size()) s.back().second -= b - a - 1;
		s.push_back(pair(b, b - a + 1));
	}
	while (s.size()) {
		ret = mul(ret, f(s.back().second));
		s.pop_back();
	}
	ret = mul(ret, pow(pow(mul(k, k - 1), m), mod - 2));
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int tc; cin >> tc;
	while (tc--) {
		int n, m, k; cin >> n >> m >> k;
		vector v(m, array{ 0, 0 });
		for (int i = 0; i < m; i++) cin >> v[i][0] >> v[i][1];
		cout << sol(n, m, k, v) << '\n';
	}
}