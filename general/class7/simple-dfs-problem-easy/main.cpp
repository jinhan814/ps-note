#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

auto sol = [](int n, auto v) {
	i64 ret = -(i64(1) << 60);
	for (int i = 0; n >> i; i++) {
		for (int j = i; n >> j; j++) {
			vector c(0, i64(0));
			auto rec = [&](const auto& self, int cur, int dep) {
				if (dep > j) return;
				self(self, cur << 1, dep + 1);
				if (dep >= i) c.push_back(v[cur]);
				self(self, cur << 1 | 1, dep + 1);
			};
			rec(rec, 1, 0);
			i64 dp = -(i64(1) << 60);
			for (int x : c) {
				dp = max(dp, i64(0)) + x;
				ret = max(ret, dp);
			}
		}
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n + 1, 0);
	for (int i = 1; i <= n; i++) cin >> v[i];
	cout << sol(n, v) << '\n';
}
