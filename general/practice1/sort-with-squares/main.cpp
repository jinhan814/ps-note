#include <bits/stdc++.h>
using namespace std;

using i128 = __int128;
using i64 = long long;

auto sol = [](int n, auto v) {
	auto c = v;
	sort(c.begin(), c.end());
	for (int i = 0; i < n; i++) {
		i128 x = i128(v[i]) * c[i];
		i128 lo = 0, hi = i64(1) << 60;
		while (lo + 1 < hi) {
			i128 mid = (lo + hi) / 2;
			if (mid * mid <= x) lo = mid;
			else hi = mid;
		}
		if (lo * lo != x) return false;
	}
	return true;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n, i64(0));
	for (int i = 0; i < n; i++) cin >> v[i];
	cout << (sol(n, v) ? "YES" : "NO") << '\n';
}