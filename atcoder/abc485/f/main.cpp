#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

auto sol = [](int n, int m, auto v) {
	vector buc(m + 1, vector(0, 0));
	vector psum(m + 1, i64(0));
	for (auto [a, b] : v) {
		buc[a].push_back(b);
		psum[a] += b;
	}
	for (int i = 1; i <= m; i++) {
		psum[i] += psum[i - 1];
	}
	vector ret(m + 1, i64(0));
	vector dp(n + 1, deque(m + 1, i64(0)));
	for (int x = m; x >= 0; x--) {
		if (x + 1 <= m) {
			for (int i = 1; i <= n; i++) {
				for (int j = 0; j < min(i, m); j++) {
					dp[i].push_front(0);
					dp[i].pop_back();
				}
			}
			for (int val : buc[x + 1]) {
				for (int i = n; i >= 1; i--) {
					for (int j = m; j >= 1; j--) {
						dp[i][j] = max(dp[i][j], dp[i - 1][j - 1] + val);
					}
				}
			}
		}
		for (int i = 1; i <= n; i++) ret[x] = max(ret[x], dp[i][m]);
		ret[x] += psum[x];
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector v(n, pair(0, 0));
	for (auto& [a, b] : v) cin >> a >> b;
	auto res = sol(n, m, v);
	for (int i = 0; i <= m; i++) cout << res[i] << '\n';
}